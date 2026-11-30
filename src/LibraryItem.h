#pragma once

#include <memory>
#include <string>
#include "Money.h"

class LibraryItem {
public:
    virtual ~LibraryItem() = default;

    const std::string& getInventoryId() const { return inventoryId_; }
    const std::string& getTitle() const       { return title_; }
    int getYear() const                       { return year_; }

    // ── Чисто віртуальний інтерфейс (ЛР7) ──
    virtual std::string describe() const = 0;
    virtual int loanDays() const = 0;
    virtual Money dailyFine() const = 0;
    virtual std::unique_ptr<LibraryItem> clone() const = 0;

protected:
    LibraryItem(std::string inventoryId, std::string title, int year);
    LibraryItem(const LibraryItem&) = default;
    LibraryItem& operator=(const LibraryItem&) = default;

private:
    std::string inventoryId_;
    std::string title_;
    int year_ = 0;
};