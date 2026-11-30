#include <gtest/gtest.h>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "book.h"
#include "library.h"
#include "LibraryItem.h"
#include "Newspaper.h"
#include "Periodical.h"
#include "printCard.h"

// 1. Об'єкт похідного класу приймається функцією, що очікує посилання на базу
TEST(HierarchyTest, DerivedAcceptedByBaseReference) {
    Book b("INV-B1", "Clean Code", "Robert C. Martin", "9780132350884", 2008, 2);
    Periodical p("INV-P1", "National Geographic", 2024, 5, "щомісячно");
    Newspaper n("INV-N1", "The Times", 2024, "2024-05-15", 32);

    std::ostringstream oss;
    printCard(oss, b);
    printCard(oss, p);
    printCard(oss, n);

    const std::string output = oss.str();
    EXPECT_NE(output.find("INV-B1"), std::string::npos);
    EXPECT_NE(output.find("Clean Code"), std::string::npos);
    EXPECT_NE(output.find("INV-P1"), std::string::npos);
    EXPECT_NE(output.find("National Geographic"), std::string::npos);
    EXPECT_NE(output.find("INV-N1"), std::string::npos);
    EXPECT_NE(output.find("The Times"), std::string::npos);
}

// 2. Геттери бази повертають значення, передані через конструктор похідного класу
TEST(HierarchyTest, BaseGettersReturnValuesFromDerivedConstructor) {
    Book b("INV-100", "The Hobbit", "J.R.R. Tolkien", "9780547928227", 1937, 5);
    EXPECT_EQ(b.getInventoryId(), "INV-100");
    EXPECT_EQ(b.getTitle(), "The Hobbit");
    EXPECT_EQ(b.getYear(), 1937);

    Periodical p("INV-200", "Nature", 2023, 12, "щомісячно");
    EXPECT_EQ(p.getInventoryId(), "INV-200");
    EXPECT_EQ(p.getTitle(), "Nature");
    EXPECT_EQ(p.getYear(), 2023);

    Newspaper n("INV-300", "Kyiv Independent", 2025, "2025-03-10", 24);
    EXPECT_EQ(n.getInventoryId(), "INV-300");
    EXPECT_EQ(n.getTitle(), "Kyiv Independent");
    EXPECT_EQ(n.getYear(), 2025);
}

// 3. Колекція Library містить елементи різних динамічних типів і повертає їх у порядку додавання
TEST(HierarchyTest, LibraryStoresDifferentDynamicTypesInOrder) {
    Library lib;
    lib.addItem(std::make_unique<Book>("ID-1", "1984", "George Orwell", "9780451524935", 1949, 3));
    lib.addItem(std::make_unique<Periodical>("ID-2", "Science", 2022, 44, "щотижня"));
    lib.addItem(std::make_unique<Newspaper>("ID-3", "Guardian", 2024, "2024-01-20", 40));

    ASSERT_EQ(lib.size(), 3u);
    EXPECT_EQ(lib.at(0).getInventoryId(), "ID-1");
    EXPECT_EQ(lib.at(1).getInventoryId(), "ID-2");
    EXPECT_EQ(lib.at(2).getInventoryId(), "ID-3");

    EXPECT_NE(dynamic_cast<const Book*>(&lib.at(0)), nullptr);
    EXPECT_NE(dynamic_cast<const Periodical*>(&lib.at(1)), nullptr);
    EXPECT_NE(dynamic_cast<const Newspaper*>(&lib.at(2)), nullptr);
}

// 4. Видалення каталогу звільняє всі елементи (перевіряється через ASan без витоків)
TEST(HierarchyTest, LibraryDestructionFreesAllElements) {
    auto bookPtr = std::make_unique<Book>("ID-DEL-1", "Effective C++", "Scott Meyers", "", 2005, 1);
    bookPtr->addTag("cpp");
    bookPtr->addTag("oop");

    {
        Library tempLib;
        tempLib.addItem(std::move(bookPtr));
        tempLib.addItem(std::make_unique<Periodical>("ID-DEL-2", "Forbes", 2024, 3, "щомісячно"));
        tempLib.addItem(std::make_unique<Newspaper>("ID-DEL-3", "Le Monde", 2024, "2024-02-01", 28));
        EXPECT_EQ(tempLib.size(), 3u);
    }
    SUCCEED();
}

// 5. Віртуальні методи describe(), loanDays(), dailyFine() та clone() працюють поліморфно
TEST(HierarchyTest, VirtualMethodsAndCloneWorkPolymorphically) {
    Book b("ID-POLY", "Design Patterns", "GoF", "9780201633610", 1994, 2);
    b.addTag("patterns");

    const LibraryItem& baseRef = b;
    EXPECT_NE(baseRef.describe().find("Design Patterns"), std::string::npos);
    EXPECT_EQ(baseRef.loanDays(), 21);
    EXPECT_EQ(baseRef.dailyFine(), Money(2, 50));

    std::unique_ptr<LibraryItem> copy = baseRef.clone();
    ASSERT_NE(copy, nullptr);
    EXPECT_EQ(copy->getInventoryId(), "ID-POLY");
    EXPECT_EQ(copy->describe(), baseRef.describe());
}

// 6. Вибірка за роком працює однаково для книжки й періодичного видання
TEST(HierarchyTest, FilterByYearWorksUniformlyForBookAndPeriodical) {
    Library lib;
    lib.addItem(std::make_unique<Book>("ID-Y1", "Old Book", "Author A", "", 1998, 1));
    lib.addItem(std::make_unique<Periodical>("ID-Y2", "New Magazine", 2024, 1, "щомісячно"));
    lib.addItem(std::make_unique<Book>("ID-Y3", "New Book", "Author B", "", 2024, 2));
    lib.addItem(std::make_unique<Periodical>("ID-Y4", "Old Magazine", 1999, 8, "щомісячно"));

    std::vector<std::string> itemsFrom2024;
    for (const auto& itemPtr : lib.items()) {
        if (itemPtr->getYear() == 2024) {
            itemsFrom2024.push_back(itemPtr->getInventoryId());
        }
    }

    ASSERT_EQ(itemsFrom2024.size(), 2u);
    EXPECT_EQ(itemsFrom2024[0], "ID-Y2");
    EXPECT_EQ(itemsFrom2024[1], "ID-Y3");
}
