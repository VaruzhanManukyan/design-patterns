#include <iostream>
#include <string>
#include <cstdint>
#include <vector>

struct LineItem {
    std::string name;
    std::int32_t unit_price;
    std::int32_t quantity;
};

class Invoice {
private:
    std::vector<LineItem> items_;
public:
    template <typename T>
    void add(T&& item) {
        items_.push_back(std::forward<T>(item));
    }

    std::int32_t total() const {
        std::int32_t total = 0;
        for (const LineItem& item : items_) {
            total += item.unit_price * item.quantity;
        }
        return total;
    }

    const std::vector<LineItem>& items() const {
        return items_;
    }
};

class InvoicePrinter {
public:
    void print(const Invoice& invoice) const {
        for (const LineItem& item : invoice.items()) {
            std::cout << item.name
                      << " x" << item.quantity
                      << " = " << item.unit_price * item.quantity
                      << '\n';
        }

        std::cout << "Total: " << invoice.total() << '\n';
    }
};

int main() {
    Invoice invoice;

    invoice.add(LineItem{"Oil change", 12000, 1});
    invoice.add(LineItem{"Air filter", 5000, 2});

    InvoicePrinter printer;
    printer.print(invoice);
}