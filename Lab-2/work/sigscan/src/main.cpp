#include "scanner.h"

#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <iomanip>

void printHelp() {
    std::cout
        << "Usage:\n"
        << "sigscan <path> [--sig STRING] [--depth N] [--report file.csv]\n\n"
        << "Options:\n"
        << "  --sig STRING   Signature to search (default: TMP{VIRUS})\n"
        << "  --depth N      Maximum nested archive depth (default: 3)\n"
        << "  --report FILE  Save results to CSV file\n"
        << "  -h, --help     Show this help message\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printHelp();
        return 2;
    }

    std::string path;
    std::string signature = "TMP{VIRUS}";
    std::string reportFile;

    int depth = 3;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "-h" || arg == "--help") {
            printHelp();
            return 0;
        }
        else if (arg == "--sig") {
            if (i + 1 >= argc) {
                std::cerr << "Error: missing signature\n";
                return 2;
            }
            signature = argv[++i];
        }
        else if (arg == "--depth") {
            if (i + 1 >= argc) {
                std::cerr << "Error: missing depth\n";
                return 2;
            }

            try {
                depth = std::stoi(argv[++i]);

                if (depth < 0) {
                    std::cerr << "Error: depth must be >= 0\n";
                    return 2;
                }
            }
            catch (...) {
                std::cerr << "Error: invalid depth\n";
                return 2;
            }
        }
        else if (arg == "--report") {
            if (i + 1 >= argc) {
                std::cerr << "Error: missing report filename\n";
                return 2;
            }
            reportFile = argv[++i];
        }
        else if (!arg.empty() && arg[0] == '-') {
            std::cerr << "Error: unknown option " << arg << '\n';
            return 2;
        }
        else if (path.empty()) {
            path = arg;
        }
        else {
            std::cerr << "Error: too many paths\n";
            return 2;
        }
    }

    if (path.empty() || signature.empty()) {
        std::cerr << "Error: path and signature are required\n";
        return 2;
    }

    auto start = std::chrono::steady_clock::now();

    Scanner scanner(signature, depth);
    scanner.scanPath(path);

    auto finish = std::chrono::steady_clock::now();

    auto elapsed =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            finish - start
        ).count();

    const auto& results = scanner.getResults();
    const auto& stats = scanner.getStats();

    for (const auto& result : results) {
        std::cout << result.path << ": ";

        for (std::size_t i = 0; i < result.offsets.size(); ++i) {
            if (i > 0) {
                std::cout << ", ";
            }

            std::cout << result.offsets[i];
        }

        std::cout << '\n';
    }

    std::cout << "\nStatistics:\n";
    std::cout << "Files scanned: " << stats.filesScanned << '\n';
    std::cout << "Infected files: " << stats.infectedFiles << '\n';
    std::cout << "Total matches: " << stats.totalMatches << '\n';
    std::cout << "Errors: " << stats.errors << '\n';
    std::cout << "Scan time: " << elapsed << " ms\n";

    if (!reportFile.empty()) {
        std::ofstream report(reportFile);

        if (!report) {
            std::cerr << "Error: cannot create report file\n";
            return 2;
        }

        report << "path,offsets\n";

        for (const auto& result : results) {
            report << '"' << result.path << "\",\"";

            for (std::size_t i = 0;
                 i < result.offsets.size(); ++i) {

                if (i > 0) {
                    report << ' ';
                }

                report << result.offsets[i];
            }

            report << "\"\n";
        }

        std::cout << "Report saved: " << reportFile << '\n';
    }

    if (stats.errors > 0) {
        return 2;
    }

    return stats.infectedFiles > 0 ? 1 : 0;
}