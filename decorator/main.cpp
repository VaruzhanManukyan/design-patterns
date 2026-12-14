#include <cassert>
#include <cstdint>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

class Beverage {
public:
    virtual ~Beverage() = default;

    [[nodiscard]]
    virtual std::string description() const = 0;
    [[nodiscard]]
    virtual std::int32_t cost() const noexcept = 0;
};

class Espresso final : public Beverage {
public:
    [[nodiscard]]
    std::string description() const override {
        return "Espresso";
    }

    [[nodiscard]]
    std::int32_t cost() const noexcept override {
        return 200;
    }
};

class Tea final : public Beverage {
public:
    [[nodiscard]]
    std::string description() const override {
        return "Tea";
    }

    [[nodiscard]]
    std::int32_t cost() const noexcept override {
        return 150;
    }
};

class BeverageDecorator : public Beverage {
protected:
    std::unique_ptr<Beverage> wrapped_;
public:
    explicit BeverageDecorator(std::unique_ptr<Beverage> wrapped) : wrapped_(std::move(wrapped)) {
        if (!wrapped_) {
            throw std::invalid_argument("Null beverage");
        }
    }
};

class Milk final : public BeverageDecorator {
public:
    explicit Milk(std::unique_ptr<Beverage> wrapped) : BeverageDecorator(std::move(wrapped)) {}

    [[nodiscard]]
    std::string description() const override {
        return wrapped_->description() + ", Milk";
    }

    [[nodiscard]]
    std::int32_t cost() const noexcept override {
        return wrapped_->cost() + 50;
    }
};

class Sugar final : public BeverageDecorator {
public:
    explicit Sugar(std::unique_ptr<Beverage> wrapped) : BeverageDecorator(std::move(wrapped)) {}

    [[nodiscard]]
    std::string description() const override {
        return wrapped_->description() + ", Sugar";
    }

    [[nodiscard]]
    std::int32_t cost() const noexcept override {
        return wrapped_->cost() + 20;
    }
};

class Caramel final : public BeverageDecorator {
public:
    explicit Caramel(std::unique_ptr<Beverage> wrapped) : BeverageDecorator(std::move(wrapped)) {}

    [[nodiscard]]
    std::string description() const override {
        return wrapped_->description() + ", Caramel";
    }

    [[nodiscard]]
    std::int32_t cost() const noexcept override {
        return wrapped_->cost() + 70;
    }
};

void printOrder(const Beverage& beverage) {
    std::cout << beverage.description() << " = " << beverage.cost() << '\n';
}

static_assert(std::is_abstract_v<Beverage>);
static_assert(std::is_abstract_v<BeverageDecorator>);
static_assert(std::is_base_of_v<Beverage, BeverageDecorator>);

int main() {
    std::unique_ptr<Beverage> plain = std::make_unique<Espresso>();
    printOrder(*plain);

    assert(plain->cost() == 200);

    std::unique_ptr<Beverage> latte = std::make_unique<Espresso>();
    latte = std::make_unique<Milk>(std::move(latte));
    latte = std::make_unique<Milk>(std::move(latte));
    latte = std::make_unique<Caramel>(std::move(latte));
    printOrder(*latte);

    assert(latte->cost() == 200 + 50 + 50 + 70);
    assert(latte->description() == "Espresso, Milk, Milk, Caramel");

    std::unique_ptr<Beverage> sweetTea = std::make_unique<Sugar>(std::make_unique<Tea>());
    printOrder(*sweetTea);

    assert(sweetTea->cost() == 170);

    std::cout << "Decorator test passed!\n";
}
