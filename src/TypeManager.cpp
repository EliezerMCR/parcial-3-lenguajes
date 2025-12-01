#include "TypeManager.h"
#include "AtomicType.h"
#include "StructType.h"
#include "UnionType.h"

TypeManager::TypeManager() {
    // Constructor vacío": ya que no hay tipos predefinidos
}

bool TypeManager::defineAtomic(const std::string& name, size_t representation, size_t alignment) {
    // Verificar que el nombre no este en uso
    if (typeExists(name)) {
        return false;
    }

    // Validar parámetros
    if (representation == 0 || alignment == 0) {
        return false;
    }

    // Crear y registrar el tipo atomico
    auto atomicType = std::make_shared<AtomicType>(name, representation, alignment);
    types[name] = atomicType;

    return true;
}

bool TypeManager::defineStruct(const std::string& name, const std::vector<std::string>& fieldTypeNames) {
    // Verificar que el nombre no esté en uso
    if (typeExists(name)) {
        return false;
    }

    // Validar que hayua al menos un campo
    if (fieldTypeNames.empty()) {
        return false;
    }

    // Resolver los tipos de los campos
    std::vector<std::shared_ptr<DataType>> fields;
    for (const auto& typeName : fieldTypeNames) {
        auto fieldType = getType(typeName);
        if (!fieldType) {
            // Tipo no encontrado
            return false;
        }
        fields.push_back(fieldType);
    }

    // Crear y registrar el struct
    auto structType = std::make_shared<StructType>(name, fields);
    types[name] = structType;

    return true;
}

bool TypeManager::defineUnion(const std::string& name, const std::vector<std::string>& variantTypeNames) {
    // Verificar que el nombre no este' en uso
    if (typeExists(name)) {
        return false;
    }

    // Validar que haya al menos una variante
    if (variantTypeNames.empty()) {
        return false;
    }

    // Resolver los tipos de las variantes
    std::vector<std::shared_ptr<DataType>> variants;
    for (const auto& typeName : variantTypeNames) {
        auto variantType = getType(typeName);
        if (!variantType) {
            // Tipo no encontrado
            return false;
        }
        variants.push_back(variantType);
    }

    // Crear y registrar el union
    auto unionType = std::make_shared<UnionType>(name, variants);
    types[name] = unionType;

    return true;
}

std::shared_ptr<DataType> TypeManager::getType(const std::string& name) const {
    auto it = types.find(name);
    if (it != types.end()) {
        return it->second;
    }
    return nullptr;
}

bool TypeManager::typeExists(const std::string& name) const {
    return types.find(name) != types.end();
}

size_t TypeManager::getTypeCount() const {
    return types.size();
}
