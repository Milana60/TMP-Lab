#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <filesystem>
#include <miniz.h>

struct ScanResult {
    std::string path;
    std::vector<std::uint64_t> offsets;
};

struct ScanStats {
    std::size_t filesScanned = 0;
    std::size_t infectedFiles = 0;
    std::size_t totalMatches = 0;
    std::size_t errors = 0;
};

class Scanner {
public:
    explicit Scanner(
        std::string signature = "TMP{VIRUS}",
        int maxDepth = 3
    );

    void scanPath(const std::filesystem::path& path);

    const std::vector<ScanResult>& getResults() const;
    const ScanStats& getStats() const;

private:
    std::string signature_;
    int maxDepth_;

    std::vector<ScanResult> results_;
    ScanStats stats_;

    void scanZipFile(const std::filesystem::path& path, int depth);

    void scanZipMemory(
        mz_zip_archive& zip,
        const std::string& prefix,
        int depth
    );
};