#pragma once

#include <string>
#include <iostream>
#include <memory>
#include "LibraryItem.h"

class Periodical final : public LibraryItem {
public:
    Periodical(std::string inventoryId,
               std::string title,
               int year,
               int issueNumber,
               std::string frequency);
    ~Periodical() override = default;

    std::string describe() const override;
    int loanDays() const override;
    Money dailyFine() const override;
    std::unique_ptr<LibraryItem> clone() const override;

    int getIssueNumber() const { return issueNumber_; }
    const std::string& getFrequency() const { return frequency_; }

    bool isMonthly() const { return frequency_ == "щомісячно"; }

private:
    int issueNumber_ = 0;
    std::string frequency_;
};

std::ostream& operator<<(std::ostream& os, const Periodical& p);
std::istream& operator>>(std::istream& is, Periodical& p);