#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Device {
public:
    virtual ~Device() = default;

    [[nodiscard]]
    virtual std::string name() const = 0;
    [[nodiscard]]
    virtual bool is_enabled() const noexcept = 0;
    virtual void enable() = 0;
    virtual void disable() = 0;
    [[nodiscard]]
    virtual std::int32_t get_volume() const noexcept = 0;
    virtual void set_volume(std::int32_t volume) = 0;
};

class Tv final : public Device {
private:
    bool enabled_ = false;
    std::int32_t volume_ = 30;
public:
    [[nodiscard]]
    std::string name() const override {
        return "TV";
    }

    [[nodiscard]]
    bool is_enabled() const noexcept override {
        return enabled_;
    }

    void enable() override {
        enabled_ = true;
    }

    void disable() override {
        enabled_ = false;
    }

    [[nodiscard]]
    std::int32_t get_volume() const noexcept override {
        return volume_;
    }

    void set_volume(std::int32_t volume) override {
        volume_ = std::clamp(volume, 0, 100);
    }
};

class Radio final : public Device {
private:
    bool enabled_ = false;
    std::int32_t volume_ = 10;
public:
    [[nodiscard]]
    std::string name() const override {
        return "Radio";
    }

    [[nodiscard]]
    bool is_enabled() const noexcept override {
        return enabled_;
    }

    void enable() override {
        enabled_ = true;
    }

    void disable() override {
        enabled_ = false;
    }

    [[nodiscard]]
    std::int32_t get_volume() const noexcept override {
        return volume_;
    }

    void set_volume(std::int32_t volume) override {
        volume_ = std::clamp(volume, 0, 50);
    }
};

class Remote {
protected:
    Device& device_;
public:
    explicit Remote(Device& device) : device_(device) {}
    virtual ~Remote() = default;

    void toggle_power() {
        if (device_.is_enabled()) {
            device_.disable();
        } else {
            device_.enable();
        }
    }

    void volume_up() {
        device_.set_volume(device_.get_volume() + 10);
    }

    void volume_down() {
        device_.set_volume(device_.get_volume() - 10);
    }

    void status() const {
        std::cout << device_.name() << ": "
                  << (device_.is_enabled() ? "on" : "off")
                  << ", volume=" << device_.get_volume() << '\n';
    }
};

class AdvancedRemote final : public Remote {
public:
    explicit AdvancedRemote(Device& device) : Remote(device) {}

    void mute() {
        device_.set_volume(0);
    }
};

static_assert(std::is_abstract_v<Device>);
static_assert(std::is_base_of_v<Remote, AdvancedRemote>);

int main() {
    Tv tv;
    Radio radio;

    Remote basic(tv);
    basic.toggle_power();
    basic.volume_up();
    basic.status();

    assert(tv.is_enabled());
    assert(tv.get_volume() == 40);

    AdvancedRemote advanced(radio);
    advanced.toggle_power();
    advanced.volume_up();
    advanced.volume_up();
    advanced.volume_up();
    advanced.volume_up();
    advanced.status();

    assert(radio.get_volume() == 50);

    advanced.mute();
    advanced.status();

    assert(radio.get_volume() == 0);

    std::vector<std::unique_ptr<Remote>> remotes;
    remotes.push_back(std::make_unique<Remote>(radio));
    remotes.push_back(std::make_unique<AdvancedRemote>(tv));

    for (const std::unique_ptr<Remote>& remote : remotes) {
        remote->toggle_power();
        remote->status();
    }

    assert(!tv.is_enabled());
    assert(!radio.is_enabled());

    std::cout << "Bridge test passed!\n";
}
