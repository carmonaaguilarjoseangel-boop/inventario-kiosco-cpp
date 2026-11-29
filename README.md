# Control de Stock para Kiosco

Sistema de gestión de inventario por consola desarrollado en C++ como primer hito de aprendizaje.

## Funcionalidades
- Carga de productos con validación de datos.
- Visualización de inventario en formato de tabla.
- Búsqueda de productos por nombre.
- Modificación de stock.
- Reporte de productos con stock bajo (reposición).
- Cálculo del valor total del inventario.

## Tecnologías
- C++ (compilado con clang++ y flags -Wall -Wextra -Wpedantic)

## Cómo compilar y ejecutar
```bash
clang++ -Wall -Wextra -Wpedantic -std=c++17 "src/Control de stock.cpp" -o "build/control_stock"
./build/control_stock
