#include "CommandParser.h"
#include <sstream>
#include <algorithm>

std::vector<std::string> CommandParser::tokenize(const std::string& str) {
    std::vector<std::string> tokens;
    std::istringstream iss(str);
    std::string token;

    while (iss >> token) {
        tokens.push_back(token);
    }

    return tokens;
}

CommandType CommandParser::stringToCommandType(const std::string& cmd) {
    if (cmd == "ATOMICO") return CommandType::ATOMICO;
    if (cmd == "STRUCT") return CommandType::STRUCT;
    if (cmd == "UNION") return CommandType::UNION;
    if (cmd == "DESCRIBIR") return CommandType::DESCRIBIR;
    if (cmd == "SALIR") return CommandType::SALIR;
    return CommandType::INVALID;
}

Command CommandParser::parse(const std::string& line) {
    Command cmd;
    cmd.type = CommandType::INVALID;

    // Tokenizar la línea
    std::vector<std::string> tokens = tokenize(line);

    // Verificar que haya al menos un token
    if (tokens.empty()) {
        return cmd;
    }

    // Obtener el tipo de comando
    cmd.type = stringToCommandType(tokens[0]);

    // Parsear según el tipo de comando
    switch (cmd.type) {
        case CommandType::ATOMICO:
            // ATOMICO <nombre> <representación> <alineación>
            if (tokens.size() == 4) {
                cmd.name = tokens[1];
                cmd.args.push_back(tokens[2]);  // representación
                cmd.args.push_back(tokens[3]);  // alineación
            } else {
                cmd.type = CommandType::INVALID;
            }
            break;

        case CommandType::STRUCT:
            // STRUCT <nombre> [<tipo1> <tipo2> ...]
            if (tokens.size() >= 2) {
                cmd.name = tokens[1];
                for (size_t i = 2; i < tokens.size(); ++i) {
                    cmd.args.push_back(tokens[i]);
                }
                // Validar que haya al menos un campo
                if (cmd.args.empty()) {
                    cmd.type = CommandType::INVALID;
                }
            } else {
                cmd.type = CommandType::INVALID;
            }
            break;

        case CommandType::UNION:
            // UNION <nombre> [<tipo1> <tipo2> ...]
            if (tokens.size() >= 2) {
                cmd.name = tokens[1];
                for (size_t i = 2; i < tokens.size(); ++i) {
                    cmd.args.push_back(tokens[i]);
                }
                // Validar que haya al menos una variante
                if (cmd.args.empty()) {
                    cmd.type = CommandType::INVALID;
                }
            } else {
                cmd.type = CommandType::INVALID;
            }
            break;

        case CommandType::DESCRIBIR:
            // DESCRIBIR <nombre>
            if (tokens.size() == 2) {
                cmd.name = tokens[1];
            } else {
                cmd.type = CommandType::INVALID;
            }
            break;

        case CommandType::SALIR:
            // SALIR (sin argumentos)
            if (tokens.size() != 1) {
                cmd.type = CommandType::INVALID;
            }
            break;

        case CommandType::INVALID:
        default:
            // Ya está marcado como inválido
            break;
    }

    return cmd;
}
