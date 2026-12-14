#include <iostream>

class IPrinter {
public:
    virtual ~IPrinter() = default;
    virtual void print(const std::string& text) const = 0;
};

class IScanner {
public:
    virtual ~IScanner() = default;
    [[nodiscard]]
    virtual std::string scan() const = 0;
};

class BasicPrinter final : public IPrinter {
public:
    void print(const std::string& text) const override {
        std::cout << "Basic printer: " << text << '\n';
    }
};

class MultifunctionDevice final : public IPrinter, public IScanner {
public:
    void print(const std::string& text) const override {
        std::cout << "Multifunction printer: " << text << '\n';
    }

    [[nodiscard]]
    std::string scan() const override {
        return "Scanned document";
    }
};

void print_receipt(const IPrinter& printer) {
    printer.print("Order completed");
}

int main() {
    BasicPrinter basic;
    MultifunctionDevice multifunction;

    print_receipt(basic);
    print_receipt(multifunction);

    std::cout << multifunction.scan() << '\n';
}