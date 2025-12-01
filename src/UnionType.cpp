#include "UnionType.h"
#include <algorithm>

UnionType::UnionType(const std::string& name, const std::vector<std::shared_ptr<DataType>>& variants)
    : name(name), variants(variants) {
}

std::string UnionType::getName() const {
    return name;
}

size_t UnionType::getSize() const {
    // Retorna el tamaño sin empaquetar
    return calculateSize(false);
}

size_t UnionType::getAlignment() const {
    // La alineación del union es la máxima alineación de sus variantes
    size_t maxAlign = 1;
    for (const auto& variant : variants) {
        maxAlign = std::max(maxAlign, variant->getAlignment());
    }
    return maxAlign;
}

bool UnionType::isAtomic() const {
    return false;
}

bool UnionType::isStruct() const {
    return false;
}

bool UnionType::isUnion() const {
    return true;
}

const std::vector<std::shared_ptr<DataType>>& UnionType::getVariants() const {
    return variants;
}

static size_t alignUp(size_t value, size_t alignment) {
    if (alignment == 0) return value;
    return ((value + alignment - 1) / alignment) * alignment;
}

size_t UnionType::calculateSize(bool packed) const {
    if (variants.empty()) {
        return 0;
    }

    // El tamaño del union es el tamaño de la variante más grande
    size_t maxSize = 0;
    for (const auto& variant : variants) {
        maxSize = std::max(maxSize, variant->getSize());
    }

    // Si no está empaquetado, el tamaño debe ser múltiplo de la alineación del union
    if (!packed) {
        size_t unionAlign = getAlignment();
        maxSize = alignUp(maxSize, unionAlign);
    }

    return maxSize;
}

size_t UnionType::calculateWastedBytes(bool packed) const {
    if (variants.empty()) {
        return 0;
    }

    // Para un union, los bytes desperdiciados son la diferencia entre
    // el tamaño total y el tamaño de la variante más grande (sin padding)
    size_t maxVariantSize = 0;
    for (const auto& variant : variants) {
        maxVariantSize = std::max(maxVariantSize, variant->getSize());
    }

    size_t totalSize = calculateSize(packed);

    return totalSize - maxVariantSize;
}
