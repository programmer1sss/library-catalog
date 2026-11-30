#include "printCard.h"
#include <iostream>

void printCard(std::ostream& os, const LibraryItem& item) {
    os << "─── Картка фонду ───\n  "
       << item.describe()
       << "\n  Термін видачі: " << item.loanDays() << " дн."
       << " | Штраф/день: " << item.dailyFine() << " грн\n";
}

void printItem(const LibraryItem& item) {
    std::cout << item.describe()
              << " | днів: " << item.loanDays() << '\n';
}