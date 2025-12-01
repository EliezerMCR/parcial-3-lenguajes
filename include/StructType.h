#define STRUCTTYPE_H

#include "DataType.h"
#include <vector>
#include <memory>

/**
 * @brief Representa un tipo struct (registro)
 *
 * Un struct es un tipo compuesto que contiene una secuencia de campos.
 * Los campos se almacenan consecutivamente en memoria, con posible padding
 * para cumplir con los requerimientos de alineación.
 *
 */
class StructType : public DataType {
private:
    std::string name;                           // Nombre del struct
    std::vector<std::shared_ptr<DataType>> fields;  // Lista de campos (tipos)

public:
    /**
     * @brief Constructor de tipo struct
     * @param name Nombre del struct
     * @param fields Vector de tipos que componen los campos del struct
     */
    StructType(const std::string& name, const std::vector<std::shared_ptr<DataType>>& fields);

    std::string getName() const override;
    size_t getSize() const override;
    size_t getAlignment() const override;
    bool isAtomic() const override;
    bool isStruct() const override;
    bool isUnion() const override;

    /**
     * @brief Obtiene los campos del struct
     * @return Vector de punteros a los tipos de los campos
     */
    const std::vector<std::shared_ptr<DataType>>& getFields() const;

    /**
     * @brief Calcula el tamaño del struct con una estrategia específica
     * @param packed Si es true, calcula tamaño empaquetado (sin padding)
     * @param optimized Si es true, reordena campos para minimizar padding
     * @return Tamaño en bytes
     */
    size_t calculateSize(bool packed, bool optimized) const;

    /**
     * @brief Calcula bytes desperdiciados (padding)
     * @param packed Si es true, calcula con empaquetado
     * @param optimized Si es true, calcula con reordenamiento óptimizado
     * @return Cantidad de bytes de padding
     */
    size_t calculateWastedBytes(bool packed, bool optimized) const;
};
