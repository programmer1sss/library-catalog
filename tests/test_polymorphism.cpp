#include <gtest/gtest.h>
#include <memory>
#include <string>
#include <typeinfo>
#include <vector>

#include "book.h"
#include "library.h"
#include "LibraryItem.h"
#include "Money.h"
#include "Newspaper.h"
#include "Periodical.h"

namespace {

// Тестовий клас-нащадок із лічильником викликів деструктора
// та перевіркою розширюваності ієрархії без зміни Library.
class TrackedAudiobook final : public LibraryItem {
public:
    TrackedAudiobook(std::string id, std::string title, int year, int* destroyedCounter)
        : LibraryItem(std::move(id), std::move(title), year),
          destroyedCounter_(destroyedCounter) {}

    ~TrackedAudiobook() override {
        if (destroyedCounter_) {
            ++(*destroyedCounter_);
        }
    }

    std::string describe() const override {
        return "[Аудіокнига] ID: " + getInventoryId() + " | Назва: " + getTitle();
    }

    int loanDays() const override { return 30; }

    Money dailyFine() const override { return Money(1, 50); }

    std::unique_ptr<LibraryItem> clone() const override {
        return std::make_unique<TrackedAudiobook>(
            getInventoryId(), getTitle(), getYear(), destroyedCounter_);
    }

private:
    int* destroyedCounter_ = nullptr;
};

} // namespace

// 1. Виклик через std::unique_ptr<LibraryItem> повертає значення нащадка
TEST(PolymorphismTest, UniquePtrCallsDerivedMethods) {
    std::unique_ptr<LibraryItem> item = std::make_unique<Book>(
        "INV-B1", "Clean Code", "Robert C. Martin", "9780132350884", 2008, 3);

    EXPECT_NE(item->describe().find("[Книга]"), std::string::npos);
    EXPECT_NE(item->describe().find("Robert C. Martin"), std::string::npos);
    EXPECT_EQ(item->loanDays(), 21);
    EXPECT_EQ(item->dailyFine(), Money(2, 50));
}

// 2. Два різні нащадки дають різні терміни видачі та різні штрафи
TEST(PolymorphismTest, DifferentDerivedTypesReturnDifferentLoanDays) {
    std::unique_ptr<LibraryItem> book = std::make_unique<Book>(
        "INV-B2", "1984", "George Orwell", "9780451524935", 1949, 2);
    std::unique_ptr<LibraryItem> periodical = std::make_unique<Periodical>(
        "INV-P1", "National Geographic", 2024, 5, "щомісячно");
    std::unique_ptr<LibraryItem> newspaper = std::make_unique<Newspaper>(
        "INV-N1", "The Times", 2024, "2024-05-15", 32);

    EXPECT_NE(book->loanDays(), periodical->loanDays());
    EXPECT_NE(periodical->loanDays(), newspaper->loanDays());
    EXPECT_EQ(book->loanDays(), 21);
    EXPECT_EQ(periodical->loanDays(), 7);
    EXPECT_EQ(newspaper->loanDays(), 1);
}

// 3. Сума денних штрафів по каталогу з трьох елементів дорівнює очікуваній
TEST(PolymorphismTest, TotalDailyFineAcrossMixedCatalog) {
    Library lib;
    lib.addItem(std::make_unique<Book>(
        "INV-B1", "1984", "George Orwell", "9780451524935", 1949, 1));        // 2.50 грн
    lib.addItem(std::make_unique<Periodical>(
        "INV-P1", "Science", 2024, 10, "щотижня"));                            // 5.00 грн
    lib.addItem(std::make_unique<Newspaper>(
        "INV-N1", "Daily News", 2024, "2024-06-01", 16));                      // 10.00 грн

    // 2.50 + 5.00 + 10.00 = 17.50 грн
    EXPECT_EQ(lib.totalDailyFine(), Money(17, 50));
}

// 4. Фільтр за предикатом повертає правильну кількість описів
TEST(PolymorphismTest, FilterDescriptionsReturnsMatchingCount) {
    Library lib;
    lib.addItem(std::make_unique<Book>(
        "INV-B1", "Кобзар", "Тарас Шевченко", "", 1840, 2));                   // 21 день
    lib.addItem(std::make_unique<Periodical>(
        "INV-P1", "Світ науки", 2026, 7, "щомісячно"));                        // 7 днів
    lib.addItem(std::make_unique<Newspaper>(
        "INV-N1", "Газета", 2025, "2025-01-10", 12));                          // 1 день

    auto longLoan = lib.filterDescriptions([](const LibraryItem& item) {
        return item.loanDays() >= 7;
    });

    ASSERT_EQ(longLoan.size(), 2u);
    EXPECT_NE(longLoan[0].find("Кобзар"), std::string::npos);
    EXPECT_NE(longLoan[1].find("Світ науки"), std::string::npos);
}

// 5. clone() створює незалежний об'єкт того самого динамічного типу
TEST(PolymorphismTest, ClonePreservesDynamicTypeAndContent) {
    std::unique_ptr<LibraryItem> original = std::make_unique<Periodical>(
        "INV-P9", "Nature", 2025, 42, "щомісячно");

    std::unique_ptr<LibraryItem> copy = original->clone();

    ASSERT_NE(copy, nullptr);
    EXPECT_NE(copy.get(), original.get());
    EXPECT_EQ(typeid(*copy), typeid(*original));
    EXPECT_EQ(copy->describe(), original->describe());
    EXPECT_EQ(copy->loanDays(), original->loanDays());
    EXPECT_EQ(copy->dailyFine(), original->dailyFine());
}

// 6. Знищення каталогу та виклик clear() викликають деструктори всіх елементів
TEST(PolymorphismTest, DestructionAndClearInvokeDerivedDestructors) {
    int destroyedCount = 0;

    {
        Library lib;
        for (int i = 0; i < 4; ++i) {
            lib.addItem(std::make_unique<TrackedAudiobook>(
                "INV-A" + std::to_string(i),
                "Audio #" + std::to_string(i),
                2024,
                &destroyedCount));
        }
        EXPECT_EQ(destroyedCount, 0);

        // Перевірка сценарію очищення методом clear() (Крок 8)
        lib.clear();
        EXPECT_EQ(lib.size(), 0u);
        EXPECT_EQ(destroyedCount, 4);

        // Повторне наповнення перед виходом зі scope
        lib.addItem(std::make_unique<TrackedAudiobook>(
            "INV-A99", "Final Audio", 2025, &destroyedCount));
    }

    EXPECT_EQ(destroyedCount, 5);
}

// 7. Додавання нового різновиду елемента працює з усіма операціями Library без змін у Library
TEST(PolymorphismTest, ExtendingWithNewDerivedClassRequiresNoLibraryChanges) {
    int destroyed = 0;
    Library lib;
    lib.addItem(std::make_unique<Book>(
        "INV-B1", "Dune", "Frank Herbert", "9780441172719", 1965, 1));        // 21 дн., 2.50
    lib.addItem(std::make_unique<TrackedAudiobook>(
        "INV-A1", "Dune (Audio)", 2021, &destroyed));                          // 30 дн., 1.50

    EXPECT_EQ(lib.totalDailyFine(), Money(4, 0));

    const LibraryItem* longest = lib.findLongestLoanItem();
    ASSERT_NE(longest, nullptr);
    EXPECT_EQ(longest->getInventoryId(), "INV-A1");
    EXPECT_EQ(longest->loanDays(), 30);

    auto matching = lib.filterDescriptions([](const LibraryItem& it) {
        return it.getYear() > 2000;
    });
    ASSERT_EQ(matching.size(), 1u);
    EXPECT_NE(matching[0].find("[Аудіокнига]"), std::string::npos);
}