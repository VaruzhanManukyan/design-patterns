#include <iostream>
#include <memory>

class IMessageSender {
public:
    virtual ~IMessageSender() = default;
    virtual void send(const std::string& message) const = 0;
};

class ConsoleMessageSender final : public IMessageSender {
public:
    void send(const std::string& message) const override {
        std::cout << "Console: " << message << '\n';
    }
};

class MockMessageSender final : public IMessageSender {
public:
    void send(const std::string& message) const override {
        std::cout << "Mock sender received: " << message << '\n';
    }
};

class NotificationService {
private:
    std::unique_ptr<IMessageSender> sender_;
public:
    explicit NotificationService(std::unique_ptr<IMessageSender> sender) : sender_(std::move(sender)) {}

    void orderCompleted(int orderId) const {
        sender_->send("Order #" + std::to_string(orderId)+ " is completed");
    }
};


int main() {
    std::unique_ptr<ConsoleMessageSender> console = std::make_unique<ConsoleMessageSender>();
    NotificationService actualNotifications(std::move(console));

    actualNotifications.orderCompleted(42);

    std::unique_ptr<MockMessageSender> mock = std::make_unique<MockMessageSender>();
    NotificationService testNotifications(std::move(mock));

    testNotifications.orderCompleted(43);
}