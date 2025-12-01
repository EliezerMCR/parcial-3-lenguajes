#include <gtest/gtest.h>
#include "StructType.h"
#include "AtomicType.h"
#include <memory>

/**
 * @brief Tests para la clase StructType
 */
class StructTypeTest : public ::testing::Test {
protected:
    std::shared_ptr<DataType> charType;
    std::shared_ptr<DataType> intType;
    std::shared_ptr<DataType> doubleType;

    void SetUp() override {
        // Tipos comunes para los tests
        charType = std::make_shared<AtomicType>("char", 1, 1);
        intType = std::make_shared<AtomicType>("int", 4, 4);
        doubleType = std::make_shared<AtomicType>("double", 8, 8);
    }
};

TEST_F(StructTypeTest, EmptyStruct) {
    std::vector<std::shared_ptr<DataType>> fields;
    StructType emptyStruct("empty", fields);

    EXPECT_EQ(emptyStruct.getName(), "empty");
    EXPECT_EQ(emptyStruct.getSize(), 0);
    EXPECT_TRUE(emptyStruct.isStruct());
    EXPECT_FALSE(emptyStruct.isAtomic());
    EXPECT_FALSE(emptyStruct.isUnion());
}

TEST_F(StructTypeTest, SingleFieldStruct) {
    std::vector<std::shared_ptr<DataType>> fields = {intType};
    StructType singleField("single", fields);

    EXPECT_EQ(singleField.getName(), "single");
    EXPECT_EQ(singleField.getSize(), 4);
    EXPECT_EQ(singleField.getAlignment(), 4);
}

TEST_F(StructTypeTest, StructWithPadding) {
    // struct { char; int; } debe tener padding despues del char
    std::vector<std::shared_ptr<DataType>> fields = {charType, intType};
    StructType structWithPadding("padded", fields);

    // Sin empaquetar: char (1) + padding (3) + int (4) = 8
    EXPECT_EQ(structWithPadding.calculateSize(false, false), 8);
    EXPECT_EQ(structWithPadding.calculateWastedBytes(false, false), 3);
    EXPECT_EQ(structWithPadding.getAlignment(), 4);
}

TEST_F(StructTypeTest, PackedStruct) {
    // struct { char; int; } empaquetado
    std::vector<std::shared_ptr<DataType>> fields = {charType, intType};
    StructType structPacked("packed", fields);

    // Empaquetado: char (1) + int (4) = 5, sin padding
    EXPECT_EQ(structPacked.calculateSize(true, false), 5);
    EXPECT_EQ(structPacked.calculateWastedBytes(true, false), 0);
}

TEST_F(StructTypeTest, OptimizedOrdering) {
    // struct { char; int; char; } sin optimizar tiene mucho padding
    std::vector<std::shared_ptr<DataType>> fields = {charType, intType, charType};
    StructType structUnoptimized("unoptimized", fields);

    // Sin optimizar: char (1) + pad (3) + int (4) + char (1) + pad (3) = 12
    size_t unoptimizedSize = structUnoptimized.calculateSize(false, false);

    // Optimizado: int (4) + char (1) + char (1) + pad (2) = 8
    size_t optimizedSize = structUnoptimized.calculateSize(false, true);

    EXPECT_EQ(unoptimizedSize, 12);
    EXPECT_EQ(optimizedSize, 8);
    EXPECT_LT(optimizedSize, unoptimizedSize);
}

TEST_F(StructTypeTest, ComplexStruct) {
    // struct { char; double; int; }
    std::vector<std::shared_ptr<DataType>> fields = {charType, doubleType, intType};
    StructType complexStruct("complex", fields);

    // Sin optimizar: char (1) + pad (7) + double (8) + int (4) + pad (4) = 24
    EXPECT_EQ(complexStruct.calculateSize(false, false), 24);

    // Optimizado: double (8) + int (4) + char (1) + pad (3) = 16
    EXPECT_EQ(complexStruct.calculateSize(false, true), 16);

    EXPECT_EQ(complexStruct.getAlignment(), 8);
}

TEST_F(StructTypeTest, AllSameAlignment) {
    // Cuando todos los campos tienen la misma alineación, no hay diferencia
    std::vector<std::shared_ptr<DataType>> fields = {intType, intType, intType};
    StructType uniformStruct("uniform", fields);

    size_t unoptimized = uniformStruct.calculateSize(false, false);
    size_t optimized = uniformStruct.calculateSize(false, true);

    EXPECT_EQ(unoptimized, 12);
    EXPECT_EQ(optimized, 12);
    EXPECT_EQ(uniformStruct.calculateWastedBytes(false, false), 0);
}
