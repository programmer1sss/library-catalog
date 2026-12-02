#include <iostream>
#include <vector>
#include <cassert>
#include <algorithm>
#include <set>
#include <sstream>
#include <string>
#include <fstream>
#include <memory>
#include "book.h"
#include "TagList.h"
#include "Money.h"
#include "library.h"
#include "Periodical.h"
#include "Newspaper.h"
#include "printCard.h"
#include "Reader.h"
#include "Loan.h"
#include "Algorithms.h"
#include "Catalog.h"

void print(const Book &b)
{
    std::cout << "Назва: " << b.getTitle()
              << " | Автор: " << b.getAuthor()
              << " | ISBN: " << b.getIsbn()
              << " | Рік: " << b.getYear()
              << " | Усього: " << b.getTotalCopies()
              << " | Доступно: " << b.getAvailableCopies()
              << " | Видано: " << b.lentOut()
              << " | Є в наявності? "
              << (b.isAvailable() ? "так" : "ні")
              << " | Старша за 2000? "
              << (b.isOlderThan(2000) ? "так" : "ні")
              << std::endl;
}

void printSeparator(const std::string &title)
{
    std::cout << "\n==========================================\n";
    std::cout << " " << title << "\n";
    std::cout << "==========================================\n";
}

int main()
{
    std::cout << "Каталог книг" << std::endl;
    std::cout << "------------" << std::endl;

    std::vector<Book> catalog;
    catalog.reserve(4);
    catalog.emplace_back("1984", "George Orwell", "9780451524935", 1949, 3);
    catalog.emplace_back("The Hobbit", "J.R.R. Tolkien", "9780547928227", 1937, 2);
    catalog.emplace_back("Clean Code", "Robert C. Martin", "9780132350884", 2008, 1);
    catalog.emplace_back("The Pragmatic Programmer", "Andrew Hunt", "9780201616224", 1999, 4);

    for (const auto &book : catalog) print(book);

    std::cout << "\n--- Демонстрація операцій на першій книзі ---" << std::endl;
    Book &b = catalog[0];
    print(b);

    std::cout << "\nlend() -> " << (b.lend() ? "true" : "false") << std::endl;
    print(b);
    std::cout << "\nlend() -> " << (b.lend() ? "true" : "false") << std::endl;
    print(b);
    std::cout << "\nlend() -> " << (b.lend() ? "true" : "false") << std::endl;
    print(b);
    std::cout << "\nlend() (немає що видавати) -> "
              << (b.lend() ? "true" : "false") << std::endl;
    std::cout << "\nreturnCopy() -> " << (b.returnCopy() ? "true" : "false") << std::endl;
    print(b);
    std::cout << "\naddCopies(2) -> " << (b.addCopies(2) ? "true" : "false") << std::endl;
    print(b);
    std::cout << "\naddCopies(0) (некоректно) -> "
              << (b.addCopies(0) ? "true" : "false") << std::endl;
    print(b);
    assert(b.checkInvariant());

    std::cout << "\nTagList demo (крок 1: без деструктора)\n";
    TagList tags(4);
    tags.add("cpp");
    tags.add("raii");
    std::cout << "size = " << tags.size() << '\n';
    std::cout << "Готово. ASan не повинен скаржитися (деструктор уже додано).\n";

    // ────────────────────────────────────────────────────────────
    // ЛР5: Крок 1–6
    // ────────────────────────────────────────────────────────────
    printSeparator("ЛР5: Крок 1. Каркас типу Money");
    Money m1(12, 50);
    Money m2(100, 0);
    std::cout << "m1: " << m1.hryvnias() << " грн " << m1.kopecks() << " коп\n";
    std::cout << "m2: " << m2.hryvnias() << " грн " << m2.kopecks() << " коп\n";
    std::cout << "m1 (у копійках): " << m1.totalCents() << "\n";
    std::cout << "m2 (у копійках): " << m2.totalCents() << "\n";

    printSeparator("ЛР5: Крок 2. Арифметика через канонічну пару");
    Money a(100, 50);
    Money bb(25, 25);
    Money sum = a + bb;
    Money diff = a - bb;
    Money mul1 = a * 3;
    Money mul2 = 3 * a;
    Money neg = -a;
    std::cout << "a + b = " << sum.hryvnias() << " грн " << sum.kopecks() << " коп\n";
    std::cout << "a - b = " << diff.hryvnias() << " грн " << diff.kopecks() << " коп\n";
    std::cout << "a * 3 = " << mul1.hryvnias() << " грн " << mul1.kopecks() << " коп\n";
    std::cout << "3 * a = " << mul2.hryvnias() << " грн " << mul2.kopecks() << " коп\n";
    std::cout << "-a = " << neg.hryvnias() << " грн " << neg.kopecks() << " коп\n";

    printSeparator("ЛР5: Крок 3. Порівняння Money та впорядкування Book");
    Money m10(10, 50), m20(20, 0), m30(10, 50);
    std::cout << "m10 == m30: " << (m10 == m30 ? "true" : "false") << "\n";
    std::cout << "m10 != m20: " << (m10 != m20 ? "true" : "false") << "\n";
    std::cout << "m10 < m20:  " << (m10 < m20 ? "true" : "false") << "\n";

    std::vector<Book> books;
    books.emplace_back("1984", "George Orwell", "9780451524935", 1949, 3);
    books.emplace_back("The Hobbit", "J.R.R. Tolkien", "9780547928227", 1937, 2);
    books.emplace_back("Clean Code", "Robert C. Martin", "9780132350884", 2008, 1);
    books.emplace_back("Animal Farm", "George Orwell", "9780451526342", 1945, 2);
    books.emplace_back("Nineteen Eighty-Four", "George Orwell", "9780451524935", 1949, 1);
    std::sort(books.begin(), books.end());
    std::set<Book> bookSet(books.begin(), books.end());
    std::cout << "Розмір вектору: " << books.size() << ", множини: " << bookSet.size() << "\n";

    printSeparator("ЛР5: Крок 4–6. Потоки та збереження Library");
    Library libOriginal;
    libOriginal.addItem(std::make_unique<Book>("INV-B1", "1984", "George Orwell", "9780451524935", 1949, 3));
    libOriginal.addItem(std::make_unique<Book>("INV-B2", "The Hobbit", "J.R.R. Tolkien", "9780547928227", 1937, 2));
    libOriginal.addItem(std::make_unique<Book>("INV-B3", "Clean Code", "Robert C. Martin", "9780132350884", 2008, 1));
    {
        std::ofstream outFile("catalog.txt");
        if (!outFile) return 1;
        libOriginal.save(outFile);
    }
    Library libRestored;
    {
        std::ifstream inFile("catalog.txt");
        if (!inFile) return 1;
        libRestored.load(inFile);
    }
    std::cout << "Відновлено елементів: " << libRestored.size() << '\n';

    // ────────────────────────────────────────────────────────────
    // ЛР7: Кроки 2–5
    // ────────────────────────────────────────────────────────────
    printSeparator("ЛР7: Кроки 2–3. Динамічне зв'язування — printItem");
    Book kobzar{"INV-B2", "Кобзар", "Тарас Шевченко", "", 1840, 2};
    Periodical scienceWorld{"INV-P2", "Світ науки", 2026, 7, "щомісячно"};
    Newspaper times{"INV-N2", "The Times", 2024, "2024-05-15", 32};

    printItem(kobzar);
    printItem(scienceWorld);
    printItem(times);

    printSeparator("ЛР7: Кроки 4–5. Поліморфна колекція та операції");
    Library polyCatalog;
    polyCatalog.addItem(std::make_unique<Book>("INV-1", "Clean Code", "Robert C. Martin", "9780132350884", 2008, 2));
    polyCatalog.addItem(std::make_unique<Periodical>("INV-2", "National Geographic", 2024, 5, "щомісячно"));
    polyCatalog.addItem(std::make_unique<Newspaper>("INV-3", "The Times", 2024, "2024-05-15", 32));
    polyCatalog.printCatalog();

    std::cout << "Сума денних штрафів: " << polyCatalog.totalDailyFine() << " грн\n";
    if (const LibraryItem* longest = polyCatalog.findLongestLoanItem()) {
        std::cout << "Найдовша видача (" << longest->loanDays() << " дн.): "
                  << longest->describe() << '\n';
    }

    auto longLoanItems = polyCatalog.filterDescriptions([](const LibraryItem& item) {
        return item.loanDays() >= 20;
    });
    std::cout << "Елементи з терміном >= 20 днів: " << longLoanItems.size() << '\n';

    // ────────────────────────────────────────────────────────────
    // ЛР7: Крок 8. Наповнення в циклі та очищення clear() під ASan
    // ────────────────────────────────────────────────────────────
    printSeparator("ЛР7: Крок 8. Цикл наповнення та clear()");

    Library cycleCatalog;
    for (int i = 1; i <= 5; ++i) {
        auto bItem = std::make_unique<Book>(
            "INV-CYC-" + std::to_string(i),
            "Book #" + std::to_string(i),
            "Author " + std::to_string(i),
            "",
            2000 + i,
            i);
        bItem->addTag("batch");
        cycleCatalog.addItem(std::move(bItem));
    }
    std::cout << "Розмір після циклу: " << cycleCatalog.size() << '\n';
    cycleCatalog.clear();
    std::cout << "Розмір після clear(): " << cycleCatalog.size() << '\n';

    // ────────────────────────────────────────────────────────────
    // ЛР8: Крок 1. Шаблонні алгоритми findFirstIf та countIf
    // ────────────────────────────────────────────────────────────
    printSeparator("ЛР8: Крок 1. Шаблонні алгоритми (Algorithms.h)");

    if (const Book* found = findFirstIf(catalog, [](const Book& bk) {
            return bk.isOlderThan(1950);
        })) {
        std::cout << "Перша книга до 1950 року: " << found->getTitle()
                  << " (" << found->getYear() << ")\n";
    }

    std::size_t availableCount = countIf(catalog, [](const Book& bk) {
        return bk.isAvailable();
    });
    std::cout << "Кількість доступних найменувань у каталозі: " << availableCount << '\n';

    // ────────────────────────────────────────────────────────────
    // ЛР8: Крок 2. Каркас шаблону Catalog<T>
    // ────────────────────────────────────────────────────────────
    printSeparator("ЛР8: Крок 2. Шаблонний контейнер Catalog<T>");

    Catalog<int> intCatalog;
    intCatalog.add(10);
    intCatalog.add(20);

    Catalog<std::string> strCatalog;
    strCatalog.add("Алгоритми");
    strCatalog.add("Структури даних");

    Catalog<Book> bookCatalog;
    bookCatalog.add(Book("INV-C1", "1984", "George Orwell", "9780451524935", 1949, 3));
    bookCatalog.add(Book("INV-C2", "The Hobbit", "J.R.R. Tolkien", "9780547928227", 1937, 2));

    std::cout << "intCatalog.size()  = " << intCatalog.size() << '\n';
    std::cout << "strCatalog.size()  = " << strCatalog.size() << '\n';
    std::cout << "bookCatalog.size() = " << bookCatalog.size() << '\n';

    Catalog<int> emptyCatalog;
    try {
        (void)emptyCatalog.at(5);
    } catch (const std::out_of_range& ex) {
        std::cout << "Очікуваний виняток на порожньому каталозі: " << ex.what() << '\n';
    }

    // ────────────────────────────────────────────────────────────
    // ЛР8: Крок 3. Власне сховище, Rule of Five та зростання місткості
    // ────────────────────────────────────────────────────────────
    printSeparator("ЛР8: Крок 3. Місткість та Rule of Five у Catalog<T>");

    Catalog<Book> capCatalog;
    std::cout << "Послідовність місткостей (9 елементів): ";
    for (int i = 1; i <= 9; ++i) {
        Book item("INV-CAP-" + std::to_string(i),
                  "Title " + std::to_string(i),
                  "Author " + std::to_string(i),
                  "",
                  2000 + i,
                  1);
        item.addTag("tag-" + std::to_string(i));
        capCatalog.add(std::move(item));
        std::cout << capCatalog.capacity() << (i < 9 ? ' ' : '\n');
    }

    Catalog<Book> copiedCatalog = capCatalog;
    Catalog<Book> assignedCatalog;
    assignedCatalog = copiedCatalog;
    Catalog<Book> movedCatalog = std::move(assignedCatalog);
    std::cout << "copiedCatalog.size() = " << copiedCatalog.size()
              << ", movedCatalog.size() = " << movedCatalog.size() << '\n';

    // ────────────────────────────────────────────────────────────
    // ЛР8: Крок 4. Ітератори, range-based for та стандартні алгоритми
    // ────────────────────────────────────────────────────────────
    printSeparator("ЛР8: Крок 4. Ітератори та std::sort у Catalog<T>");

    Catalog<int> c;
    for (int v : {5, 1, 4}) {
        c.add(v);
    }

    std::sort(c.begin(), c.end());
    std::cout << "Відсортований Catalog<int>: ";
    for (const auto& v : c) {
        std::cout << v << ' ';
    }
    std::cout << '\n';

    std::size_t stdCountEven = std::count_if(c.begin(), c.end(), [](int x) {
        return x % 2 == 0;
    });
    std::cout << "Парних елементів (std::count_if): " << stdCountEven << '\n';

    // ────────────────────────────────────────────────────────────
    // ЛР8: Крок 5–6. П'ять шаблонних функцій (Catalog<int> та Catalog<Book>)
    // ────────────────────────────────────────────────────────────
    printSeparator("ЛР8: Крок 5–6. Алгоритми над Catalog<int> і Catalog<Book>");

    Catalog<int> nums;
    for (int v : {3, 7, 10, 15}) {
        nums.add(v);
    }

    Catalog<Book> shelf;
    shelf.add(Book("INV-S1", "1984", "George Orwell", "9780451524935", 1949, 3));
    shelf.add(Book("INV-S2", "The Hobbit", "J.R.R. Tolkien", "9780547928227", 1937, 2));
    shelf.add(Book("INV-S3", "Clean Code", "Robert C. Martin", "9780132350884", 2008, 4));

    // 1. printAll (числа — через кому в один рядок; об'єкти — по одному на рядок)
    std::cout << "printAll(Catalog<int>): ";
    printAll(nums);
    std::cout << "printAll(Catalog<Book>):\n";
    printAll(shelf);

    // 2. findIf
    if (const int* firstEven = findIf(nums, [](int x) { return x % 2 == 0; })) {
        std::cout << "findIf(nums, парне): " << *firstEven << '\n';
    }
    if (const Book* modernBook = findIf(shelf, [](const Book& bk) { return bk.getYear() > 2000; })) {
        std::cout << "findIf(shelf, >2000): " << modernBook->getTitle() << '\n';
    }

    // 3. countIf
    std::cout << "countIf(nums, >5): "
              << countIf(nums, [](int x) { return x > 5; }) << '\n';
    std::cout << "countIf(shelf, до 1950): "
              << countIf(shelf, [](const Book& bk) { return bk.isOlderThan(1950); }) << '\n';

    // 4. transformTo
    Catalog<int> doubled = transformTo(nums, [](int x) { return x * 2; });
    std::cout << "transformTo(nums, x*2): ";
    printAll(doubled);

    Catalog<std::string> titles = transformTo(shelf, [](const Book& bk) {
        return bk.getTitle();
    });
    std::cout << "transformTo(shelf, назва):\n";
    printAll(titles);

    // 5. reduce
    int totalSum = reduce(nums, 0, [](int acc, int x) { return acc + x; });
    std::cout << "reduce(nums, сума): " << totalSum << '\n';

    int totalCopies = reduce(shelf, 0, [](int acc, const Book& bk) {
        return acc + bk.getTotalCopies();
    });
    std::cout << "reduce(shelf, усього примірників): " << totalCopies << '\n';

    // ────────────────────────────────────────────────────────────
    // ЛР8: Крок 7. Повна спеціалізація printAll<Catalog<bool>>
    // ────────────────────────────────────────────────────────────
    printSeparator("ЛР8: Крок 7. Повна спеціалізація для Catalog<bool>");

    Catalog<bool> availability = transformTo(shelf, [](const Book& bk) {
        return bk.isAvailable();
    });

    std::cout << "printAll(Catalog<int>) [загальний шаблон]:   ";
    printAll(nums);

    std::cout << "printAll(Catalog<bool>) [спеціалізація]:     ";
    printAll(availability);

    printSeparator("ДЕМОНСТРАЦІЯ ЗАВЕРШЕНА");
    return 0;
}