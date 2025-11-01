#include <gtest/gtest.h>
#include <malware_scanner/arg_parser.h>
#include <malware_scanner/scanner.h>
#include <malware_scanner/md5_hash.h>
#include <malware_scanner/string_utils.h>

#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;
using namespace malware_scanner;

class MakeFile : public ::testing::Test {

protected:
    fs::path dir;
    fs::path scan_dir;
    fs::path virus;
    fs::path log;

    /**
     * @brief SetUp
     * Warm up and setup function for tests
     */
    void SetUp() override {
        std::string name = "scan_test";
        dir         = std::filesystem::temp_directory_path() / name;
        scan_dir    = dir / "scan";
        virus       = dir / "virus.csv";
        log         = dir / "log.txt";

        std::filesystem::create_directories(scan_dir);
        std::ofstream fd(virus);

        fd << "a9963513d093ffb2bc7ceb9807771ad4;Exploit\n";
        fd << "ac6204ffeb36d2320e52f1d551cfa370;Dropper\n";
        fd << "8ee70903f43b227eeb971262268af5a8;Downloader\n";
        fd << "098f6bcd4621d373cade4e832627b4f6;TestVir\n";

        fd.close();
        std::ofstream(log).close();
    }

    void TearDown() override {
        std::filesystem::remove_all(dir);
    }

    void CreateFile(const fs::path& path, const std::string& con) {
        std::ofstream fd(path, std::ios::binary);
        fd << con;
        fd.close();
    }
};

TEST_F(MakeFile, ArgParser_Parse) {
    char* argv[] = {
        (char*)"pr",
        (char*) "--path", (char*)scan_dir.c_str(),
        (char*) "--base", (char*)virus.c_str(),
        (char*) "--log", (char*)log.c_str(),
    };

    ArgParser p(7, argv);

    EXPECT_EQ(p.GetScanDirectory(), scan_dir);
    EXPECT_EQ(p.GetSignatureDatabase(), virus);
    EXPECT_EQ(p.GetLogFile(), log);
}

TEST_F(MakeFile, ArgParser_CheckValid_True) {
    char* argv[] = {
        (char*)"pr",
        (char*) "--path", (char*)scan_dir.c_str(),
        (char*) "--base", (char*)virus.c_str(),
        (char*) "--log", (char*)log.c_str(),
    };

    ArgParser p(7, argv);

    EXPECT_TRUE(p.IsValid());
}

TEST_F(MakeFile, ArgParser_CheckValid_False) {
    fs::path fake = dir / "fake";
    char* argv[] = {
        (char*)"pr",
        (char*) "--path", (char*)fake.c_str(),
        (char*) "--base", (char*)virus.c_str(),
        (char*) "--log", (char*)log.c_str(),
    };

    ArgParser p(7, argv);

    EXPECT_FALSE(p.IsValid());
}

TEST_F(MakeFile, Scanner) {
    CreateFile(scan_dir / "virus.exe", "hello");
    CreateFile(scan_dir / "good.txt", "meow");
    CreateFile(scan_dir / "meow.dll", "test");

    MalwareScanner scanner(scan_dir, virus, log);
    scanner.ScanDirectory();
    EXPECT_EQ(scanner.GetMaliciousCount(), 1);
    EXPECT_EQ(scanner.GetTotalFiles(), 3);
}

TEST(HashTest, MD5hash) {
    std::stringstream check1("hello");
    EXPECT_EQ(hash::MD5Hash(check1), "5d41402abc4b2a76b9719d911017c592");

    std::stringstream check2("test");
    EXPECT_EQ(hash::MD5Hash(check2), "098f6bcd4621d373cade4e832627b4f6");
    
    std::stringstream check3("");
    EXPECT_EQ(hash::MD5Hash(check3), "d41d8cd98f00b204e9800998ecf8427e");
}

TEST(StringTest, Trim) {
    EXPECT_EQ(string_utils::Trim(" meow "), "meow");
    EXPECT_EQ(string_utils::Trim("\nmeow\n"), "meow");
    EXPECT_EQ(string_utils::Trim("\tmeow\t"), "meow");
    EXPECT_EQ(string_utils::Trim("meow"), "meow");
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest();
    return RUN_ALL_TESTS();
}
