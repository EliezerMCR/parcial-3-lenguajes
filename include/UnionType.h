#define UNIONTYPE_H

#include "DataType.h"
#include <vector>
#include <memory>

/**
 * @brief Representa un tipo union (registro variante)
 *
 * Un union es un tipo que puede contener uno de varios tipos posibles,
 * pero solo uno a la vez.
 *
 */
class UnionType : public DataType {
private:
    std::string name;                           // Nombre del union
    std::vector<std::shared_ptr<DataType>> variants;  // Lista de variantes (tipos)

public:
    /**
     * @brief Constructor de tipo union
     * @param name Nombre del union
     * @param variants Vector de tipos que pueden ser almacenados en el union
     */
    UnionType(const std::string& name, const std::vector<std::shared_ptr<DataType>>& variants);

    std::string getName() const override;
    size_t getSize() const override;
    size_t getAlignment() const override;
    bool isAtomic() const override;
    bool isStruct() const override;
    bool isUnion() const override;

    /**
     * @brief Obtiene las variantes del union
     * @return Vector de punteros a los tipos de las variantes
     */
    const std::vector<std::shared_ptr<DataType>>& getVariants() const;

    /**
     * @brief Calcula el tamaño del union con una estrategia específica
     * @param packed Si es true, calcula tamaño empaquetado (sin padding final)
     * @return Tamaño en bytes
     */
    size_t calculateSize(bool packed) const;

    /**
     * @brief Calcula bytes desperdiciados (diferencia entre tamaño total y campo más grande)
     * @param packed Si es true, calcula con empaquetado
     * @return Cantidad de bytes desperdiciados
     */
    size_t calculateWastedBytes(bool packed) const;
};
