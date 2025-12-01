#include <gtest/gtest.h>
#include "UnionType.h"
#include "AtomicType.h"
#include "StructType.h"
#include <memory>

/**
 * @brief Tests para la clase UnionType
 */
class UnionTypeTest : public ::testing::Test {
protected:
    std::shared_ptr<DataType> charType;
    std::shared_ptr<DataType> intType;
    std::shared_ptr<DataType> doubleType;

    void SetUp() override {
        charType = std::make_shared<AtomicType>("char", 1, 1);
        intType = std::make_shared<AtomicType>("int", 4, 4);
        doubleType = std::make_shared<AtomicType>("double", 8, 8);
    }
};

TEST_F(UnionTypeTest, EmptyUnion) {
    std::vector<std::shared_ptr<DataType>> variants;
    UnionType emptyUnion("empty", variants);

    EXPECT_EQ(emptyUnion.getName(), "empty");
    EXPECT_EQ(emptyUnion.getSize(), 0);
    EXPECT_TRUE(emptyUnion.isUnion());
    EXPECT_FALSE(emptyUnion.isAtomic());
    EXPECT_FALSE(emptyUnion.isStruct());
}

TEST_F(UnionTypeTest, SingleVariantUnion) {
    std::vector<std::shared_ptr<DataType>> variants = {intType};
    UnionType singleVariant("single", variants);

    EXPECT_EQ(singleVariant.getName(), "single");
    EXPECT_EQ(singleVariant.getSize(), 4);
    EXPECT_EQ(singleVariant.getAlignment(), 4);
}

TEST_F(UnionTypeTest, UnionSizeIsMaxVariant) {
    // union { char; int; double; } debe tener tamaño de double
    std::vector<std::shared_ptr<DataType>> variants = {charType, intType, doubleType};
    UnionType unionType("mixed", variants);

    // El tamaño debe ser el del elemento más grande (double = 8)
    EXPECT_EQ(unionType.calculateSize(false), 8);
    EXPECT_EQ(unionType.getAlignment(), 8);
}

TEST_F(UnionTypeTest, UnionPadding) {
    // union { char; int; } con alineación de int
    std::vector<std::shared_ptr<DataType>> variants = {charType, intType};
    UnionType unionType("padded", variants);

    // Sin empaquetar: tamaño = 4 (tamaño de int), alineación = 4
    EXPECT_EQ(unionType.calculateSize(false), 4);
    EXPECT_EQ(unionType.getAlignment(), 4);

    // Bytes desperdiciados = tamaño total - tamaño del campo más grande
    // = 4 - 4 = 0 (ya que int es el más grande)
    EXPECT_EQ(unionType.calculateWastedBytes(false), 0);
}

TEST_F(UnionTypeTest, UnionPackedVsUnpacked) {
    // Crear un tipo con tamaño impar
    auto byteType = std::make_shared<AtomicType>("byte", 3, 2);
    std::vector<std::shared_ptr<DataType>> variants = {byteType};
    UnionType unionType("test", variants);

    // Sin empaquetar: debe alinearse a múltiplo de 2
    size_t unpacked = unionType.calculateSize(false);
    EXPECT_EQ(unpacked, 4);

    // Empaquetado: tamaño exacto del campo más grande
    size_t packed = unionType.calculateSize(true);
    EXPECT_EQ(packed, 3);
}

TEST_F(UnionTypeTest, UnionWithSameSizeVariants) {
    // union con variantes del mismo tamaño
    auto int1 = std::make_shared<AtomicType>("int1", 4, 4);
    auto int2 = std::make_shared<AtomicType>("int2", 4, 4);
    auto int3 = std::make_shared<AtomicType>("int3", 4, 4);

    std::vector<std::shared_ptr<DataType>> variants = {int1, int2, int3};
    UnionType uniformUnion("uniform", variants);

    EXPECT_EQ(uniformUnion.getSize(), 4);
    EXPECT_EQ(uniformUnion.getAlignment(), 4);
    EXPECT_EQ(uniformUnion.calculateWastedBytes(false), 0);
}

TEST_F(UnionTypeTest, UnionWithStructVariant) {
    // union que contiene un struct
    std::vector<std::shared_ptr<DataType>> structFields = {charType, intType};
    auto structType = std::make_shared<StructType>("mystruct", structFields);

    std::vector<std::shared_ptr<DataType>> variants = {intType, structType};
    UnionType unionWithStruct("complex", variants);

    // El tamaño debe ser el del struct (que es mayor)
    EXPECT_EQ(unionWithStruct.getSize(), structType->getSize());
    EXPECT_EQ(unionWithStruct.getAlignment(), structType->getAlignment());
}
