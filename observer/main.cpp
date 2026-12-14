#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

class WeatherObserver {
public:
    virtual ~WeatherObserver() = default;

    virtual void update(double temperature) = 0;
};

class WeatherStation final {
private:
    std::vector<WeatherObserver*> observers_;
    double temperature_ = 0.0;

    void notify() const {
        for (WeatherObserver* observer : observers_) {
            observer->update(temperature_);
        }
    }
public:
    void subscribe(WeatherObserver& observer) {
        if (std::find(observers_.begin(), observers_.end(), &observer) == observers_.end()) {
            observers_.push_back(&observer);
        }
    }

    void unsubscribe(WeatherObserver& observer) {
        std::erase(observers_, &observer);
    }

    void set_temperature(double temperature) {
        temperature_ = temperature;
        notify();
    }

    [[nodiscard]]
    std::size_t observer_count() const noexcept {
        return observers_.size();
    }
};

class PhoneDisplay final : public WeatherObserver {
private:
    double last_ = 0.0;
public:
    void update(double temperature) override {
        last_ = temperature;
        std::cout << "Phone: " << temperature << " C\n";
    }

    [[nodiscard]]
    double get_last() const noexcept {
        return last_;
    }
};

class StatisticsDisplay final : public WeatherObserver {
private:
    double sum_ = 0.0;
    std::size_t count_ = 0;
public:
    void update(double temperature) override {
        sum_ += temperature;
        ++count_;
        std::cout << "Statistics: average=" << average() << " C\n";
    }

    [[nodiscard]]
    double average() const noexcept {
        return count_ == 0 ? 0.0 : sum_ / static_cast<double>(count_);
    }

    [[nodiscard]]
    std::size_t get_count() const noexcept {
        return count_;
    }
};

static_assert(std::is_abstract_v<WeatherObserver>);

int main() {
    WeatherStation station;
    PhoneDisplay phone;
    StatisticsDisplay statistics;

    station.subscribe(phone);
    station.subscribe(statistics);
    station.subscribe(phone);

    assert(station.observer_count() == 2);

    station.set_temperature(20.0);
    station.set_temperature(24.0);

    assert(phone.get_last() == 24.0);
    assert(statistics.average() == 22.0);

    station.unsubscribe(phone);
    station.set_temperature(30.0);

    assert(phone.get_last() == 24.0);
    assert(statistics.get_count() == 3);

    std::cout << "Observer test passed!\n";
}
