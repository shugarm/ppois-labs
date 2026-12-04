#include "audio/subscription.hpp"

#include <utility>

#include "audio/exceptions.hpp"
#include "audio/validation.hpp"

namespace audio {

Subscription::Subscription(std::shared_ptr<Listener> listener, std::string plan, double monthlyPrice, int expiryYear)
    : listener_(std::move(listener)), plan_(std::move(plan)), monthlyPrice_(monthlyPrice), expiryYear_(expiryYear) {
    if (!listener_) {
        throw InvalidValueException("listener must not be null");
    }
    requireNonEmpty(plan_, "plan");
    requireNonNegative(monthlyPrice_, "price");
}

double Subscription::costFor(int months) const {
    requirePositive(months, "months");
    return monthlyPrice_ * months;
}

bool Subscription::isActiveIn(int year) const { return !cancelled_ && year <= expiryYear_; }

void Subscription::upgrade(const std::string& newPlan, double newPrice) {
    requireNonEmpty(newPlan, "plan");
    requireNonNegative(newPrice, "price");
    plan_ = newPlan;
    monthlyPrice_ = newPrice;
}

void Subscription::cancel() { cancelled_ = true; }

void Subscription::enableAutoRenew() { autoRenew_ = true; }

void Subscription::disableAutoRenew() { autoRenew_ = false; }

void Subscription::startTrial(int days) {
    requirePositive(days, "trial days");
    trialDays_ = days;
}

}  // namespace audio
