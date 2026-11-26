#include "component_collection.h"
#include "electronics.h"
#include <iostream>

int main() {
    Component::setFrequency(1000.0);

    ComponentCollection components;
    components.add(std::make_unique<Resistor>(100.0, 5.0));
    components.add(std::make_unique<Capacitor>(1e-6, true));
    components.add(std::make_unique<Inductor>(0.01, true));

    std::cout << "Frequency: " << Component::frequency() << " Hz\n";
    for (std::size_t i = 0; i < components.size(); ++i) {
        
        const Component& component = components[i];
        std::cout << component << '\n';

        if (const auto* resistor = dynamic_cast<const Resistor*>(&component)) {
            std::cout << "Tolerance: " << resistor->tolerance() << "%\n";
        }
        if (const auto* capacitor = dynamic_cast<const Capacitor*>(&component)) {
            std::cout << "Electrolytic: " << capacitor->isElectrolytic() << '\n';
        }
        if (const auto* inductor = dynamic_cast<const Inductor*>(&component)) {
            std::cout << "Air core: " << inductor->isAirCore() << '\n';
        }
    }
    std::cout << "Total metric: " << components.totalMetric() << " Ohm\n";

    auto clone = components[0].clone();
    std::cout << "Enter resistance and tolerance for the clone (R >= 0, 0 <= tol <= 100): ";
    if (!(std::cin >> *clone)) {
        std::cerr << "Invalid resistor parameters\n";
        return 1;
    }
    std::cout << "Original: " << components[0] << '\n';
    std::cout << "Changed clone: " << *clone << '\n';
    std::cout << "Clone as double: " << static_cast<double>(*clone) << '\n';
    std::cout << "Equal by metric: " << (components[0] == *clone) << '\n';

    ComponentCollection copy(components);
    copy.remove(0);
    std::cout << "Original size: " << components.size()<< ", copy size after removal: " << copy.size() << '\n';
}
