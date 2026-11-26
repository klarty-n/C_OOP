#pragma once

#include "component.h"

class Resistor final : public Component {
public:
    Resistor(double resistance = 0.0, double tolerance = 0.0);

    double resistance() const noexcept;
    double tolerance() const noexcept;
    double metric() const override;
    void print(std::ostream& out) const override;
    void read(std::istream& in) override;
    std::unique_ptr<Component> clone() const override;

private:
    double resistance_;
    double tolerance_;
};

class Capacitor final : public Component {
public:
    Capacitor(double capacitance = 1e-6, bool polar = false);

    double capacitance() const noexcept;
    bool isElectrolytic() const noexcept;
    double metric() const override;
    void print(std::ostream& out) const override;
    void read(std::istream& in) override;
    std::unique_ptr<Component> clone() const override;

private:
    double capacitance_;
    bool polar_;
};

class Inductor final : public Component {
public:
    Inductor(double inductance = 0.0, bool air_core = true);

    double inductance() const noexcept;
    bool isAirCore() const noexcept;
    double metric() const override;
    void print(std::ostream& out) const override;
    void read(std::istream& in) override;
    std::unique_ptr<Component> clone() const override;

private:
    double inductance_;
    bool air_core_;
};
