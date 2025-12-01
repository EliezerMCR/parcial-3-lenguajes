#include "TypeManager.h"
#include "CommandParser.h"
#include "MemoryCalculator.h"
#include <iostream>
#include <string>

void printWelcome() {
    std::cout << "========================================\n";
    std::cout << "  Simulador de Manejador de Tipos\n";
    std::cout << "  CI3641 - Lenguajes de Programación I\n";
    std::cout << "========================================\n\n";
    std::cout << "Comandos disponibles:\n";
    std::cout << "  ATOMICO <nombre> <representacion> <alineacion>\n";
    std::cout << "  STRUCT <nombre> [<tipo> ...]\n";
    std::cout << "  UNION <nombre> [<tipo> ...]\n";
    std::cout << "  DESCRIBIR <nombre>\n";
    std::cout << "  SALIR\n\n";
}

bool processAtomico(TypeManager& manager, const Command& cmd) {
    try {
        size_t representation = std::stoull(cmd.args[0]);
        size_t alignment = std::stoull(cmd.args[1]);

        if (manager.defineAtomic(cmd.name, representation, alignment)) {
            std::cout << "Tipo atómico '" << cmd.name << "' definido correctamente.\n";
            return true;
        } else {
            std::cout << "Error: No se pudo definir el tipo '" << cmd.name
                      << "'. Verifique que el nombre no esté en uso.\n";
            return false;
        }
    } catch (const std::exception& e) {
        std::cout << "Error: Argumentos inválidos. Use: ATOMICO <nombre> <representacion> <alineacion>\n";
        return false;
    }
}


bool processStruct(TypeManager& manager, const Command& cmd) {
    if (manager.defineStruct(cmd.name, cmd.args)) {
        std::cout << "Struct '" << cmd.name << "' definido correctamente.\n";
        return true;
    } else {
        std::cout << "Error: No se pudo definir el struct '" << cmd.name
                  << "'. Verifique que todos los tipos existan y el nombre no esté en uso.\n";
        return false;
    }
}


bool processUnion(TypeManager& manager, const Command& cmd) {
    if (manager.defineUnion(cmd.name, cmd.args)) {
        std::cout << "Union '" << cmd.name << "' definido correctamente.\n";
        return true;
    } else {
        std::cout << "Error: No se pudo definir el union '" << cmd.name
                  << "'. Verifique que todos los tipos existan y el nombre no esté en uso.\n";
        return false;
    }
}


bool processDescribir(TypeManager& manager, const Command& cmd) {
    auto type = manager.getType(cmd.name);
    if (type) {
        std::cout << "\n" << MemoryCalculator::describe(type) << "\n";
        return true;
    } else {
        std::cout << "Error: El tipo '" << cmd.name << "' no existe.\n";
        return false;
    }
}


int main() {
    TypeManager manager;
    printWelcome();

    std::string line;
    bool running = true;

    while (running) {
        std::cout << "> ";

        // Leer línea de entrada
        if (!std::getline(std::cin, line)) {
            // EOF o error de lectura
            break;
        }

        // Parsear comando
        Command cmd = CommandParser::parse(line);

        // Procesar comando
        switch (cmd.type) {
            case CommandType::ATOMICO:
                processAtomico(manager, cmd);
                break;

            case CommandType::STRUCT:
                processStruct(manager, cmd);
                break;

            case CommandType::UNION:
                processUnion(manager, cmd);
                break;

            case CommandType::DESCRIBIR:
                processDescribir(manager, cmd);
                break;

            case CommandType::SALIR:
                std::cout << "Saliendo del simulador...\n";
                running = false;
                break;

            case CommandType::INVALID:
                if (!line.empty()) {
                    std::cout << "Comando inválido. Use ATOMICO, STRUCT, UNION, DESCRIBIR o SALIR.\n";
                }
                break;
        }

        std::cout << "\n";
    }

    return 0;
}
