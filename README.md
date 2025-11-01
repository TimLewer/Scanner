# Malware Scanner

A tech task with command line utility that scans files in a specified directory to find malicious files.

## Checklist

- [x] The path to the root directory to be scanned is passed to the utility as a parameter.
- [x] Scanning must be recursive, including access to subdirectories.
- [x] The "maliciousness" of a file is determined by calculating the MD5 hash of its contents and searching for this hash among the specified ones.
- [x] After the utility completes, a scan report should be displayed to the user in the console. This report should contain the following information:
  - [x] Total number of files processed
  - [x] Number of "malicious" files detected
  - [x] Number of file analysis errors (e.g., insufficient permissions to read a file)
  - [x] Utility execution time
- [x] During the scan, the utility should log information about the "malicious" files detected.
- [x] Minimum logged information:
  - [x] File path
  - [x] Hash
  - [x] Verdict
- [x] Use a text file as a log file; the path to the file is also passed to the utility as input.
- [x] File sizes may exceed the amount of available RAM.

## Project Structure

```
Scanner/
├── app/                         # Application entry point
│   ├── main.cpp                 # CLI application
├── malware_scanner_lib/         # Core library
│   ├── include/malware_scanner/
│   │   ├── scanner.h            # Main scanner class
│   │   ├── md5_hash.h           # MD5 hashing (streaming)
│   │   ├── arg_parser.h         # Command-line parser
│   │   └── string_utils.h       # String utilities
│   ├── src/
│   │   ├── scanner.cpp
│   │   ├── md5_hash.cpp
│   │   ├── arg_parser.cpp
│   │   └── string_utils.cpp
│   └── CMakeLists.txt
├── tests/                        # Unit tests (GTest)
│   ├── test.cpp
│   └── CMakeLists.txt
└── CMakeLists.txt                # Root build configuration
```

## Requirements:

- **C++20** compatible compiler (MSVC 2019+, GCC 10+, Clang 11+)
- **CMake** 3.21 or higher
- **Git** (for GTest download via FetchContent)

## Building on Windows

### Using MinGW

```bash
mkdir build && cd build
cmake .. -G "MinGW Makefiles"
cmake --build .
ctest --output-on-failure
```

## Building on Linux or macOS

```bash
# Create build directory
mkdir build && cd build

# Configure
cmake ..

# Build
make -j$(nproc)

# Run tests
ctest --output-on-failure
```

## Usage

### Via Terminal or Powershell

```bash
malware_scanner --path <directory> --base <signatures.csv> --log <output.log>
```

### Arguments

| Flag | Description | Example |
|------|-------------|---------|
| `--path` | Root directory to scan recursively | `/home/user/Downloads` |
| `--base` | csv file with malware signatures   | `signatures.csv`       |
| `--log`  | Output log file path               | `scan_results.log`     |

### Signature Database Format

The signature database is a csv file with format:
```
<md5_hash>;<malware_name>
```

Example (signatures.csv):
```csv
6798000687837dd66bf2b27881a82908;Exploit
4cdd8321e6f38a319522da8720cf1e9b;Dropper
5dbedfd80e0c07990fad4ee71f8029dc;Downloader
```

## Output Example

### Console Output
```
Scan results:
Files scanned: 4
Files with errors: 0
Malicious files detected: 3
Execution time: 0 ms
```

### Log File (scan_log.txt)
```
Malware scan started
Scanning directory: "test_folder"
Loaded 3 malware signatures

[MALWARE DETECTED] "test_folder/test1.txt"
    Hash: 6798000687837dd66bf2b27881a82908
    Verdict: Exploit
[MALWARE DETECTED] "test_folder/test2.txt"
    Hash: 4cdd8321e6f38a319522da8720cf1e9b
    Verdict: Dropper
[MALWARE DETECTED] "test_folder/test3.txt"
    Hash: 5dbedfd80e0c07990fad4ee71f8029dc
    Verdict: Downloader

Scan Completed
```
