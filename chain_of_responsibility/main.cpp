#include <cassert>
#include <cstdint>
#include <iostream>
#include <memory>
#include <string>

struct Expense {
    std::string description;
    std::int32_t amount;
};

class Approver {
private:
    std::unique_ptr<Approver> next_;
protected:
    [[nodiscard]]
    virtual bool can_approve(const Expense& expense) const noexcept = 0;
    [[nodiscard]]
    virtual std::string title() const = 0;
public:
    virtual ~Approver() = default;

    Approver& set_next(std::unique_ptr<Approver> next) {
        next_ = std::move(next);
        return *next_;
    }

    [[nodiscard]]
    std::string handle(const Expense& expense) const {
        if (can_approve(expense)) {
            std::cout << title() << " approved " << expense.description
                      << " (" << expense.amount << ")\n";
            return title();
        }

        if (next_) {
            return next_->handle(expense);
        }

        std::cout << "Nobody can approve " << expense.description
                  << " (" << expense.amount << ")\n";
        return "Rejected";
    }
};

class TeamLead final : public Approver {
protected:
    [[nodiscard]]
    bool can_approve(const Expense& expense) const noexcept override {
        return expense.amount <= 1000;
    }

    [[nodiscard]]
    std::string title() const override {
        return "TeamLead";
    }
};

class Manager final : public Approver {
protected:
    [[nodiscard]]
    bool can_approve(const Expense& expense) const noexcept override {
        return expense.amount <= 10000;
    }

    [[nodiscard]]
    std::string title() const override {
        return "Manager";
    }
};

class Director final : public Approver {
protected:
    [[nodiscard]]
    bool can_approve(const Expense& expense) const noexcept override {
        return expense.amount <= 100000;
    }

    [[nodiscard]]
    std::string title() const override {
        return "Director";
    }
};

static_assert(std::is_abstract_v<Approver>);
static_assert(std::is_base_of_v<Approver, Director>);

int main() {
    std::unique_ptr<Approver> chain = std::make_unique<TeamLead>();
    chain->set_next(std::make_unique<Manager>())
         .set_next(std::make_unique<Director>());

    assert(chain->handle({"Keyboard", 150}) == "TeamLead");
    assert(chain->handle({"Laptop", 2500}) == "Manager");
    assert(chain->handle({"Server", 40000}) == "Director");
    assert(chain->handle({"Building", 5000000}) == "Rejected");

    std::cout << "Chain of Responsibility test passed!\n";
}
