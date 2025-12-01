#include "AtomicType.h"

AtomicType::AtomicType(const std::string& name, size_t representation, size_t alignment)
    : name(name), representation(representation), alignment(alignment) {
}

std::string AtomicType::getName() const {
    return name;
}

size_t AtomicType::getSize() const {
    return representation;
}

size_t AtomicType::getAlignment() const {
    return alignment;
}

bool AtomicType::isAtomic() const {
    return true;
}

bool AtomicType::isStruct() const {
    return false;
}

bool AtomicType::isUnion() const {
    return false;
}

size_t AtomicType::getRepresentation() const {
    return representation;
}
