#include <gtest/gtest.h>
#include <algorithm>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Algorithms.h"
#include "book.h"
#include "Catalog.h"

// 1. Додавання елементів та перевірка розміру для трьох різних типів
TEST(TemplatesTest, AddAndSizeForThreeDifferentTypes) {
    Catalog<int> intCat;
    EXPECT_TRUE(intCat.empty());
    intCat.add(10);
    intCat.add(20);
    EXPECT_EQ(intCat.size(), 2u);
    EXPECT_FALSE(intCat.empty());
    EXPECT_EQ(intCat.at(0), 10);
    EXPECT_EQ(intCat.at(1), 20);

    Catalog<std::string> strCat;
    strCat.add("C++17");
    strCat.add("Templates");
    strCat.add("RAII");
    EXPECT_EQ(strCat.size(), 3u);
    EXPECT_EQ(strCat.at(2), "RAII");

    Catalog<Book> bookCat;
    bookCat.add(Book("INV-1", "1984", "George Orwell", "9780451524935", 1949, 3));
    bookCat.add(Book("INV-2", "Clean Code", "Robert C. Martin", "9780132350884", 2008, 1));
    EXPECT_EQ(bookCat.size(), 2u);
    EXPECT_EQ(bookCat.at(0).getTitle(), "1984");
    EXPECT_EQ(bookCat.at(1).getTitle(), "Clean Code");

    EXPECT_THROW((void)intCat.at(5), std::out_of_range);
}

// 2. Зростання місткості подвоєнням, починаючи з 4
TEST(TemplatesTest, CapacityDoublesStartingFromFour) {
    Catalog<int> cat;
    EXPECT_EQ(cat.capacity(), 0u);

    const std::vector<std::size_t> expectedCaps = {4, 4, 4, 4, 8, 8, 8, 8, 16};
    std::vector<std::size_t> actualCaps;

    for (int i = 1; i <= 9; ++i) {
        cat.add(i * 10);
        actualCaps.push_back(cat.capacity());
    }

    EXPECT_EQ(actualCaps, expectedCaps);
    EXPECT_EQ(cat.size(), 9u);
}

// 3. Копіювання контейнера (конструктор та присвоєння) з незалежністю копії
TEST(TemplatesTest, CopyCreatesIndependentDeepCopy) {
    Catalog<Book> original;
    Book b1("INV-1", "Dune", "Frank Herbert", "9780441172719", 1965, 2);
    b1.addTag("sci-fi");
    original.add(b1);
    original.add(Book("INV-2", "The Hobbit", "J.R.R. Tolkien", "9780547928227", 1937, 1));

    Catalog<Book> copyCtor(original);
    Catalog<Book> copyAssign;
    copyAssign = original;

    // Змінюємо стан першої книги в оригіналі (видаємо примірник)
    ASSERT_TRUE(original.at(0).lend());
    original.add(Book("INV-3", "Neuromancer", "William Gibson", "9780441569595", 1984, 4));

    // Оригінал змінився, а копії залишилися недоторканими
    EXPECT_EQ(original.size(), 3u);
    EXPECT_EQ(original.at(0).getAvailableCopies(), 1);

    EXPECT_EQ(copyCtor.size(), 2u);
    EXPECT_EQ(copyCtor.at(0).getAvailableCopies(), 2);
    EXPECT_EQ(copyCtor.at(0).getTags().at(0), "sci-fi");

    EXPECT_EQ(copyAssign.size(), 2u);
    EXPECT_EQ(copyAssign.at(0).getAvailableCopies(), 2);
}

// 4. Переміщення (конструктор та присвоєння) залишає джерело порожнім
TEST(TemplatesTest, MoveLeavesSourceEmpty) {
    Catalog<std::string> source;
    source.add("Alpha");
    source.add("Beta");
    source.add("Gamma");

    Catalog<std::string> movedCtor(std::move(source));
    EXPECT_EQ(movedCtor.size(), 3u);
    EXPECT_EQ(movedCtor.at(1), "Beta");
    EXPECT_EQ(source.size(), 0u);
    EXPECT_EQ(source.capacity(), 0u);
    EXPECT_TRUE(source.empty());

    Catalog<std::string> movedAssign;
    movedAssign = std::move(movedCtor);
    EXPECT_EQ(movedAssign.size(), 3u);
    EXPECT_EQ(movedAssign.at(2), "Gamma");
    EXPECT_EQ(movedCtor.size(), 0u);
    EXPECT_EQ(movedCtor.capacity(), 0u);
    EXPECT_TRUE(movedCtor.empty());
}

// 5. Робота циклу за діапазоном (range-based for) та сумісність зі стандартними алгоритмами
TEST(TemplatesTest, RangeBasedForAndStandardAlgorithms) {
    Catalog<int> c;
    for (int v : {5, 1, 4, 2, 3}) {
        c.add(v);
    }

    std::sort(c.begin(), c.end());

    std::vector<int> collected;
    for (const auto& v : c) {
        collected.push_back(v);
    }

    const std::vector<int> expected = {1, 2, 3, 4, 5};
    EXPECT_EQ(collected, expected);

    auto evenCount = std::count_if(c.cbegin(), c.cend(), [](int x) {
        return x % 2 == 0;
    });
    EXPECT_EQ(evenCount, 2);
}

// 6. findIf із предикатом, який знаходить елемент та який не знаходить нічого
TEST(TemplatesTest, FindIfReturnsPointerOrNullptrWhenNotFound) {
    Catalog<int> nums;
    for (int v : {3, 7, 11, 15}) {
        nums.add(v);
    }

    int* found = findIf(nums, [](int x) { return x > 10; });
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(*found, 11);

    // Предикат не виконується для жодного елемента
    int* notFound = findIf(nums, [](int x) { return x % 2 == 0; });
    EXPECT_EQ(notFound, nullptr);

    // Перевірка на порожньому контейнері
    Catalog<int> emptyNums;
    EXPECT_EQ(findIf(emptyNums, [](int) { return true; }), nullptr);
}

// 7. reduce на непорожньому та порожньому контейнері
TEST(TemplatesTest, ReduceOnPopulatedAndEmptyContainer) {
    Catalog<int> nums;
    for (int v : {2, 4, 6, 8}) {
        nums.add(v);
    }

    int sum = reduce(nums, 0, [](int acc, int x) { return acc + x; });
    EXPECT_EQ(sum, 20);

    Catalog<int> emptyNums;
    int emptySum = reduce(emptyNums, 42, [](int acc, int x) { return acc + x; });
    EXPECT_EQ(emptySum, 42);
}

// 8. Вибір спеціалізації printAll для Catalog<bool> vs загального шаблону
TEST(TemplatesTest, SpecializationSelectionForBoolVsArithmetic) {
    Catalog<int> intCat;
    intCat.add(1);
    intCat.add(0);

    std::ostringstream intOut;
    printAll(intCat, intOut);
    EXPECT_EQ(intOut.str(), "1, 0\n");

    Catalog<bool> boolCat;
    boolCat.add(true);
    boolCat.add(false);
    boolCat.add(true);

    std::ostringstream boolOut;
    printAll(boolCat, boolOut);
    EXPECT_EQ(boolOut.str(), "так, ні, так\n");
}

// 9. Додаткова перевірка transformTo (перетворення Catalog<Book> у Catalog<std::string>)
TEST(TemplatesTest, TransformToExtractsBookTitles) {
    Catalog<Book> shelf;
    shelf.add(Book("INV-1", "1984", "George Orwell", "9780451524935", 1949, 2));
    shelf.add(Book("INV-2", "The Hobbit", "J.R.R. Tolkien", "9780547928227", 1937, 1));

    Catalog<std::string> titles = transformTo(shelf, [](const Book& b) {
        return b.getTitle();
    });

    ASSERT_EQ(titles.size(), 2u);
    EXPECT_EQ(titles.at(0), "1984");
    EXPECT_EQ(titles.at(1), "The Hobbit");
}