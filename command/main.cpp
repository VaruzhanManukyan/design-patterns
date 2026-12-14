#include <cassert>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class TextEditor final {
private:
    std::string text_;
public:
    void insert(std::size_t position, const std::string& value) {
        if (position > text_.size()) {
            throw std::out_of_range("Invalid position");
        }

        text_.insert(position, value);
    }

    std::string erase(std::size_t position, std::size_t length) {
        if (position > text_.size()) {
            throw std::out_of_range("Invalid position");
        }

        std::string removed = text_.substr(position, length);
        text_.erase(position, length);
        return removed;
    }

    [[nodiscard]]
    std::size_t size() const noexcept {
        return text_.size();
    }

    [[nodiscard]]
    const std::string& get_text() const noexcept {
        return text_;
    }
};

class Command {
public:
    virtual ~Command() = default;

    virtual void execute() = 0;
    virtual void undo() = 0;
};

class AppendCommand final : public Command {
private:
    TextEditor& editor_;
    std::string value_;
    std::size_t position_ = 0;
public:
    AppendCommand(TextEditor& editor, std::string value) : editor_(editor), value_(std::move(value)) {}

    void execute() override {
        position_ = editor_.size();
        editor_.insert(position_, value_);
    }

    void undo() override {
        editor_.erase(position_, value_.size());
    }
};

class EraseCommand final : public Command {
private:
    TextEditor& editor_;
    std::size_t position_;
    std::size_t length_;
    std::string removed_;
public:
    EraseCommand(TextEditor& editor, std::size_t position, std::size_t length) :
        editor_(editor),
        position_(position),
        length_(length) {}

    void execute() override {
        removed_ = editor_.erase(position_, length_);
    }

    void undo() override {
        editor_.insert(position_, removed_);
    }
};

class CommandHistory final {
private:
    std::vector<std::unique_ptr<Command>> history_;
public:
    void run(std::unique_ptr<Command> command) {
        if (!command) {
            throw std::invalid_argument("Null command");
        }

        command->execute();
        history_.push_back(std::move(command));
    }

    bool undo() {
        if (history_.empty()) {
            return false;
        }

        history_.back()->undo();
        history_.pop_back();
        return true;
    }

    [[nodiscard]]
    std::size_t size() const noexcept {
        return history_.size();
    }
};

static_assert(std::is_abstract_v<Command>);
static_assert(std::is_base_of_v<Command, AppendCommand>);
static_assert(std::is_base_of_v<Command, EraseCommand>);

int main() {
    TextEditor editor;
    CommandHistory history;

    history.run(std::make_unique<AppendCommand>(editor, "Hello"));
    history.run(std::make_unique<AppendCommand>(editor, ", World"));
    std::cout << editor.get_text() << '\n';

    assert(editor.get_text() == "Hello, World");

    history.run(std::make_unique<EraseCommand>(editor, 0, 7));
    std::cout << editor.get_text() << '\n';

    assert(editor.get_text() == "World");

    history.undo();
    std::cout << editor.get_text() << '\n';

    assert(editor.get_text() == "Hello, World");

    history.undo();
    history.undo();

    assert(editor.get_text().empty());
    assert(history.size() == 0);
    assert(!history.undo());

    std::cout << "Command test passed!\n";
}
