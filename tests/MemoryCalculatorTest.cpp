#include <gtest/gtest.h>
#include "MemoryCalculator.h"
#include "AtomicType.h"
#include "StructType.h"
#include "UnionType.h"

/**
 * @brief Tests para la clase MemoryCalculator
 */
class MemoryCalculatorTest : public ::testing::Test {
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

TEST_F(MemoryCalculatorTest, AtomicTypeCalculation) {
    MemoryInfo unpacked = MemoryCalculator::calculate(intType, PackingStrategy::UNPACKED);
    MemoryInfo packed = MemoryCalculator::calculate(intType, PackingStrategy::PACKED);
    MemoryInfo optimized = MemoryCalculator::calculate(intType, PackingStrategy::OPTIMIZED);

    // Para tipos atómicos, todas las estrategias dan el mismo resultado
    EXPECT_EQ(unpacked.size, 4);
    EXPECT_EQ(unpacked.alignment, 4);
    EXPECT_EQ(unpacked.wastedBytes, 0);

    EXPECT_EQ(packed.size, 4);
    EXPECT_EQ(packed.wastedBytes, 0);

    EXPECT_EQ(optimized.size, 4);
    EXPECT_EQ(optimized.wastedBytes, 0);
}

TEST_F(MemoryCalculatorTest, StructUnpackedCalculation) {
    // struct { char; int; } sin empaquetar
    std::vector<std::shared_ptr<DataType>> fields = {charType, intType};
    auto structType = std::make_shared<StructType>("test", fields);

    MemoryInfo info = MemoryCalculator::calculate(structType, PackingStrategy::UNPACKED);

    EXPECT_EQ(info.size, 8);          // char (1) + pad (3) + int (4)
    EXPECT_EQ(info.alignment, 4);     // max alignment
    EXPECT_EQ(info.wastedBytes, 3);   // padding bytes
}

TEST_F(MemoryCalculatorTest, StructPackedCalculation) {
    // struct { char; int; } empaquetado
    std::vector<std::shared_ptr<DataType>> fields = {charType, intType};
    auto structType = std::make_shared<StructType>("test", fields);

    MemoryInfo info = MemoryCalculator::calculate(structType, PackingStrategy::PACKED);

    EXPECT_EQ(info.size, 5);          // char (1) + int (4), sin padding
    EXPECT_EQ(info.alignment, 1);     // packed alignment
    EXPECT_EQ(info.wastedBytes, 0);   // sin padding
}

TEST_F(MemoryCalculatorTest, StructOptimizedCalculation) {
    // struct { char; int; char; } puede optimizarse
    std::vector<std::shared_ptr<DataType>> fields = {charType, intType, charType};
    auto structType = std::make_shared<StructType>("test", fields);

    MemoryInfo unoptimized = MemoryCalculator::calculate(structType, PackingStrategy::UNPACKED);
    MemoryInfo optimized = MemoryCalculator::calculate(structType, PackingStrategy::OPTIMIZED);

    // Sin optimizar: char + pad(3) + int + char + pad(3) = 12
    EXPECT_EQ(unoptimized.size, 12);
    EXPECT_EQ(unoptimized.wastedBytes, 6);

    // Optimizado: int + char + char + pad(2) = 8
    EXPECT_EQ(optimized.size, 8);
    EXPECT_EQ(optimized.wastedBytes, 2);

    EXPECT_LT(optimized.size, unoptimized.size);
    EXPECT_LT(optimized.wastedBytes, unoptimized.wastedBytes);
}

TEST_F(MemoryCalculatorTest, UnionCalculation) {
    // union { char; int; double; }
    std::vector<std::shared_ptr<DataType>> variants = {charType, intType, doubleType};
    auto unionType = std::make_shared<UnionType>("test", variants);

    MemoryInfo unpacked = MemoryCalculator::calculate(unionType, PackingStrategy::UNPACKED);
    MemoryInfo packed = MemoryCalculator::calculate(unionType, PackingStrategy::PACKED);

    // Sin empaquetar: tamaño del más grande (double = 8)
    EXPECT_EQ(unpacked.size, 8);
    EXPECT_EQ(unpacked.alignment, 8);
    EXPECT_EQ(unpacked.wastedBytes, 0);  // double es el más grande

    // Empaquetado: mismo tamaño pero alineación 1
    EXPECT_EQ(packed.size, 8);
    EXPECT_EQ(packed.alignment, 1);
}

TEST_F(MemoryCalculatorTest, ComplexStructOptimization) {
    // struct { char; double; int; char; }
    std::vector<std::shared_ptr<DataType>> fields = {
        charType, doubleType, intType, charType
    };
    auto structType = std::make_shared<StructType>("complex", fields);

    MemoryInfo unpacked = MemoryCalculator::calculate(structType, PackingStrategy::UNPACKED);
    MemoryInfo packed = MemoryCalculator::calculate(structType, PackingStrategy::PACKED);
    MemoryInfo optimized = MemoryCalculator::calculate(structType, PackingStrategy::OPTIMIZED);

    // Sin optimizar: muchos bytes desperdiciados
    EXPECT_GT(unpacked.wastedBytes, optimized.wastedBytes);

    // Empaquetado: sin bytes desperdiciados
    EXPECT_EQ(packed.wastedBytes, 0);
    EXPECT_EQ(packed.size, 1 + 8 + 4 + 1);  // suma exacta

    // Optimizado: mejor que unpacked pero con padding necesario
    EXPECT_LT(optimized.size, unpacked.size);
    EXPECT_GT(optimized.size, packed.size);
}

TEST_F(MemoryCalculatorTest, DescribeFunction) {
    std::vector<std::shared_ptr<DataType>> fields = {charType, intType};
    auto structType = std::make_shared<StructType>("test", fields);

    std::string description = MemoryCalculator::describe(structType);

    // Verificar que la descripción contiene las palabras clave esperadas
    EXPECT_NE(description.find("test"), std::string::npos);
    EXPECT_NE(description.find("Sin empaquetar"), std::string::npos);
    EXPECT_NE(description.find("Empaquetado"), std::string::npos);
    EXPECT_NE(description.find("óptima"), std::string::npos);
    EXPECT_NE(description.find("Tamaño"), std::string::npos);
    EXPECT_NE(description.find("Alineación"), std::string::npos);
    EXPECT_NE(description.find("desperdiciados"), std::string::npos);
}

TEST_F(MemoryCalculatorTest, AllSameAlignmentStruct) {
    // Cuando todos tienen la misma alineación, optimizar no ayuda
    std::vector<std::shared_ptr<DataType>> fields = {intType, intType, intType};
    auto structType = std::make_shared<StructType>("uniform", fields);

    MemoryInfo unpacked = MemoryCalculator::calculate(structType, PackingStrategy::UNPACKED);
    MemoryInfo optimized = MemoryCalculator::calculate(structType, PackingStrategy::OPTIMIZED);

    EXPECT_EQ(unpacked.size, optimized.size);
    EXPECT_EQ(unpacked.wastedBytes, 0);
    EXPECT_EQ(optimized.wastedBytes, 0);
}
