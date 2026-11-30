#pragma once

#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "LibraryItem.h"
#include "Money.h"

class Library {
public:
    Library() = default;

    void addItem(std::unique_ptr<LibraryItem> item) {
        items_.push_back(std::move(item));
    }

    void clear() { items_.clear(); }

    std::size_t size() const { return items_.size(); }
    LibraryItem&       at(std::size_t i)       { return *items_.at(i); }
    const LibraryItem& at(std::size_t i) const { return *items_.at(i); }

    const std::vector<std::unique_ptr<LibraryItem>>& items() const { return items_; }

    void printCatalog(std::ostream& os = std::cout) const;

    // ── Поліморфні операції над усією колекцією (ЛР7, Крок 5) ──
    Money totalDailyFine() const;
    const LibraryItem* findLongestLoanItem() const;
    std::vector<std::string> filterDescriptions(
        const std::function<bool(const LibraryItem&)>& pred) const;

    void save(std::ostream& os) const;
    void load(std::istream& is);

private:
    std::vector<std::unique_ptr<LibraryItem>> items_;
};