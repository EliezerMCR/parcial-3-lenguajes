#include "StructType.h"
#include <algorithm>

StructType::StructType(const std::string& name, const std::vector<std::shared_ptr<DataType>>& fields)
    : name(name), fields(fields) {
}

std::string StructType::getName() const {
    return name;
}

size_t StructType::getSize() const {
    // Retorna el tamaño sin empaquetar (con padding normal)
    return calculateSize(false, false);
}

size_t StructType::getAlignment() const {
    // La alineación del struct es la máxima alineación de sus campos
    size_t maxAlign = 1;
    for (const auto& field : fields) {
        maxAlign = std::max(maxAlign, field->getAlignment());
    }
    return maxAlign;
}

bool StructType::isAtomic() const {
    return false;
}

bool StructType::isStruct() const {
    return true;
}

bool StructType::isUnion() const {
    return false;
}

const std::vector<std::shared_ptr<DataType>>& StructType::getFields() const {
    return fields;
}

/**
 * @brief Redondea hacia arriba al siguiente multiplo de alignment
 */
static size_t alignUp(size_t value, size_t alignment) {
    if (alignment == 0) return value;
    return ((value + alignment - 1) / alignment) * alignment;
}

size_t StructType::calculateSize(bool packed, bool optimized) const {
    if (fields.empty()) {
        return 0;
    }

    // Crear una copia de los campos para posible reordenamiento
    std::vector<std::shared_ptr<DataType>> orderedFields = fields;

    // Si se requiere optimización, reordenar por alineación descendente
    if (optimized) {
        std::sort(orderedFields.begin(), orderedFields.end(),
            [](const std::shared_ptr<DataType>& a, const std::shared_ptr<DataType>& b) {
                // Ordenar por alineación descendente, y por tamaño descendente en caso de empate
                if (a->getAlignment() != b->getAlignment()) {
                    return a->getAlignment() > b->getAlignment();
                }
                return a->getSize() > b->getSize();
            });
    }

    size_t offset = 0;

    // Calcular el tamaño considerando cada campo
    for (const auto& field : orderedFields) {
        size_t fieldSize = field->getSize();
        size_t fieldAlign = packed ? 1 : field->getAlignment();

        // Alinear el offset actual
        offset = alignUp(offset, fieldAlign);

        // Agregar el tamaño del campo
        offset += fieldSize;
    }

    // Padding final: el struct debe ser múltiplo de su alineación
    if (!packed) {
        size_t structAlign = getAlignment();
        offset = alignUp(offset, structAlign);
    }

    return offset;
}

size_t StructType::calculateWastedBytes(bool packed, bool optimized) const {
    if (fields.empty()) {
        return 0;
    }

    // Total de bytes ocupados por los campos (sin padding)
    size_t totalFieldSize = 0;
    for (const auto& field : fields) {
        totalFieldSize += field->getSize();
    }

    // Tamaño total del struct con la estrategia especificada
    size_t totalSize = calculateSize(packed, optimized);

    // Bytes desperdiciados = tamaño total - suma de tamaños de campos
    return totalSize - totalFieldSize;
}
