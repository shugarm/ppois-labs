#pragma once

#include <memory>
#include <string>

#include "audio/listener.hpp"

namespace audio {

class Subscription {
public:
    Subscription(std::shared_ptr<Listener> listener, std::string plan, double monthlyPrice, int expiryYear);

    const std::shared_ptr<Listener>& listener() const { return listener_; }
    const std::string& plan() const { return plan_; }
    double monthlyPrice() const { return monthlyPrice_; }
    int expiryYear() const { return expiryYear_; }
    bool isCancelled() const { return cancelled_; }

    double costFor(int months) const;
    bool isActiveIn(int year) const;
    void upgrade(const std::string& newPlan, double newPrice);
    void cancel();

    bool isAutoRenew() const { return autoRenew_; }
    int trialDays() const { return trialDays_; }
    void enableAutoRenew();
    void disableAutoRenew();
    void startTrial(int days);

private:
    bool autoRenew_ = false;
    int trialDays_ = 0;
    std::shared_ptr<Listener> listener_;
    std::string plan_;
    double monthlyPrice_;
    int expiryYear_;
    bool cancelled_ = false;
};

}  // namespace audio
