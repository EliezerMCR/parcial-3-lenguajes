#include "MemoryCalculator.h"
#include "AtomicType.h"
#include "StructType.h"
#include "UnionType.h"
#include <sstream>
#include <iomanip>

MemoryInfo MemoryCalculator::calculate(const std::shared_ptr<DataType>& type, PackingStrategy strategy) {
    MemoryInfo info;
    info.alignment = type->getAlignment();

    if (type->isAtomic()) {
        // Para tipos atómicos, no hay diferencia entre estrategias
        info.size = type->getSize();
        info.wastedBytes = 0;
    }
    else if (type->isStruct()) {
        auto structType = std::dynamic_pointer_cast<StructType>(type);

        switch (strategy) {
            case PackingStrategy::UNPACKED:
                info.size = structType->calculateSize(false, false);
                info.wastedBytes = structType->calculateWastedBytes(false, false);
                break;

            case PackingStrategy::PACKED:
                info.size = structType->calculateSize(true, false);
                info.wastedBytes = structType->calculateWastedBytes(true, false);
                info.alignment = 1;  // En packed, la alineación es 1
                break;

            case PackingStrategy::OPTIMIZED:
                info.size = structType->calculateSize(false, true);
                info.wastedBytes = structType->calculateWastedBytes(false, true);
                break;
        }
    }
    else if (type->isUnion()) {
        auto unionType = std::dynamic_pointer_cast<UnionType>(type);

        // Para unions, solo hay diferencia entre packed y unpacked
        // La optimización no aplica ya que solo se usa un campo a la vez
        bool packed = (strategy == PackingStrategy::PACKED);
        info.size = unionType->calculateSize(packed);
        info.wastedBytes = unionType->calculateWastedBytes(packed);

        if (packed) {
            info.alignment = 1;
        }
    }

    return info;
}

std::string MemoryCalculator::describe(const std::shared_ptr<DataType>& type) {
    std::ostringstream oss;

    oss << "Tipo: " << type->getName() << "\n";
    oss << std::string(50, '-') << "\n";

    // Calcular para cada estrategia
    PackingStrategy strategies[] = {
        PackingStrategy::UNPACKED,
        PackingStrategy::PACKED,
        PackingStrategy::OPTIMIZED
    };

    for (auto strategy : strategies) {
        MemoryInfo info = calculate(type, strategy);

        oss << "\n" << strategyToString(strategy) << ":\n";
        oss << "  Tamaño: " << info.size << " bytes\n";
        oss << "  Alineación: " << info.alignment << " bytes\n";
        oss << "  Bytes desperdiciados: " << info.wastedBytes << " bytes\n";
    }

    return oss.str();
}

std::string MemoryCalculator::strategyToString(PackingStrategy strategy) {
    switch (strategy) {
        case PackingStrategy::UNPACKED:
            return "Sin empaquetar";
        case PackingStrategy::PACKED:
            return "Empaquetado";
        case PackingStrategy::OPTIMIZED:
            return "Reordenando los campos de manera óptima";
        default:
            return "Desconocido";
    }
}
