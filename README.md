# Simulador de Manejador de Tipos

**Examen 3 - CI3641 Lenguajes de Programación I**
**Eliezer Cario: 18-10605**
**Universidad Simón Bolívar**
**Septiembre-Diciembre 2025**

## Descripción

Este proyecto implementa un simulador de manejador de tipos de datos que permite definir y analizar tipos atómicos, structs (registros) y unions (registros variantes). El simulador calcula información de memoria (tamaño, alineación, bytes desperdiciados) bajo tres estrategias diferentes:

1. **Sin empaquetar**: Layout natural con padding para cumplir requisitos de alineación
2. **Empaquetado**: Sin padding, todos los campos consecutivos
3. **Reordenando campos de manera óptima**: Reordena campos para minimizar padding

## Estructura del Proyecto

```
.
├── include/              # Archivos de cabecera (.h)
│   ├── DataType.h       # Clase base abstracta para tipos
│   ├── AtomicType.h     # Tipo atómico
│   ├── StructType.h     # Tipo struct
│   ├── UnionType.h      # Tipo union
│   ├── MemoryCalculator.h  # Calculadora de memoria
│   ├── TypeManager.h    # Gestor de tipos
│   └── CommandParser.h  # Parser de comandos
│
├── src/                  # Implementaciones (.cpp)
│   ├── DataType.cpp
│   ├── AtomicType.cpp
│   ├── StructType.cpp
│   ├── UnionType.cpp
│   ├── MemoryCalculator.cpp
│   ├── TypeManager.cpp
│   ├── CommandParser.cpp
│   └── main.cpp         # Programa principal
│
├── tests/                # Pruebas unitarias
│   ├── AtomicTypeTest.cpp
│   ├── StructTypeTest.cpp
│   ├── UnionTypeTest.cpp
│   ├── TypeManagerTest.cpp
│   └── MemoryCalculatorTest.cpp
│
├── CMakeLists.txt        # Sistema de compilación
├── PROBLEMA_1_SOLUCION.md  # Solución del Problema 1
└── README.md             # Este archivo
```

## Compilación

### Configurar el proyecto

```bash
mkdir build
cd build
cmake ..
```

### Compilar todo (programa principal + pruebas)

```bash
make
```

Esto generará:
- `build/type_manager` - Programa principal
- `build/test_type_manager` - Suite de pruebas unitarias


### Limpiar y recompilar

```bash
cd build
rm -rf *
cmake ..
make
```

## Ejecución

### Ejecutar el programa principal

Desde el directorio raíz del proyecto:
```bash
./build/type_manager
```

## Comandos Disponibles

El simulador acepta los siguientes comandos:

### 1. ATOMICO

Define un nuevo tipo atómico.

**Sintaxis:**
```
ATOMICO <nombre> <representación> <alineación>
```

**Parámetros:**
- `nombre`: Identificador del tipo
- `representación`: Tamaño en bytes
- `alineación`: Alineación requerida en bytes

**Ejemplos:**
```
ATOMICO char 1 1
ATOMICO int 4 4
ATOMICO double 8 8
ATOMICO byte 1 2
```

### 2. STRUCT

Define un nuevo tipo struct (registro).

**Sintaxis:**
```
STRUCT <nombre> <tipo1> <tipo2> ... <tipoN>
```

**Parámetros:**
- `nombre`: Identificador del struct
- `tipo1, tipo2, ..., tipoN`: Tipos de los campos (deben existir previamente)

**Ejemplos:**
```
STRUCT simple char int
STRUCT complex char double int char
STRUCT nested simple int
```

### 3. UNION

Define un nuevo tipo union (registro variante).

**Sintaxis:**
```
UNION <nombre> <tipo1> <tipo2> ... <tipoN>
```

**Parámetros:**
- `nombre`: Identificador del union
- `tipo1, tipo2, ..., tipoN`: Tipos de las variantes (deben existir previamente)

**Ejemplos:**
```
UNION variant int double
UNION mixed char simple int
```

### 4. DESCRIBIR

Muestra información detallada sobre un tipo.

**Sintaxis:**
```
DESCRIBIR <nombre>
```

**Parámetros:**
- `nombre`: Nombre del tipo a describir

**Ejemplo:**
```
DESCRIBIR simple
```

### 5. SALIR

Termina el programa.

**Sintaxis:**
```
SALIR
```

## Detalles de Implementación

### Cálculo de Tamaño y Padding

#### Structs

**Sin empaquetar:**
- Cada campo se alinea según su alineación requerida
- Se agrega padding entre campos cuando es necesario
- El struct completo se redondea a un múltiplo de su alineación máxima

**Empaquetado:**
- Los campos se colocan consecutivamente sin padding
- La alineación del struct es 1

**Optimizado:**
- Los campos se reordenan por alineación descendente
- Minimiza el padding total manteniendo los requisitos de alineación

#### Unions

**Sin empaquetar:**
- El tamaño es el máximo de sus variantes
- Se redondea a múltiplo de la alineación máxima

**Empaquetado:**
- El tamaño es exactamente el de la variante más grande
- Sin padding final

**Optimizado:**
- Para unions no aplica reordenamiento (mismo resultado que sin empaquetar)

### Arquitectura del Código

El proyecto utiliza herencia y polimorfismo para representar tipos:

```
DataType (abstracta)
├── AtomicType
├── StructType
└── UnionType
```

- **TypeManager**: Mantiene un registro de todos los tipos definidos
- **CommandParser**: Parsea y valida los comandos del usuario
- **MemoryCalculator**: Implementa las tres estrategias de cálculo

## Pruebas Unitarias

El proyecto incluye una suite completa de pruebas con Google Test en el directorio `tests/`:

- **AtomicTypeTest.cpp**: Tests para tipos atómicos
- **StructTypeTest.cpp**: Tests para structs, incluyendo padding y optimización
- **UnionTypeTest.cpp**: Tests para unions
- **TypeManagerTest.cpp**: Tests para el gestor de tipos
- **MemoryCalculatorTest.cpp**: Tests para las estrategias de cálculo


#### Ejecutar todas las pruebas con el ejecutable

Desde el directorio build:
```bash
./test_type_manager
```

#### Ejecutar pruebas con CTest

```bash
cd build
ctest
```

## Problema 1: Cálculo de Direcciones

La solución al Problema 1 se encuentra en el archivo `PROBLEMA_1_SOLUCION.md`.
