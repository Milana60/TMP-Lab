#include "search.h"

#include <algorithm>
#include <functional>
#include <fstream>
#include <stdexcept>

std::vector<std::uint64_t> findAll(
    const Bytes& data,
    const std::string& sig
) {
    std::vector<std::uint64_t> result;

    if (sig.empty() || data.size() < sig.size()) {
        return result;
    }

    std::boyer_moore_horspool_searcher searcher(
        sig.begin(), sig.end()
    );

    auto it = data.begin();

    while (it != data.end()) {
        it = std::search(it, data.end(), searcher);

        if (it == data.end()) {
            break;
        }

        result.push_back(it - data.begin());
        ++it;
    }

    return result;
}

std::vector<std::uint64_t> findInFile(
    const std::filesystem::path& file,
    const std::string& sig,
    std::size_t blockSize
) {
    std::vector<std::uint64_t> result;

    if (sig.empty() || blockSize == 0) {
        return result;
    }

    std::ifstream in(file, std::ios::binary);

    if (!in) {
        throw std::runtime_error("Cannot open file");
    }

    Bytes buf;
    std::uint64_t bufStart = 0;

    while (true) {
        Bytes block(blockSize);

        in.read(
            reinterpret_cast<char*>(block.data()),
            static_cast<std::streamsize>(block.size())
        );

        std::streamsize bytesRead = in.gcount();

        if (bytesRead == 0) {
            break;
        }

        block.resize(static_cast<std::size_t>(bytesRead));

        buf.insert(buf.end(), block.begin(), block.end());

        auto positions = findAll(buf, sig);

        for (auto position : positions) {
            std::uint64_t absolutePosition = bufStart + position;

            if (result.empty() || absolutePosition >= result.back() + sig.size()) {
                result.push_back(absolutePosition);
            }
        }

        std::size_t overlap = sig.size() - 1;

        if (buf.size() > overlap) {
            std::size_t removeCount = buf.size() - overlap;

            buf.erase(buf.begin(), buf.begin() + removeCount);

            bufStart += removeCount;
        }
    }

    return result;
}