#ifndef ATOMICTYPE_H
#define ATOMICTYPE_H

#include "DataType.h"

/**
 * @brief Representa un tipo atómico
 * Un tipo atómico es un tipo básico definido por el usuario con un nombre,
 * tamaño de representación y requerimiento de alineación.
 *
 */
class AtomicType : public DataType {
private:
    std::string name;           // Nombre del tipo
    size_t representation;      // Tamaño en bytes
    size_t alignment;           // Alineación en bytes

public:
    /**
     * @brief Constructor de tipo atómico
     * @param name Nombre del tipo
     * @param representation Tamaño en bytes
     * @param alignment Alineación en bytes
     */
    AtomicType(const std::string& name, size_t representation, size_t alignment);

    std::string getName() const override;
    size_t getSize() const override;
    size_t getAlignment() const override;
    bool isAtomic() const override;
    bool isStruct() const override;
    bool isUnion() const override;

    /**
     * @brief Obtiene el tamaño de representación
     * @return Tamaño de representación en bytes
     */
    size_t getRepresentation() const;
};

#endif
