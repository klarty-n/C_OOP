#include "vector3D_set.h"

#include <gtest/gtest.h>

#include <sstream>
#include <utility>

TEST(Vector3DConstruction, DefaultAndCoordinates) {
    const Vector3D zero;
    EXPECT_DOUBLE_EQ(zero.x(), 0.0);
    EXPECT_DOUBLE_EQ(zero.y(), 0.0);
    EXPECT_DOUBLE_EQ(zero.z(), 0.0);

    const Vector3D value(-1.5, 2.0, 3.5);
    EXPECT_DOUBLE_EQ(value.x(), -1.5);
    EXPECT_DOUBLE_EQ(value.y(), 2.0);
    EXPECT_DOUBLE_EQ(value.z(), 3.5);
}

TEST(Vector3DEquality, ComparesAllCoordinates) {
    const Vector3D value(1, 2, 3);
    EXPECT_EQ(value, Vector3D(1, 2, 3));
    EXPECT_NE(value, Vector3D(0, 2, 3));
    EXPECT_NE(value, Vector3D(1, 0, 3));
    EXPECT_NE(value, Vector3D(1, 2, 0));
}

TEST(Vector3DSetConstruction, EmptySet) {
    const Vector3DSet set;
    EXPECT_TRUE(set.empty());
    EXPECT_EQ(set.size(), 0u);
    EXPECT_EQ(set.capacity(), 0u);
    EXPECT_FALSE(set.contains(Vector3D()));
    EXPECT_FALSE(set(Vector3D()));

    Vector3DSet empty;
    EXPECT_FALSE(empty.remove(Vector3D()));
}

TEST(Vector3DSetInsertion, AddsUniqueElementsAndChecksMembership) {
    Vector3DSet set;
    const Vector3D value(1, 2, 3);

    EXPECT_TRUE(set.add(value));
    EXPECT_FALSE(set.add(value));
    EXPECT_EQ(set.size(), 1u);
    EXPECT_FALSE(set.empty());
    EXPECT_TRUE(set.contains(value));
    EXPECT_TRUE(set(value));
    EXPECT_FALSE(set.contains(Vector3D(4, 5, 6)));
    EXPECT_FALSE(set(Vector3D(4, 5, 6)));
}

TEST(Vector3DSetInsertion, DoublesCapacityAndKeepsElements) {
    Vector3DSet set;
    const std::size_t expected_capacity[] = {1, 2, 4, 4, 8};

    for (int i = 0; i < 5; ++i) {
        EXPECT_TRUE(set.add(Vector3D(i, 0, 0)));
        EXPECT_EQ(set.capacity(), expected_capacity[i]);
        EXPECT_EQ(set.size(), static_cast<std::size_t>(i + 1));
    }
    for (int i = 0; i < 5; ++i) {
        EXPECT_TRUE(set.contains(Vector3D(i, 0, 0)));
    }
    EXPECT_FALSE(set.contains(Vector3D(9, 0, 0)));
}

TEST(Vector3DSetRemoval, RemovesMiddleFirstLastAndOnlyElement) {
    Vector3DSet set;
    for (int i = 1; i <= 4; ++i) {
        set.add(Vector3D(i, 0, 0));
    }

    EXPECT_TRUE(set.remove(Vector3D(2, 0, 0)));
    EXPECT_FALSE(set.remove(Vector3D(2, 0, 0)));
    EXPECT_EQ(set.size(), 3u);

    std::ostringstream output;
    output << set;
    EXPECT_EQ(output.str(), "{ (1, 0, 0), (3, 0, 0), (4, 0, 0) }");

    EXPECT_TRUE(set.remove(Vector3D(1, 0, 0)));
    EXPECT_TRUE(set.remove(Vector3D(4, 0, 0)));
    EXPECT_TRUE(set.contains(Vector3D(3, 0, 0)));
    EXPECT_EQ(set.size(), 1u);
    EXPECT_TRUE(set.remove(Vector3D(3, 0, 0)));
    EXPECT_TRUE(set.empty());
    EXPECT_FALSE(set.contains(Vector3D(3, 0, 0)));
    EXPECT_TRUE(set.add(Vector3D(5, 0, 0)));
    EXPECT_EQ(set.size(), 1u);
}

TEST(Vector3DSetCopy, ConstructorCreatesIndependentCopy) {
    Vector3DSet original;
    original.add(Vector3D(1, 2, 3));
    Vector3DSet copy(original);

    copy.remove(Vector3D(1, 2, 3));
    copy.add(Vector3D(4, 5, 6));
    EXPECT_TRUE(original.contains(Vector3D(1, 2, 3)));
    EXPECT_FALSE(original.contains(Vector3D(4, 5, 6)));
    EXPECT_FALSE(copy.contains(Vector3D(1, 2, 3)));

    const Vector3DSet empty;
    const Vector3DSet empty_copy(empty);
    EXPECT_TRUE(empty_copy.empty());
}

TEST(Vector3DSetCopy, AssignmentReplacesValuesAndHandlesEmptySource) {
    Vector3DSet original;
    original.add(Vector3D(1, 2, 3));
    Vector3DSet copy;
    copy.add(Vector3D(9, 9, 9));

    EXPECT_EQ(&(copy = original), &copy);
    EXPECT_EQ(copy, original);
    EXPECT_FALSE(copy.contains(Vector3D(9, 9, 9)));
    original.remove(Vector3D(1, 2, 3));
    EXPECT_TRUE(copy.contains(Vector3D(1, 2, 3)));

    copy = original;
    EXPECT_TRUE(copy.empty());
}

TEST(Vector3DSetMove, ConstructorEmptiesSourceAndAllowsReuse) {
    Vector3DSet source;
    source.add(Vector3D(1, 2, 3));
    Vector3DSet target(std::move(source));

    EXPECT_TRUE(target.contains(Vector3D(1, 2, 3)));
    EXPECT_TRUE(source.empty());
    EXPECT_EQ(source.capacity(), 0u);
    EXPECT_TRUE(source.add(Vector3D(4, 5, 6)));
    EXPECT_FALSE(target.contains(Vector3D(4, 5, 6)));

    Vector3DSet empty;
    const Vector3DSet moved_empty(std::move(empty));
    EXPECT_TRUE(moved_empty.empty());
    EXPECT_TRUE(empty.empty());
}

TEST(Vector3DSetMove, AssignmentReplacesValuesAndHandlesEmptySource) {
    Vector3DSet source;
    source.add(Vector3D(1, 2, 3));
    Vector3DSet target;
    target.add(Vector3D(9, 9, 9));

    EXPECT_EQ(&(target = std::move(source)), &target);
    EXPECT_TRUE(target.contains(Vector3D(1, 2, 3)));
    EXPECT_FALSE(target.contains(Vector3D(9, 9, 9)));
    EXPECT_TRUE(source.empty());
    EXPECT_EQ(source.capacity(), 0u);

    target = std::move(source);
    EXPECT_TRUE(target.empty());
    EXPECT_TRUE(target.add(Vector3D(4, 5, 6)));
}

TEST(Vector3DSetAssignment, SelfCopyAndSelfMovePreserveValues) {
    Vector3DSet set;
    set.add(Vector3D(1, 2, 3));
    Vector3DSet& alias = set;

    set = alias;
    EXPECT_TRUE(set.contains(Vector3D(1, 2, 3)));
    set = std::move(alias);
    EXPECT_TRUE(set.contains(Vector3D(1, 2, 3)));
    EXPECT_EQ(set.size(), 1u);
}

TEST(Vector3DSetOperators, CompoundAdditionAndRemoval) {
    Vector3DSet set;
    const Vector3D first(1, 0, 0);
    const Vector3D second(2, 0, 0);

    EXPECT_EQ(&(set += first), &set);
    (set += first) += second;
    EXPECT_EQ(set.size(), 2u);
    EXPECT_EQ(&(set -= first), &set);
    EXPECT_FALSE(set(first));
    EXPECT_TRUE(set(second));
    (set -= first) -= second;
    EXPECT_TRUE(set.empty());
}

TEST(Vector3DSetOperations, UnionIntersectionAndDifference) {
    Vector3DSet left;
    left.add(Vector3D(1, 0, 0));
    left.add(Vector3D(2, 0, 0));
    Vector3DSet right;
    right.add(Vector3D(2, 0, 0));
    right.add(Vector3D(3, 0, 0));

    Vector3DSet united = left | right;
    const Vector3DSet common = left & right;
    const Vector3DSet difference = left - right;

    EXPECT_EQ(united.size(), 3u);
    EXPECT_TRUE(united(Vector3D(1, 0, 0)));
    EXPECT_TRUE(united(Vector3D(2, 0, 0)));
    EXPECT_TRUE(united(Vector3D(3, 0, 0)));
    EXPECT_EQ(common.size(), 1u);
    EXPECT_TRUE(common(Vector3D(2, 0, 0)));
    EXPECT_EQ(difference.size(), 1u);
    EXPECT_TRUE(difference(Vector3D(1, 0, 0)));

    united.remove(Vector3D(1, 0, 0));
    EXPECT_EQ(left.size(), 2u);
    EXPECT_EQ(right.size(), 2u);
    EXPECT_TRUE(left(Vector3D(1, 0, 0)));
    EXPECT_FALSE(left(Vector3D(3, 0, 0)));
    EXPECT_FALSE(right(Vector3D(1, 0, 0)));
}

TEST(Vector3DSetOperations, EmptyOperandsAndSelfOperations) {
    Vector3DSet set;
    set.add(Vector3D(1, 2, 3));
    const Vector3DSet empty;

    EXPECT_EQ(set | empty, set);
    EXPECT_EQ(empty | set, set);
    EXPECT_TRUE((set & empty).empty());
    EXPECT_TRUE((empty & set).empty());
    EXPECT_EQ(set - empty, set);
    EXPECT_TRUE((empty - set).empty());
    EXPECT_EQ(set | set, set);
    EXPECT_EQ(set & set, set);
    EXPECT_TRUE((set - set).empty());
}

TEST(Vector3DSetEquality, IgnoresOrderAndDetectsDifferentElements) {
    Vector3DSet first;
    first.add(Vector3D(1, 0, 0));
    first.add(Vector3D(2, 0, 0));
    Vector3DSet second;
    second.add(Vector3D(2, 0, 0));
    second.add(Vector3D(1, 0, 0));

    EXPECT_EQ(first, second);
    EXPECT_FALSE(first != second);
    second.remove(Vector3D(1, 0, 0));
    EXPECT_NE(first, second);
    second.add(Vector3D(3, 0, 0));
    EXPECT_NE(first, second);
    EXPECT_EQ(Vector3DSet(), Vector3DSet());
}

TEST(Vector3DSetOutput, EmptySetAndInsertionOrder) {
    std::ostringstream output;
    output << Vector3DSet();
    EXPECT_EQ(output.str(), "{}");

    Vector3DSet set;
    set.add(Vector3D(4, 5, 6));
    set.add(Vector3D(1, 2, 3));
    output.str("");
    EXPECT_EQ(&(output << set), &output);
    EXPECT_EQ(output.str(), "{ (4, 5, 6), (1, 2, 3) }");
}

TEST(Vector3DSetStress, ThousandElementsWithoutDuplicates) {
    Vector3DSet set;
    for (int i = 0; i < 1000; ++i) {
        ASSERT_TRUE(set.add(Vector3D(i, 0, 0)));
    }
    EXPECT_EQ(set.size(), 1000u);

    for (int i = 0; i < 1000; ++i) {
        EXPECT_TRUE(set.contains(Vector3D(i, 0, 0)));
        EXPECT_FALSE(set.add(Vector3D(i, 0, 0)));
    }
    EXPECT_EQ(set.size(), 1000u);
}
