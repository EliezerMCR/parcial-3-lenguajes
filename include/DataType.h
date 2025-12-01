#ifndef DATATYPE_H
#define DATATYPE_H

#include <string>
#include <memory>

/**
 * @brief Clase base abstracta para todos los tipos de datos
 *
 * Representa un tipo de dato en el sistema de tipos.
 * Todos los tipos (atómicos, struct, union) heredan de esta clase.

 */
class DataType {
public:
    virtual ~DataType() = default;

    /**
     * @brief Obtiene el nombre del tipo
     * @return Nombre del tipo
     */
    virtual std::string getName() const = 0;

    /**
     * @brief Obtiene el tamaño del tipo en bytes (sin empaquetar)
     * @return Tamaño en bytes
     */
    virtual size_t getSize() const = 0;

    /**
     * @brief Obtiene la alineación requerida del tipo
     * @return Alineación en bytes
     */
    virtual size_t getAlignment() const = 0;

    /**
     * @brief Verifica si es un tipo atómico
     * @return true si es atómico, false en caso contrario
     */
    virtual bool isAtomic() const = 0;

    /**
     * @brief Verifica si es un tipo struct
     * @return true si es struct, false en caso contrario
     */
    virtual bool isStruct() const = 0;

    /**
     * @brief Verifica si es un tipo union
     * @return true si es union, false en caso contrario
     */
    virtual bool isUnion() const = 0;
};

#endif 