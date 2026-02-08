#include <gtest/gtest.h>
#include "HashDatabase.h"
#include <fstream>
#include <filesystem>

using namespace scanner;
namespace fs = std::filesystem;

TEST(HashDbTest, LoadAndFind) {
    fs::path tmp = fs::temp_directory_path() / "hashdb_test.csv";
    {
        std::ofstream out(tmp);
        out << "a9963513d093ffb2bc7ceb9807771ad4;Exploit\n";
        out << "AC6204FFEB36D2320E52F1D551CFA370;Dropper\n";
    }
    HashDatabase db(tmp.string());
    EXPECT_EQ(db.findVerdict("a9963513d093ffb2bc7ceb9807771ad4"), "Exploit");
    EXPECT_EQ(db.findVerdict("ac6204ffeb36d2320e52f1d551cfa370"), "Dropper");
    EXPECT_EQ(db.findVerdict("ffffffffffffffffffffffffffffffff"), "");
    fs::remove(tmp);
}



