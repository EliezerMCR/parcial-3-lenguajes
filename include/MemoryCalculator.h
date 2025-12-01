#define MEMORYCALCULATOR_H

#include "DataType.h"
#include <memory>
#include <string>

/**
 * @brief Información sobre el layout de memoria de un tipo
 */
struct MemoryInfo {
    size_t size;              // Tamaño total en bytes
    size_t alignment;         // Alineación requerida
    size_t wastedBytes;       // Bytes desperdiciados (padding)
};

/**
 * @brief Estrategias de empaquetamiento
 */
enum class PackingStrategy {
    UNPACKED,   // Sin empaquetar (con padding normal)
    PACKED,     // Empaquetado (sin padding)
    OPTIMIZED   // Reordenando campos de manera óptima
};

/**
 * @brief Calculadora de información de memoria para tipos
 *
 * Esta clase proporciona metodos para calcular el tamaño, alineación
 * y bytes desperdiciados de un tipo bajo diferentes estrategias.
 */
class MemoryCalculator {
public:
    /**
     * @brief Calcula información de memoria para un tipo
     * @param type Tipo a analizar
     * @param strategy Estrategia de empaquetamiento a usar
     * @return Información de memoria calculada
     */
    static MemoryInfo calculate(const std::shared_ptr<DataType>& type, PackingStrategy strategy);

    /**
     * @brief Genera una descripción completa de un tipo con las tres estrategias
     * @param type Tipo a describir
     * @return String con la descripción formateada
     */
    static std::string describe(const std::shared_ptr<DataType>& type);

private:
    /**
     * @brief Convierte una estrategia a string
     */
    static std::string strategyToString(PackingStrategy strategy);
};
