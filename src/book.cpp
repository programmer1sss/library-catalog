#include "book.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <string>
#include <utility>

Book::Book()
    : LibraryItem("(no-id)", "(untitled)", 1450),
      author_(""),
      isbn_(""),
      totalCopies_(0),
      available_(0)
{
}

Book::Book(std::string inventoryId,
           std::string title,
           std::string author,
           std::string isbn,
           int year,
           int totalCopies)
    : LibraryItem(std::move(inventoryId), std::move(title), year),
      author_(std::move(author)),
      isbn_(std::move(isbn)),
      totalCopies_(totalCopies),
      available_(totalCopies)
{
    if (!isbn_.empty() && !isValidIsbn(isbn_)) {
        throw std::invalid_argument("Book: invalid ISBN (expected 13 digits)");
    }
    if (totalCopies_ < 0) {
        throw std::invalid_argument("Book: totalCopies must be >= 0");
    }
}

Book::Book(std::string inventoryId, std::string title, int year)
    : Book(std::move(inventoryId), std::move(title), std::string{}, std::string{}, year, 0)
{
}

std::string Book::describe() const {
    return "[Книга] ID: " + getInventoryId()
         + " | Назва: " + getTitle()
         + " | Автор: " + author_
         + " | ISBN: " + (isbn_.empty() ? "—" : isbn_)
         + " | Рік: " + std::to_string(getYear())
         + " | Доступно: " + std::to_string(available_) + "/" + std::to_string(totalCopies_);
}

int Book::loanDays() const {
    return 21;
}

Money Book::dailyFine() const {
    return Money(2, 50);
}

std::unique_ptr<LibraryItem> Book::clone() const {
    return std::make_unique<Book>(*this);
}

const std::string& Book::getAuthor() const { return author_; }
const std::string& Book::getIsbn() const { return isbn_; }
int Book::getTotalCopies() const { return totalCopies_; }
int Book::getAvailableCopies() const { return available_; }

int Book::lentOut() const { return totalCopies_ - available_; }
bool Book::isAvailable() const { return available_ > 0; }
bool Book::isOlderThan(int y) const { return getYear() < y; }

bool Book::lend() {
    if (available_ <= 0) return false;
    --available_;
    return true;
}

bool Book::returnCopy() {
    if (available_ >= totalCopies_) return false;
    ++available_;
    return true;
}

bool Book::addCopies(int n) {
    if (n <= 0) return false;
    totalCopies_ += n;
    available_ += n;
    return true;
}

bool Book::checkInvariant() const {
    return !getTitle().empty() &&
           getYear() >= 1450 && getYear() <= 2026 &&
           (isbn_.empty() || isValidIsbn(isbn_)) &&
           totalCopies_ >= 0 &&
           available_ >= 0 && available_ <= totalCopies_;
}

bool Book::isValidIsbn(const std::string& isbn) {
    if (isbn.size() != 13) return false;
    for (char c : isbn) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

std::ostream& operator<<(std::ostream& os, const Book& b) {
    const auto saved = os.flags();
    os << b.getAuthor() << ' '
       << std::quoted(b.getTitle()) << ' '
       << b.getYear() << ' '
       << b.getAvailableCopies() << '/' << b.getTotalCopies();
    os.flags(saved);
    return os;
}

std::istream& operator>>(std::istream& is, Book& b) {
    is >> std::ws;
    if (!is) return is;

    std::string author;
    char ch;
    while (is.get(ch)) {
        if (ch == '"') {
            is.unget();
            break;
        }
        author += ch;
    }
    while (!author.empty() && author.back() == ' ') author.pop_back();

    if (author.empty()) {
        is.setstate(std::ios::failbit);
        return is;
    }

    std::string title;
    if (!(is >> std::quoted(title))) return is;

    int year = 0;
    if (!(is >> year)) return is;

    int available = 0, total = 0;
    char slash = '\0';
    if (!(is >> available >> slash >> total)) return is;

    if (slash != '/') {
        is.setstate(std::ios::failbit);
        return is;
    }

    if (title.empty() || year < 1450 || year > 2026
        || total < 0 || available < 0 || available > total) {
        is.setstate(std::ios::failbit);
        return is;
    }

    b = Book("id-" + title, title, author, "", year, total);

    int toLend = total - available;
    for (int i = 0; i < toLend; ++i) b.lend();
    return is;
}