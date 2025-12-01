#include <gtest/gtest.h>
#include "AtomicType.h"

/**
 * @brief Tests para la clase AtomicType
 */
class AtomicTypeTest : public ::testing::Test {
protected:
    void SetUp() override {
    }
};

TEST_F(AtomicTypeTest, ConstructorAndGetters) {
    AtomicType charType("char", 1, 2);

    EXPECT_EQ(charType.getName(), "char");
    EXPECT_EQ(charType.getSize(), 1);
    EXPECT_EQ(charType.getAlignment(), 2);
    EXPECT_EQ(charType.getRepresentation(), 1);
}

TEST_F(AtomicTypeTest, TypeChecks) {
    AtomicType intType("int", 4, 4);

    EXPECT_TRUE(intType.isAtomic());
    EXPECT_FALSE(intType.isStruct());
    EXPECT_FALSE(intType.isUnion());
}

TEST_F(AtomicTypeTest, DifferentSizes) {
    AtomicType byte("byte", 1, 1);
    AtomicType word("word", 2, 2);
    AtomicType dword("dword", 4, 4);
    AtomicType qword("qword", 8, 8);

    EXPECT_EQ(byte.getSize(), 1);
    EXPECT_EQ(word.getSize(), 2);
    EXPECT_EQ(dword.getSize(), 4);
    EXPECT_EQ(qword.getSize(), 8);
}

TEST_F(AtomicTypeTest, DifferentAlignments) {
    // Casos donde alineación puede diferir del tamaño
    AtomicType type1("type1", 3, 4);
    AtomicType type2("type2", 5, 8);

    EXPECT_EQ(type1.getSize(), 3);
    EXPECT_EQ(type1.getAlignment(), 4);

    EXPECT_EQ(type2.getSize(), 5);
    EXPECT_EQ(type2.getAlignment(), 8);
}
