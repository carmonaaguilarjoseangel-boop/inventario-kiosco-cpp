#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>

struct Producto {
    std::string nombre;
    int cantidad;
    int precio;
};

int buscarProducto(const std::vector<Producto> &inventario,const std::string &buscado);// para que sepa que existe

// registrar el producto con la structura
void cargarProductoPorTeclado(std::vector<Producto> &inventario) {

    Producto p;
    std::cout << "Nombre del producto: ";
    std::getline(std::cin, p.nombre);
     // bucle para poner el nombre si no tiene nada o es muy largo
    while(p.nombre.empty() || p.nombre.size() > 50) {
        std::cout << "Error: nombre vacio o demasiado largo, intente de nuevo: ";
        std::getline(std::cin, p.nombre);
    }
    //bucle para evitar numeros grandes y numeros negativos
    while(true) {
        std::cout << "Cantidad del producto: ";
        if(std::cin >> p.cantidad) {
            if(p.cantidad >= 0 && p.cantidad <= 1000) {
                break;
            } else {
                std::cout << "Error: fuera de rango\n";
            }
        } else {
            std::cin.clear();
            std::cin.ignore(1000, '\n');

            std::cout << "Error: no es un numero\n";
        }
    }

    while(true) {
        std::cout << "Precio del producto: ";
        if(std::cin >> p.precio) {

            if(p.precio >= 0 && p.precio <= 100000) {
                break;
            } else {
                std::cout << "Error: fuera de rango\n";
            }
        } else {
            std::cin.clear();
            std::cin.ignore(1000, '\n');

            std::cout<< "Error: no es un numero\n";
        }
    }
    std::cin.ignore();
    if(buscarProducto(inventario,p.nombre) != -1) {
        std::cout << "Error: ya existe este producto\n";
        return; // cierra el proceso si ya existe, para que el usuario busque los producto que puso
    } else {
        inventario.push_back(p);
    }
}

//mostrar el producto en orden
void mostrarProducto(const Producto &p) {
    std::cout << std::left << std::setw(10) << p.nombre << " |";

    //comprobante si tiene stock o no
    if(p.cantidad == 0) {
        std::cout << std::left << std::setw(12) << "sin stock" << " |";
    }else {
        std::cout << std::right << std::setw(10) << p.cantidad << "   |";
    }

    std::cout << std::right <<std::setw(10) << p.precio << " |\n";


}

//Rrcorrer el vector para mostrar los productos registrados
void mostrarTodo(std::vector<Producto> const &p) {
    if(p.empty()) {
        std::cout << "No hay producto registrado\n";
        return;
    }

    std::cout << "Nombre     |Stock        |Precio     |\n";
    std::cout << "-----------+-------------+-----------+\n";

    for(size_t i = 0; i < p.size(); i++) {
        mostrarProducto(p[i]);
    }
}

int buscarProducto(const std::vector<Producto> &inventario, const std::string &buscado) {
    for(size_t i = 0; i < inventario.size(); i++) {
        if(inventario[i].nombre == buscado) {
            return i;
        }
    }
    return -1;
}

// TODO: solo suma por ahora. La resta requiere validar stock negativo antes de asignar.
void modificarStock(std::vector<Producto> &inventario) {
    if(inventario.empty()) {
        std::cout << "No hay ningun producto registrado para modificar\n";
        return;
    }

    std::string nombreBuscado2;
    int inve2 = -1;

    std::string salir = "salir";
    while(true) {
        std::cout << "Ingrese el nombre del producto(o escriba salir): ";
        std::getline(std::cin, nombreBuscado2);

        if(nombreBuscado2 == salir) {
            return;
        }

        inve2 = buscarProducto(inventario, nombreBuscado2);

        if(inve2 != -1) {
            break;
        } else {
            std::cout << "Error: producto no existente, vuelva a intentar.\n";
        }
    }
    mostrarProducto(inventario[inve2]);


    int renovar = 0;

    while(true) {
        std::cout << "Cuanto desea renovar: ";

        if(std::cin >> renovar) {
            if(renovar >= 0 && renovar <= 10000) {
                inventario[inve2].cantidad += renovar;
                std::cout << "se sumo correctamente\n";
                break;
            } else {
                std::cout << "Error: fuera del rango (0 a 10000)\n";
            }
        } else {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Error: no se aceptan letras\n";
        }
    }
    std::cin.ignore();
}

void reporteReposicion(std::vector<Producto> const &p) {
    if(p.empty()) {
        std::cout << "No hay producto registrado\n";
        return;
    }
    int contador = 0;

    for(size_t i = 0; i < p.size(); i++) {
        if(p[i].cantidad <= 5) {
            contador++;
            //menos de 5
            std::cout << "El producto " << p[i].nombre << " Tiene en stock: " << p[i].cantidad << "\n";
        }
    }
    std::cout << "Hay " << contador << " para reponer\n";
}

void valorTotalDeInventario(std::vector<Producto> const &p) {
    if(p.empty()){
        std::cout << "No hay producto registrado\n";
        return;
    }

    int unidadesTotales = 0;
    long long valorTotal = 0;

    for(size_t i = 0; i < p.size(); i++) {
        unidadesTotales += p[i].cantidad;
        valorTotal += p[i].cantidad * p[i].precio;

    }

    std::cout << "Valor total de mercado: " << valorTotal << "\n";
    std::cout << "Todo los productos totales: " << unidadesTotales << "\n";
}

void guardarInventario(std::vector<Producto> const &inventario, const std::string &ruta) {
    std::ofstream archivo(ruta);

    if(archivo.is_open()) {
        for(size_t i = 0; i < inventario.size(); i++) {
            archivo << inventario[i].nombre << ";" << inventario[i].cantidad << ";" << inventario[i].precio << "\n";
        }
    }
    archivo.close();
}

void cargarInventario(std::vector<Producto> &inventario, const std::string &ruta) {
    std::ifstream archivo(ruta);

    if(!archivo.is_open()) {
        return;
    }
        Producto p;
        while(std::getline(archivo, p.nombre, ';')) {
        archivo >> p.cantidad;
        archivo.ignore();
        archivo >> p.precio;
        archivo.ignore();

        inventario.push_back(p);
    }

    archivo.close();
}

void mostrarMenu(std::vector<Producto> &inventario) {
    int opcion;

    do{
        std::cout << "-----Menu------\n";
        std::cout << "1. Cargar Producto\n";
        std::cout << "2. Mostrar Todo\n";
        std::cout << "3. Buscar Producto\n";
        std::cout << "4. Modificar stock\n";
        std::cout << "5. Reporte de los productos\n";
        std::cout << "6. Valor de comercio\n";
        std::cout << "7. Salir\n";
        std::cin >> opcion;
        std::cin.ignore();

        switch(opcion) {
            case 1:
                cargarProductoPorTeclado(inventario);
                break;
            case 2:
                mostrarTodo(inventario);
                break;
            case 3: { // para declarar variables que se usaran en un solo caso
                std::string nombreBuscado;

                std::cout << "Nombre: ";
                std::getline(std::cin, nombreBuscado);

                int inve = buscarProducto(inventario, nombreBuscado);

                // Si busca y no existe, aviso. Si existe, imprimo el producto.
                if(inve == -1) {
                    std::cout << "Producto inexistente vuelva a intentar \n";
                } else {
                    // inve != -1 → índice válido, seguro acceder al vector.
                    mostrarProducto(inventario[inve]);
                }
            }
                break;
            case 4:
                    modificarStock(inventario);
                break;
            case 5:
                    reporteReposicion(inventario);
                break;
            case 6:
                    valorTotalDeInventario(inventario);
                break;
            case 7:
                guardarInventario(inventario, "inventario.txt");
                std::cout << "Saliendo del sistema\n";
                break;
            default:
                std::cout << "Opcion no valida\n";
        }
    }while(opcion != 7);
}
int main() {
    std::vector<Producto> inventario;

    cargarInventario(inventario, "inventario.txt");
    mostrarMenu(inventario);
    return 0;
}
