#include "gpak/gpak.hpp"

#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <iostream>

static void print_usage(const char* program) {
    std::cerr << "Usage: " << program << " [options] <file.gpak>\n"
              << "\n"
              << "Options:\n"
              << "  -o, --output <dir>  Output directory (default: <name>_extracted)\n"
              << "  -h, --help          Show this help message\n";
}

int main(int argc, char* argv[]) {
    std::string input;
    std::string output;

    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "-h") == 0 ||
            std::strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return EXIT_SUCCESS;
        }
        if (std::strcmp(argv[i], "-o") == 0 ||
            std::strcmp(argv[i], "--output") == 0) {
            if (i + 1 >= argc) {
                std::cerr << "Error: " << argv[i] << " requires an argument\n";
                return EXIT_FAILURE;
            }
            output = argv[++i];
        } else if (input.empty()) {
            input = argv[i];
        } else {
            std::cerr << "Error: unexpected argument: " << argv[i] << "\n";
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
    }

    if (input.empty()) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    // Default output: <stem>_extracted
    std::filesystem::path out_dir;
    if (output.empty()) {
        out_dir = std::filesystem::path(input).stem().string() + "_extracted";
    } else {
        out_dir = output;
    }

    try {
        gpak::Archive archive(input);
        std::cout << "Extracting " << archive.entry_count()
                  << " entries from " << input << " -> " << out_dir << "/\n";

        for (size_t i = 0; i < archive.entry_count(); ++i) {
            const auto& e = archive.entry(i);
            std::cout << e.path << "\n";
            archive.extract_entry(i, out_dir);
        }

        std::cout << "Done.\n";
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
