#include "library.h"
#include "book.h"
#include "Periodical.h"
#include "Newspaper.h"
#include <iomanip>

void Library::printCatalog(std::ostream& os) const {
    for (const auto& item : items_) {
        os << "  " << item->describe()
           << " | термін: " << item->loanDays() << " дн.\n";
    }
}

Money Library::totalDailyFine() const {
    Money sum(0, 0);
    for (const auto& item : items_) {
        sum += item->dailyFine();   // динамічний виклик
    }
    return sum;
}

const LibraryItem* Library::findLongestLoanItem() const {
    if (items_.empty()) {
        return nullptr;
    }
    const LibraryItem* best = items_[0].get();
    for (std::size_t i = 1; i < items_.size(); ++i) {
        if (items_[i]->loanDays() > best->loanDays()) {
            best = items_[i].get();
        }
    }
    return best;
}

std::vector<std::string> Library::filterDescriptions(
    const std::function<bool(const LibraryItem&)>& pred) const
{
    std::vector<std::string> result;
    for (const auto& item : items_) {
        if (pred(*item)) {
            result.push_back(item->describe());
        }
    }
    return result;
}

void Library::save(std::ostream& os) const {
    for (const auto& p : items_) {
        if (auto* b = dynamic_cast<Book*>(p.get())) {
            os << "BOOK " << *b << '\n';
        } else if (auto* m = dynamic_cast<Periodical*>(p.get())) {
            os << "PERIODICAL " << *m << '\n';
        } else if (auto* n = dynamic_cast<Newspaper*>(p.get())) {
            os << "NEWSPAPER " << *n << '\n';
        }
    }
}

void Library::load(std::istream& is) {
    items_.clear();
    std::string kind;
    while (is >> kind) {
        if (kind == "BOOK") {
            Book b;
            if (is >> b) items_.push_back(std::make_unique<Book>(std::move(b)));
        } else if (kind == "PERIODICAL") {
            std::string id, title, freq;
            int year = 0, issue = 0;
            if (!(is >> id)) break;
            if (!(is >> std::quoted(title))) break;
            if (!(is >> year)) break;
            if (!(is >> issue)) break;
            if (!(is >> std::quoted(freq))) break;
            try {
                items_.push_back(std::make_unique<Periodical>(id, title, year, issue, freq));
            } catch (...) {
                is.setstate(std::ios::failbit);
                break;
            }
        } else if (kind == "NEWSPAPER") {
            std::string id, title, date;
            int year = 0, pages = 0;
            if (!(is >> id)) break;
            if (!(is >> std::quoted(title))) break;
            if (!(is >> year)) break;
            if (!(is >> std::quoted(date))) break;
            if (!(is >> pages)) break;
            try {
                items_.push_back(std::make_unique<Newspaper>(id, title, year, date, pages));
            } catch (...) {
                is.setstate(std::ios::failbit);
                break;
            }
        } else {
            is.setstate(std::ios::failbit);
            break;
        }
    }
}