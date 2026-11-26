#include "electronics.h"

#include <cmath>
#include <iostream>
#include <numbers>
#include <stdexcept>

namespace {

bool expect(std::istream& in, const char* text) {
    in >> std::ws;
    for (; *text != '\0'; ++text) {
        char actual;
        if (!in.get(actual) || actual != *text) {
            in.setstate(std::ios::failbit);
            return false;
        }
    }
    return true;
}

template<typename Second>
bool readFields(std::istream& in, const char* name, const char* first_label, double& first, const char* second_label, Second& second) {
    in >> std::ws;
    if (in.peek() != name[0]) {
        return static_cast<bool>(in >> first >> second);
    }

    double printed_metric;
    return expect(in, name) && expect(in, first_label) && (in >> first)
        && expect(in, second_label) && (in >> second)
        && expect(in, "metric=") && (in >> printed_metric);
}

template<typename Second>
void printFields(std::ostream& out, const char* name, const char* first_label, double first, const char* second_label, Second second, double metric) {
    out << name << ' ' << first_label << first << ' '  << second_label << second << " metric=" << metric;
}

}

Resistor::Resistor(double resistance, double tolerance): resistance_(resistance), tolerance_(tolerance) {
    if (!std::isfinite(resistance) || resistance < 0.0 || !std::isfinite(tolerance) || tolerance < 0.0 || tolerance > 100.0) {
        throw std::invalid_argument("Resistance must be nonnegative; tolerance must be in [0, 100]");
    }
}

double Resistor::resistance() const noexcept {
    return resistance_;
}

double Resistor::tolerance() const noexcept {
    return tolerance_;
}

double Resistor::metric() const {
    return resistance_;
}

void Resistor::print(std::ostream& out) const {
    printFields(out, "Resistor:", "R=", resistance_, "tol=", tolerance_, metric());
}

void Resistor::read(std::istream& in) {
    double resistance, tolerance;
    if (readFields(in, "Resistor:", "R=", resistance, "tol=", tolerance)) {
        try {
            *this = Resistor(resistance, tolerance);
        } catch (const std::invalid_argument&) {
            in.setstate(std::ios::failbit);
        }
    }
}

std::unique_ptr<Component> Resistor::clone() const {
    return std::make_unique<Resistor>(*this);
}

Capacitor::Capacitor(double capacitance, bool polar) : capacitance_(capacitance), polar_(polar) {
    if (!std::isfinite(capacitance) || capacitance <= 0.0) {
        throw std::invalid_argument("Capacitance must be finite and positive");
    }
}

double Capacitor::capacitance() const noexcept {
    return capacitance_;
}

bool Capacitor::isElectrolytic() const noexcept {
    return polar_;
}

double Capacitor::metric() const {
    return 1.0 / (2.0 * std::numbers::pi * frequency() * capacitance_);
}

void Capacitor::print(std::ostream& out) const {
    printFields(out, "Capacitor:", "C=", capacitance_, "polar=", static_cast<int>(polar_), metric());
}

void Capacitor::read(std::istream& in) {
    double capacitance;
    int polar;
    if (readFields(in, "Capacitor:", "C=", capacitance, "polar=", polar)) {
        try {
            *this = Capacitor(capacitance, polar != 0);
        } catch (const std::invalid_argument&) {
            in.setstate(std::ios::failbit);
        }
    }
}

std::unique_ptr<Component> Capacitor::clone() const {
    return std::make_unique<Capacitor>(*this);
}

Inductor::Inductor(double inductance, bool air_core): inductance_(inductance), air_core_(air_core) {
    if (!std::isfinite(inductance) || inductance < 0.0) {
        throw std::invalid_argument("Inductance must be finite and nonnegative");
    }
}

double Inductor::inductance() const noexcept {
    return inductance_;
}

bool Inductor::isAirCore() const noexcept {
    return air_core_;
}

double Inductor::metric() const {
    return 2.0 * std::numbers::pi * frequency() * inductance_;
}

void Inductor::print(std::ostream& out) const {
    printFields(out, "Inductor:", "L=", inductance_, "air_core=", static_cast<int>(air_core_), metric());
}

void Inductor::read(std::istream& in) {
    double inductance;
    int air_core;
    if (readFields(in, "Inductor:", "L=", inductance, "air_core=", air_core)) {
        try {
            *this = Inductor(inductance, air_core != 0);
        } catch (const std::invalid_argument&) {
            in.setstate(std::ios::failbit);
        }
    }
}

std::unique_ptr<Component> Inductor::clone() const {
    return std::make_unique<Inductor>(*this);
}
