#include "scanner.h"
#include "search.h"

#include <iostream>
#include <fstream>
#include <iterator>
#include <utility>
#include <miniz.h>

namespace fs = std::filesystem;

namespace {
    constexpr std::uint64_t MAX_ENTRY_SIZE =
        256ULL * 1024 * 1024;

    bool isZip(const unsigned char* data, std::size_t size) {
        return size >= 4 &&
               data[0] == 'P' &&
               data[1] == 'K' &&
               data[2] == 0x03 &&
               data[3] == 0x04;
    }
}

Scanner::Scanner(std::string signature, int maxDepth)
    : signature_(std::move(signature)),
      maxDepth_(maxDepth) {}

const std::vector<ScanResult>& Scanner::getResults() const {
    return results_;
}

const ScanStats& Scanner::getStats() const {
    return stats_;
}

void Scanner::scanPath(const fs::path& path) {
    if (!fs::exists(path)) {
        ++stats_.errors;
        std::cerr << "Path does not exist: " << path << '\n';
        return;
    }

    if (fs::is_regular_file(path)) {
        std::ifstream file(path, std::ios::binary);

        if (!file) {
            ++stats_.errors;
            std::cerr << "Cannot open: " << path << '\n';
            return;
        }

        Bytes data(
            (std::istreambuf_iterator<char>(file)),
            std::istreambuf_iterator<char>()
        );

        if (isZip(data.data(), data.size())) {
            scanZipFile(path, 0);
        } else {
            ++stats_.filesScanned;

            auto offsets = findAll(data, signature_);

            if (!offsets.empty()) {
                ++stats_.infectedFiles;
                stats_.totalMatches += offsets.size();

                results_.push_back({
                    path.string(),
                    offsets
                });
            }
        }

        return;
    }

    if (fs::is_directory(path)) {
        for (const auto& entry :
             fs::recursive_directory_iterator(path)) {

            if (entry.is_regular_file()) {
                scanPath(entry.path());
            }
        }
    }
}

void Scanner::scanZipFile(const fs::path& path, int depth) {
    mz_zip_archive zip{};

    if (!mz_zip_reader_init_file(
            &zip,
            path.string().c_str(),
            0
        )) {
        ++stats_.errors;
        std::cerr << "Cannot open ZIP: " << path << '\n';
        return;
    }

    scanZipMemory(zip, path.string(), depth);

    mz_zip_reader_end(&zip);
}

void Scanner::scanZipMemory(
    mz_zip_archive& zip,
    const std::string& prefix,
    int depth
) {
    const mz_uint count =
        mz_zip_reader_get_num_files(&zip);

    for (mz_uint i = 0; i < count; ++i) {
        mz_zip_archive_file_stat info{};

        if (!mz_zip_reader_file_stat(&zip, i, &info)) {
            ++stats_.errors;
            continue;
        }

        if (info.m_is_directory ||
            info.m_uncomp_size > MAX_ENTRY_SIZE) {
            continue;
        }

        size_t size = 0;

        void* extracted =
            mz_zip_reader_extract_to_heap(
                &zip,
                i,
                &size,
                0
            );

        if (!extracted) {
            ++stats_.errors;

            std::cerr << "Cannot extract: "
                      << info.m_filename << '\n';

            continue;
        }

        auto* begin =
            static_cast<unsigned char*>(extracted);

        Bytes data(begin, begin + size);

        mz_free(extracted);

        const std::string currentPath =
            prefix + "!" + info.m_filename;

        if (isZip(data.data(), data.size())) {
            if (depth < maxDepth_) {
                mz_zip_archive nested{};

                if (mz_zip_reader_init_mem(
                        &nested,
                        data.data(),
                        data.size(),
                        0
                    )) {

                    scanZipMemory(
                        nested,
                        currentPath,
                        depth + 1
                    );

                    mz_zip_reader_end(&nested);

                } else {
                    ++stats_.errors;
                }
            }

            continue;
        }

        ++stats_.filesScanned;

        auto offsets = findAll(data, signature_);

        if (!offsets.empty()) {
            ++stats_.infectedFiles;
            stats_.totalMatches += offsets.size();

            results_.push_back({
                currentPath,
                offsets
            });
        }
    }
}