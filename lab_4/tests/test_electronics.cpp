#include "component_collection.h"
#include "electronics.h"

#include <gtest/gtest.h>

#include <limits>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <typeinfo>
#include <utility>

static_assert(std::is_abstract_v<Component>);
static_assert(std::has_virtual_destructor_v<Component>);

class ElectronicsTest : public testing::Test {
protected:
    void SetUp() override {
        Component::setFrequency(1000.0);
    }
};

TEST_F(ElectronicsTest, MetricsAtKnownFrequency) {
    const Resistor resistor(100, 5);
    const Capacitor capacitor(1e-6, true);
    const Inductor inductor(0.01, true);

    EXPECT_DOUBLE_EQ(resistor.metric(), 100.0);
    EXPECT_NEAR(capacitor.metric(), 159.154943091895, 1e-9);
    EXPECT_NEAR(inductor.metric(), 62.831853071796, 1e-9);

    Component::setFrequency(2000.0);
    EXPECT_DOUBLE_EQ(resistor.metric(), 100.0);
    EXPECT_NEAR(capacitor.metric(), 79.577471545948, 1e-9);
    EXPECT_NEAR(inductor.metric(), 125.663706143592, 1e-9);
}

TEST_F(ElectronicsTest, SpecificMethodsAndDynamicCasts) {
    const std::unique_ptr<Component> components[] = {
        std::make_unique<Resistor>(100, 5),
        std::make_unique<Capacitor>(1e-6, true),
        std::make_unique<Inductor>(0.01, false)
    };
    const auto* resistor = dynamic_cast<const Resistor*>(components[0].get());
    const auto* capacitor = dynamic_cast<const Capacitor*>(components[1].get());
    const auto* inductor = dynamic_cast<const Inductor*>(components[2].get());

    ASSERT_NE(resistor, nullptr);
    ASSERT_NE(capacitor, nullptr);
    ASSERT_NE(inductor, nullptr);
    EXPECT_DOUBLE_EQ(resistor->tolerance(), 5.0);
    EXPECT_TRUE(capacitor->isElectrolytic());
    EXPECT_FALSE(inductor->isAirCore());
    EXPECT_EQ(dynamic_cast<const Capacitor*>(components[0].get()), nullptr);
    EXPECT_EQ(dynamic_cast<const Inductor*>(components[1].get()), nullptr);
    EXPECT_EQ(dynamic_cast<const Resistor*>(components[2].get()), nullptr);
}

TEST_F(ElectronicsTest, EqualityAndConversionUseMetric) {
    const Resistor resistor(100, 5);
    EXPECT_EQ(resistor, Resistor(100, 10));
    EXPECT_EQ(resistor, Resistor(100 + Component::eps / 2, 0));
    EXPECT_NE(resistor, Resistor(100 + 2 * Component::eps, 5));
    const Inductor inductor(0.01, true);
    const Resistor same_metric(inductor.metric(), 0);
    EXPECT_EQ(same_metric, inductor);

    EXPECT_DOUBLE_EQ(static_cast<double>(resistor), resistor.metric());
    EXPECT_DOUBLE_EQ(static_cast<double>(inductor), inductor.metric());
    const Capacitor capacitor(1e-6, false);
    EXPECT_DOUBLE_EQ(static_cast<double>(capacitor), capacitor.metric());
}

TEST_F(ElectronicsTest, InputOutputAndRoundTripForEveryType) {
    std::unique_ptr<Component> components[] = {
        std::make_unique<Resistor>(),
        std::make_unique<Capacitor>(),
        std::make_unique<Inductor>()
    };
    std::unique_ptr<Component> restored[] = {
        std::make_unique<Resistor>(),
        std::make_unique<Capacitor>(),
        std::make_unique<Inductor>()
    };
    const char* input_values[] = {"220 10", "0.000002 -3", "0.02 0"};
    const char* expected_fields[] = {
        "Resistor: R=220 tol=10", "Capacitor: C=", "Inductor: L="
    };

    for (int i = 0; i < 3; ++i) {
        std::istringstream input(input_values[i]);
        EXPECT_EQ(&(input >> *components[i]), &input);
        ASSERT_FALSE(input.fail());

        std::ostringstream output;
        output << std::boolalpha;
        EXPECT_EQ(&(output << *components[i]), &output);
        EXPECT_NE(output.str().find(expected_fields[i]), std::string::npos);
        EXPECT_NE(output.str().find("metric="), std::string::npos);

        std::istringstream printed(output.str());
        printed >> *restored[i];
        ASSERT_FALSE(printed.fail());
        EXPECT_EQ(*restored[i], *components[i]);
        std::ostringstream repeated;
        repeated << *restored[i];
        EXPECT_EQ(repeated.str(), output.str());
    }
    const auto* capacitor = dynamic_cast<const Capacitor*>(components[1].get());
    const auto* inductor = dynamic_cast<const Inductor*>(components[2].get());
    ASSERT_NE(capacitor, nullptr);
    ASSERT_NE(inductor, nullptr);
    EXPECT_TRUE(capacitor->isElectrolytic());
    EXPECT_FALSE(inductor->isAirCore());
    EXPECT_NEAR(components[1]->metric(), 79.577471545948, 1e-9);
    EXPECT_NEAR(components[2]->metric(), 125.663706143592, 1e-9);
}

TEST_F(ElectronicsTest, InvalidValuesAndFailedInputKeepObjectUnchanged) {
    EXPECT_DOUBLE_EQ(Resistor().metric(), 0.0);
    EXPECT_DOUBLE_EQ(Inductor().metric(), 0.0);
    EXPECT_THROW(Resistor(-1, 5), std::invalid_argument);
    EXPECT_THROW(Resistor(10, -1), std::invalid_argument);
    EXPECT_THROW(Resistor(10, 101), std::invalid_argument);
    EXPECT_THROW(Capacitor(0, false), std::invalid_argument);
    EXPECT_THROW(Capacitor(-1, false), std::invalid_argument);
    EXPECT_THROW(Inductor(-1, true), std::invalid_argument);
    EXPECT_THROW(Resistor(std::numeric_limits<double>::infinity()), std::invalid_argument);
    EXPECT_THROW(Capacitor(std::numeric_limits<double>::quiet_NaN()), std::invalid_argument);
    EXPECT_THROW(Component::setFrequency(0), std::invalid_argument);
    EXPECT_THROW(Component::setFrequency(-1), std::invalid_argument);
    EXPECT_DOUBLE_EQ(Component::frequency(), 1000.0);

    Resistor resistor(100, 5);
    for (const char* text : {"-10 5", "220", "wrong input", "Resistor: R=220 bad=5 metric=220"}) {
        std::istringstream input(text);
        input >> resistor;
        EXPECT_TRUE(input.fail());
        EXPECT_DOUBLE_EQ(resistor.resistance(), 100.0);
    }
    Capacitor capacitor(1e-6, true);
    std::istringstream zero_capacitance("0 0");
    zero_capacitance >> capacitor;
    EXPECT_TRUE(zero_capacitance.fail());
    EXPECT_DOUBLE_EQ(capacitor.capacitance(), 1e-6);
    Inductor inductor(0.01, true);
    std::istringstream negative_inductance("-1 0");
    negative_inductance >> inductor;
    EXPECT_TRUE(negative_inductance.fail());
    EXPECT_DOUBLE_EQ(inductor.inductance(), 0.01);
}

TEST_F(ElectronicsTest, CollectionGrowsSumsAndRemoves) {
    ComponentCollection components;
    EXPECT_TRUE(components.empty());
    EXPECT_DOUBLE_EQ(components.totalMetric(), 0.0);
    EXPECT_THROW(components[0], std::out_of_range);
    EXPECT_THROW(components.remove(0), std::out_of_range);
    EXPECT_THROW(components.add(nullptr), std::invalid_argument);

    components.add(std::make_unique<Resistor>(100, 5));
    components.add(std::make_unique<Capacitor>(1e-6, true));
    components.add(std::make_unique<Inductor>(0.01, true));
    ASSERT_EQ(components.size(), 3u);
    EXPECT_NEAR(components.totalMetric(), 321.986796163691, 1e-9);
    const ComponentCollection& view = components;
    EXPECT_DOUBLE_EQ(view[0].metric(), 100.0);
    EXPECT_THROW(view[3], std::out_of_range);

    components.remove(1);
    ASSERT_EQ(components.size(), 2u);
    EXPECT_NE(dynamic_cast<const Inductor*>(&components[1]), nullptr);
    components.remove(1);
    components.remove(0);
    EXPECT_TRUE(components.empty());
    components.add(std::make_unique<Resistor>(50, 0));
    components.clear();
    EXPECT_TRUE(components.empty());
}

TEST_F(ElectronicsTest, ClonePreservesConcreteTypeAndIsIndependent) {
    std::unique_ptr<Component> originals[] = {
        std::make_unique<Resistor>(100, 5),
        std::make_unique<Capacitor>(1e-6, true),
        std::make_unique<Inductor>(0.01, true)
    };
    const char* new_values[] = {"200 10", "0.000002 0", "0.02 0"};
    for (int i = 0; i < 3; ++i) {
        auto copy = originals[i]->clone();
        ASSERT_NE(copy.get(), originals[i].get());
        EXPECT_EQ(typeid(*copy), typeid(*originals[i]));
        EXPECT_EQ(*copy, *originals[i]);
        const double original_metric = originals[i]->metric();
        std::istringstream input(new_values[i]);
        input >> *copy;
        ASSERT_FALSE(input.fail());
        EXPECT_NE(*copy, *originals[i]);
        EXPECT_DOUBLE_EQ(originals[i]->metric(), original_metric);
    }
}

TEST_F(ElectronicsTest, CollectionCopyClonesObjectsAndSupportsAssignment) {
    ComponentCollection original;
    original.add(std::make_unique<Resistor>(100, 5));
    original.add(std::make_unique<Capacitor>(1e-6, true));
    ComponentCollection copy(original);
    ASSERT_EQ(copy.size(), 2u);
    EXPECT_NE(&copy[0], &original[0]);
    EXPECT_NE(dynamic_cast<const Capacitor*>(&copy[1]), nullptr);
    std::istringstream input("220 10");
    input >> copy[0];
    EXPECT_DOUBLE_EQ(original[0].metric(), 100.0);

    ComponentCollection assigned;
    assigned.add(std::make_unique<Inductor>());
    assigned = original;
    ASSERT_EQ(assigned.size(), 2u);
    EXPECT_NE(&assigned[0], &original[0]);
    EXPECT_DOUBLE_EQ(assigned.totalMetric(), original.totalMetric());
    assigned = ComponentCollection();
    EXPECT_TRUE(assigned.empty());
    const ComponentCollection empty_copy(assigned);
    EXPECT_TRUE(empty_copy.empty());
}

TEST_F(ElectronicsTest, CollectionMoveTransfersOwnershipAndHandlesSelfAssignment) {
    ComponentCollection source;
    source.add(std::make_unique<Resistor>(100, 5));
    const Component* address = &source[0];
    ComponentCollection moved(std::move(source));
    EXPECT_TRUE(source.empty());
    EXPECT_EQ(&moved[0], address);
    source.add(std::make_unique<Capacitor>());

    ComponentCollection target;
    target.add(std::make_unique<Inductor>());
    target = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(&target[0], address);
    ComponentCollection& alias = target;
    target = alias;
    target = std::move(alias);
    ASSERT_EQ(target.size(), 1u);
    EXPECT_DOUBLE_EQ(target[0].metric(), 100.0);
}

namespace {

class TrackedComponent : public Component {
public:
    TrackedComponent(int& alive, bool fail_clone)
        : alive_(alive), fail_clone_(fail_clone) {
        ++alive_;
    }

    ~TrackedComponent() override { --alive_; }
    double metric() const override { return 1.0; }
    void print(std::ostream& out) const override { out << "Tracked"; }
    void read(std::istream&) override {}

    std::unique_ptr<Component> clone() const override {
        if (fail_clone_) {
            throw std::runtime_error("Cannot clone this test component");
        }
        return std::make_unique<TrackedComponent>(alive_, false);
    }

private:
    int& alive_;
    bool fail_clone_;
};

} // namespace

TEST_F(ElectronicsTest, VirtualDestructionAndFailedCopyReleaseObjects) {
    int alive = 0;
    {
        ComponentCollection source;
        source.add(std::make_unique<TrackedComponent>(alive, false));
        source.add(std::make_unique<TrackedComponent>(alive, true));
        ComponentCollection target;
        target.add(std::make_unique<TrackedComponent>(alive, false));
        EXPECT_EQ(alive, 3);
        const Component* previous = &target[0];

        EXPECT_THROW(target = source, std::runtime_error);
        EXPECT_EQ(alive, 3);
        EXPECT_EQ(&target[0], previous);
        source.remove(0);
        EXPECT_EQ(alive, 2);
        source.clear();
        EXPECT_EQ(alive, 1);
    }
    EXPECT_EQ(alive, 0);
}
