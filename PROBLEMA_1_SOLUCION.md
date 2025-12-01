# Problema 1: Cálculo de Direcciones de Memoria

## Datos del Problema

- **Carné**: Últimos 3 dígitos: **6**, **0**, **5**
- **X = 6**
- **Y = 0**
- **Z = 5**
- **Dirección base de M**: 0
- **Tamaño del tipo T**: 4 bytes

## Paso 1: Cálculo de Límites e Índices

### Límites inferiores (L) y superiores (U):

```
L1 = mín(X, Y) = mín(6, 0) = 0
U1 = máx(X, Y) + 1 = máx(6, 0) + 1 = 6 + 1 = 7

L2 = mín(X, Z) = mín(6, 5) = 5
U2 = máx(X, Z) + 1 = máx(6, 5) + 1 = 6 + 1 = 7

L3 = mín(Y, Z) = mín(0, 5) = 0
U3 = máx(Y, Z) + 1 = máx(0, 5) + 1 = 5 + 1 = 6
```

### Índices a acceder:

```
I = ⌊(L1 + U1) / 2⌋ = ⌊(0 + 7) / 2⌋ = ⌊3.5⌋ = 3

J = ⌊(L2 + U2) / 2⌋ = ⌊(5 + 7) / 2⌋ = ⌊6⌋ = 6

K = ⌊(L3 + U3) / 2⌋ = ⌊(0 + 6) / 2⌋ = ⌊3⌋ = 3
```

## Paso 2: Declaración del Array

```
M : array [0..7] of array [5..7] of array [0..6] of T
```

### Dimensiones del array:

- **Primera dimensión**: índices de 0 a 7 → **8 elementos**
- **Segunda dimensión**: índices de 5 a 7 → **3 elementos**
- **Tercera dimensión**: índices de 0 a 6 → **7 elementos**

**Total de elementos**: 8 × 3 × 7 = 168 elementos

## Paso 3: Cálculo de Dirección en Row-Major

### Fórmula General (Row-Major):

En row-major, los índices más a la derecha varían más rápido. Para un array tridimensional:

```
addr = base + ((i - L1) × N2 × N3 + (j - L2) × N3 + (k - L3)) × sizeof(T)
```

Donde:
- N2 = U2 - L2 + 1 = 7 - 5 + 1 = 3
- N3 = U3 - L3 + 1 = 6 - 0 + 1 = 7

### Aplicando la fórmula para M[3][6][3]:

```
addr = 0 + ((3 - 0) × 3 × 7 + (6 - 5) × 7 + (3 - 0)) × 4

addr = 0 + (3 × 3 × 7 + 1 × 7 + 3) × 4

addr = 0 + (63 + 7 + 3) × 4

addr = 0 + 73 × 4

addr = 292 bytes
```

### **Respuesta (a): La dirección de M[3][6][3] en row-major es 292 bytes**

## Paso 4: Cálculo de Dirección en Column-Major

### Fórmula General (Column-Major):

En column-major, los índices más a la izquierda varían más rápido:

```
addr = base + ((k - L3) × N1 × N2 + (j - L2) × N1 + (i - L1)) × sizeof(T)
```

Donde:
- N1 = U1 - L1 + 1 = 7 - 0 + 1 = 8
- N2 = U2 - L2 + 1 = 7 - 5 + 1 = 3

### Aplicando la fórmula para M[3][6][3]:

```
addr = 0 + ((3 - 0) × 8 × 3 + (6 - 5) × 8 + (3 - 0)) × 4

addr = 0 + (3 × 8 × 3 + 1 × 8 + 3) × 4

addr = 0 + (72 + 8 + 3) × 4

addr = 0 + 83 × 4

addr = 332 bytes
```

### **Respuesta (b): La dirección de M[3][6][3] en column-major es 332 bytes**

## Resumen de Respuestas

| Esquema de Almacenamiento | Dirección de M[I][J][K] = M[3][6][3] |
|---------------------------|---------------------------------------|
| **Row-Major**             | **292 bytes**                         |
| **Column-Major**          | **332 bytes**                         |

## Verificación

### Verificación Row-Major:

- Offset en la primera dimensión (i=3): `3 × (3 × 7) = 63` elementos
- Offset en la segunda dimensión (j=6): `1 × 7 = 7` elementos
- Offset en la tercera dimensión (k=3): `3` elementos
- **Total**: 63 + 7 + 3 = **73 elementos** = 73 × 4 = **292 bytes** 

### Verificación Column-Major:

- Offset en la tercera dimensión (k=3): `3 × (8 × 3) = 72` elementos
- Offset en la segunda dimensión (j=6): `1 × 8 = 8` elementos
- Offset en la primera dimensión (i=3): `3` elementos
- **Total**: 72 + 8 + 3 = **83 elementos** = 83 × 4 = **332 bytes** 
