#include <gtest/gtest.h>
#include <stdexcept>
#include "Word.h"
#include "Dictionary.h"

TEST(WordTest, BasicOperations) {
    Word w1("Кіт", "Cat", "Тварина");
    Word w2("Собака", "Dog");

    EXPECT_STREQ(w1.getUkr(), "Кіт");
    EXPECT_STREQ(w1.getEng(), "Cat");
    EXPECT_STREQ(w1.getDetails(), "Тварина");

    EXPECT_THROW(w2.getDetails(), std::runtime_error);

    EXPECT_TRUE(w1 < w2);
    EXPECT_TRUE(w2 >= w1);
}

TEST(DictionaryTest, CreationAndCopy) {
    const Dictionary empty;
    EXPECT_EQ(empty.size(), 0u);

    const Word data1[] = {
        Word("Яблуко", "Apple"),
        Word("Вода", "Water")
    };
    const Dictionary dict(data1, 2);
    ASSERT_EQ(dict.size(), 2u);

    const Dictionary& copy(dict);
    EXPECT_EQ(copy.size(), 2u);
    EXPECT_STREQ(copy.find("Вода").getEng(), "Water");
}

TEST(DictionaryTest, AddRemoveAndExceptions) {
    Dictionary dict;
    dict = dict + Word("Дім", "House");
    dict = dict + Word("Ліс", "Forest");
    dict = dict + Word("Гора", "Mountain");
    EXPECT_EQ(dict.size(), 3u);

    EXPECT_STREQ(dict.find("Ліс").getEng(), "Forest");

    dict = dict - "Ліс";
    EXPECT_EQ(dict.size(), 2u);

    EXPECT_THROW(dict.find("Океан"), std::runtime_error);
    EXPECT_THROW(dict - "Океан", std::runtime_error);
}

TEST(DictionaryTest, Sorting) {
    const Word data2[] = {
        Word("Сонце", "Sun"),
        Word("Будинок", "House"),
        Word("Книга", "Book")
    };
    Dictionary dict(data2, 3);

    EXPECT_NO_THROW(dict.sort(false));
    dict = dict - "Будинок";
    EXPECT_EQ(dict.size(), 2u);

    EXPECT_NO_THROW(dict.sort(true));
    EXPECT_STREQ(dict.find("Книга").getEng(), "Book");
}