#define COMMANDPARSER_H

#include <string>
#include <vector>

/**
 * @brief Tipos de comandos soportados
 */
enum class CommandType {
    ATOMICO,
    STRUCT,
    UNION,
    DESCRIBIR,
    SALIR,
    INVALID
};

/**
 * @brief Estructura que representa un comando parseado
 */
struct Command {
    CommandType type;
    std::string name;                   // Nombre del tipo (para todos los comandos excepto SALIR)
    std::vector<std::string> args;      // Argumentos adicionales (tipos de campos, representación, etc.)
};

/**
 * @brief Parser de comandos del usuario
 *
 * Parsea las líneas de entrada del usuario y las convierte en objetos Command.
 */
class CommandParser {
public:
    /**
     * @brief Parsea una linea de entrada
     * @param line Linea de texto ingresada por el usuario
     * @return Comando parseado
     */
    static Command parse(const std::string& line);

private:
    /**
     * @brief Divide una cadena en tokens separados por espacios
     * @param str Cadena a dividir
     * @return Vector de tokens
     */
    static std::vector<std::string> tokenize(const std::string& str);

    /**
     * @brief Convierte un string a CommandType
     * @param cmd String del comando
     * @return Tipo de comando
     */
    static CommandType stringToCommandType(const std::string& cmd);
};
