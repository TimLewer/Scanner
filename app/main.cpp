#include <malware_scanner/arg_parser.h>
#include <malware_scanner/scanner.h>
#include <chrono>
#include <iostream>

int main(int argc, char* argv[]) {
    // Validate argument count. 7 = 1 for program name + 2 for base + 2 for log + 2 for path
    if (argc != 7) {
        std::cerr << "Error: Invalid number of arguments" << std::endl;
        std::cerr << "Usage: " << argv[0]
                  << " --path <directory> --base <signatures.csv> --log <output.log>"
                  << std::endl;
        return 1;
    }

    // Parse arguments
    malware_scanner::ArgParser parser(argc, argv);
    if (!parser.IsValid()) {
        return 1;
    }

    try {
        // Start timing
        const auto start_time = std::chrono::high_resolution_clock::now();

        // Create scanner and perform scan
        malware_scanner::MalwareScanner scanner(
            parser.GetScanDirectory(),
            parser.GetSignatureDatabase(),
            parser.GetLogFile()
        );

        scanner.ScanDirectory();

        // Calculate execution time
        const auto end_time = std::chrono::high_resolution_clock::now();
        const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
            end_time - start_time
        );

        // Display results
        scanner.PrintResults();
        std::cout << "Execution time: " << duration.count() << " ms" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
