#include <gtest/gtest.h>
#include "../include/palindrom.hpp"

TEST(PalindromTest, BasicPalindrom) {
    EXPECT_TRUE(palindrom("A man a plan a canal Panama"));
}

TEST(PalindromTest, BasicNonPalindrom) {
    EXPECT_FALSE(palindrom("Hello World"));
}

TEST(PalindromTest, EmptyString) {
    EXPECT_TRUE(palindrom(""));
}

TEST(PalindromTest, SingleCharacter) {
    EXPECT_TRUE(palindrom("a"));
    EXPECT_TRUE(palindrom("A"));
    EXPECT_TRUE(palindrom("5"));
}

TEST(PalindromTest, WithPunctuation) {
    EXPECT_TRUE(palindrom("Madam, I'm Adam"));
    EXPECT_TRUE(palindrom("Race car!"));
    EXPECT_TRUE(palindrom("No 'x' in Nixon"));
}

TEST(PalindromTest, CaseInsensitive) {
    EXPECT_TRUE(palindrom("RaceCar"));
    EXPECT_TRUE(palindrom("MaDaM"));
    EXPECT_TRUE(palindrom("LeVel"));
}

TEST(PalindromTest, NumbersAndLetters) {
    EXPECT_TRUE(palindrom("1a1"));
    EXPECT_TRUE(palindrom("2bb2"));
    EXPECT_FALSE(palindrom("1a2"));
}

TEST(PalindromTest, LongPalindrom) {
    EXPECT_TRUE(palindrom("Able was I ere I saw Elba"));
}

TEST(PalindromTest, OnlyPunctuation) {
    EXPECT_TRUE(palindrom("!!!"));
    EXPECT_TRUE(palindrom(".,!"));
    EXPECT_TRUE(palindrom("   "));
}

TEST(PalindromTest, MixedCasePunctuation) {
    EXPECT_TRUE(palindrom("A Santa at NASA"));
    EXPECT_TRUE(palindrom("Was it a car or a cat I saw?"));
}