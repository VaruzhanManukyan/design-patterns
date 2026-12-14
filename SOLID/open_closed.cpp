#include <iostream>
#include <cstdint>

class DiscountPolicy {
public:
    virtual ~DiscountPolicy() = default;

    [[nodiscard]]
    virtual std::int32_t discount(std::int32_t subtotal) const = 0;
};

class NoDiscount : public DiscountPolicy {
public:
    [[nodiscard]]
    std::int32_t discount(std::int32_t) const override {
        return 0;
    }
};

class LoyaltyDiscount final : public DiscountPolicy {
    [[nodiscard]]
    std::int32_t discount(std::int32_t subtotal) const override {
        return subtotal / 10;
    }
};

class FixedDiscount final : public DiscountPolicy {
private:
    std::int32_t amount_;
public:
    explicit FixedDiscount(std::int32_t amount) : amount_(amount) {}

    [[nodiscard]]
    std::int32_t discount(std::int32_t subtotal) const override {
        return subtotal < amount_ ? subtotal : amount_;
    }
};

class Checkout {
public:
    [[nodiscard]]
    std::int32_t final_price(std::int32_t subtotal, const DiscountPolicy& policy) const {
        return subtotal - policy.discount(subtotal);
    }
};


int main() {
    Checkout checkout;
    NoDiscount none;
    LoyaltyDiscount loyalty;
    FixedDiscount seasonal(1500);

    std::cout << "No discount: " << checkout.final_price(10000, none) << '\n';
    std::cout << "Loyalty: " << checkout.final_price(10000, loyalty) << '\n';
    std::cout << "Seasonal: " << checkout.final_price(10000, seasonal) << '\n';
}