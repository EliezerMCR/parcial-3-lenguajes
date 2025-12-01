#define TYPEMANAGER_H

#include "DataType.h"
#include <memory>
#include <map>
#include <string>
#include <vector>

/**
 * @brief Gestor de tipos de datos
 *
 * Mantiene un registro de todos los tipos definidos (atómicos, struct, union)
 * y proporciona métodos para definir nuevos tipos y consultar tipos existentes.
 */
class TypeManager {
private:
    // Mapa de nombre de tipo -> tipo
    std::map<std::string, std::shared_ptr<DataType>> types;

public:
    /**
     * @brief Constructor
     */
    TypeManager();

    /**
     * @brief Define un nuevo tipo atómico
     * @param name Nombre del tipo
     * @param representation Tamaño en bytes
     * @param alignment Alineación en bytes
     * @return true si se definió correctamente, false si el nombre ya existe
     */
    bool defineAtomic(const std::string& name, size_t representation, size_t alignment);

    /**
     * @brief Define un nuevo tipo struct
     * @param name Nombre del struct
     * @param fieldTypeNames Lista de nombres de tipos para los campos
     * @return true si se definió correctamente, false si hay error
     */
    bool defineStruct(const std::string& name, const std::vector<std::string>& fieldTypeNames);

    /**
     * @brief Define un nuevo tipo union
     * @param name Nombre del union
     * @param variantTypeNames Lista de nombres de tipos para las variantes
     * @return true si se definió correctamente, false si hay error
     */
    bool defineUnion(const std::string& name, const std::vector<std::string>& variantTypeNames);

    /**
     * @brief Obtiene un tipo por su nombre
     * @param name Nombre del tipo
     * @return Puntero al tipo, o nullptr si no existe
     */
    std::shared_ptr<DataType> getType(const std::string& name) const;

    /**
     * @brief Verifica si existe un tipo con el nombre dado
     * @param name Nombre del tipo
     * @return true si existe, false en caso contrario
     */
    bool typeExists(const std::string& name) const;

    /**
     * @brief Obtiene el número de tipos definidos
     * @return Cantidad de tipos
     */
    size_t getTypeCount() const;
};
