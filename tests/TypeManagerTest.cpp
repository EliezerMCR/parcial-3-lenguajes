#include <gtest/gtest.h>
#include "TypeManager.h"

/**
 * @brief Tests para la clase TypeManager
 */
class TypeManagerTest : public ::testing::Test {
protected:
    TypeManager manager;

    void SetUp() override {
        // Definir algunos tipos básicos para usar en los tests
        manager.defineAtomic("char", 1, 1);
        manager.defineAtomic("int", 4, 4);
        manager.defineAtomic("double", 8, 8);
    }
};

TEST_F(TypeManagerTest, DefineAtomicType) {
    TypeManager freshManager;

    EXPECT_TRUE(freshManager.defineAtomic("byte", 1, 1));
    EXPECT_TRUE(freshManager.typeExists("byte"));
    EXPECT_EQ(freshManager.getTypeCount(), 1);

    auto type = freshManager.getType("byte");
    ASSERT_NE(type, nullptr);
    EXPECT_EQ(type->getName(), "byte");
    EXPECT_EQ(type->getSize(), 1);
    EXPECT_TRUE(type->isAtomic());
}

TEST_F(TypeManagerTest, DuplicateTypeName) {
    // Intentar definir un tipo con nombre duplicado debe fallar
    EXPECT_FALSE(manager.defineAtomic("int", 4, 4));
    EXPECT_EQ(manager.getTypeCount(), 3);  // Solo los 3 del setup
}

TEST_F(TypeManagerTest, DefineStructType) {
    std::vector<std::string> fields = {"char", "int"};
    EXPECT_TRUE(manager.defineStruct("mystruct", fields));
    EXPECT_TRUE(manager.typeExists("mystruct"));

    auto type = manager.getType("mystruct");
    ASSERT_NE(type, nullptr);
    EXPECT_TRUE(type->isStruct());
    EXPECT_EQ(type->getName(), "mystruct");
}

TEST_F(TypeManagerTest, DefineStructWithUnknownType) {
    // Intentar definir un struct con un tipo que no existe
    std::vector<std::string> fields = {"char", "unknown_type"};
    EXPECT_FALSE(manager.defineStruct("mystruct", fields));
    EXPECT_FALSE(manager.typeExists("mystruct"));
}

TEST_F(TypeManagerTest, DefineEmptyStruct) {
    // Struct sin campos debe fallar
    std::vector<std::string> fields;
    EXPECT_FALSE(manager.defineStruct("empty", fields));
}

TEST_F(TypeManagerTest, DefineUnionType) {
    std::vector<std::string> variants = {"int", "double"};
    EXPECT_TRUE(manager.defineUnion("myunion", variants));
    EXPECT_TRUE(manager.typeExists("myunion"));

    auto type = manager.getType("myunion");
    ASSERT_NE(type, nullptr);
    EXPECT_TRUE(type->isUnion());
}

TEST_F(TypeManagerTest, DefineUnionWithUnknownType) {
    std::vector<std::string> variants = {"int", "nonexistent"};
    EXPECT_FALSE(manager.defineUnion("myunion", variants));
    EXPECT_FALSE(manager.typeExists("myunion"));
}

TEST_F(TypeManagerTest, DefineEmptyUnion) {
    // Union sin variantes debe fallar
    std::vector<std::string> variants;
    EXPECT_FALSE(manager.defineUnion("empty", variants));
}

TEST_F(TypeManagerTest, ComplexTypeDefinitions) {
    // Definir struct que usa tipos atómicos
    std::vector<std::string> structFields = {"char", "int", "double"};
    EXPECT_TRUE(manager.defineStruct("complex_struct", structFields));

    // Definir union que usa el struct
    std::vector<std::string> unionVariants = {"int", "complex_struct"};
    EXPECT_TRUE(manager.defineUnion("complex_union", unionVariants));

    // Definir otro struct que usa el union
    std::vector<std::string> outerStructFields = {"char", "complex_union"};
    EXPECT_TRUE(manager.defineStruct("outer_struct", outerStructFields));

    EXPECT_EQ(manager.getTypeCount(), 6);  // 3 atómicos + 3 compuestos
}

TEST_F(TypeManagerTest, GetNonExistentType) {
    auto type = manager.getType("does_not_exist");
    EXPECT_EQ(type, nullptr);
}

TEST_F(TypeManagerTest, TypeExistsCheck) {
    EXPECT_TRUE(manager.typeExists("int"));
    EXPECT_TRUE(manager.typeExists("char"));
    EXPECT_TRUE(manager.typeExists("double"));
    EXPECT_FALSE(manager.typeExists("float"));
    EXPECT_FALSE(manager.typeExists(""));
}

TEST_F(TypeManagerTest, InvalidAtomicParameters) {
    TypeManager freshManager;

    // Representación cero debe fallar
    EXPECT_FALSE(freshManager.defineAtomic("invalid1", 0, 4));

    // Alineación cero debe fallar
    EXPECT_FALSE(freshManager.defineAtomic("invalid2", 4, 0));

    EXPECT_EQ(freshManager.getTypeCount(), 0);
}

TEST_F(TypeManagerTest, RecursiveTypeDefinition) {
    // Definir struct A
    std::vector<std::string> fieldsA = {"int"};
    EXPECT_TRUE(manager.defineStruct("A", fieldsA));

    // Definir struct B que usa A
    std::vector<std::string> fieldsB = {"A", "char"};
    EXPECT_TRUE(manager.defineStruct("B", fieldsB));

    // Definir struct C que usa B y A
    std::vector<std::string> fieldsC = {"B", "A"};
    EXPECT_TRUE(manager.defineStruct("C", fieldsC));

    auto typeC = manager.getType("C");
    ASSERT_NE(typeC, nullptr);
    EXPECT_GT(typeC->getSize(), 0);
}
