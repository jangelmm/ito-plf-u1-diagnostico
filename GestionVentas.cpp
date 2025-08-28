/*
Desarrolla un sistema de gestión de ventas que permita realizar las siguientes operaciones
- Registro de nuevos productos (nombre, descripción, precio y cantidad en almacen).
- Registro de venta (id, productos, total)
- Consulta de ventas (todas las ventas)
- Consulta de productos lista de productos con cantidad.

Nota: Al vender reducir el stosk en un almacen.
Nota: Usar programación estructurada.
*/

#include<iostream>
#include<vector>
using namespace std;

//Estructuras
struct Producto {
    int id;
    char nombre[30];
    char descripcion[100];
    float precio;
    int cantidad;
};

struct Venta {
    int id;
    vector<Producto> lista_compras;
    float total;
};

//Variables globales

vector<Producto> lista_productos;
vector<Venta> lista_ventas;

//Prototipos de Función

void registrarNuevoProducto();
void registrarNuevaVenta();
void consultarVentas();
void consultarProductos();
void imprimirProductosLinea(vector<Producto>);

//Función principal
int main(){
    int opcion;

    do{
        cout << ".......................................................\n";
        cout << "\t.:MENU:. Sistema Gestion de Ventas" << endl;
        cout << "1. Registro de Nuevo Producto " << endl;
        cout << "2. Registro de Nueva Venta" << endl;
        cout << "3. Consulta de Todas las Ventas " << endl;
        cout << "4. Consulta de todos los productos " << endl;
        cout << "5. Salir" << endl;
        cout << "Digite una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: registrarNuevoProducto(); break;
            case 2: registrarNuevaVenta(); break;
            case 3: consultarVentas(); break;
            case 4: consultarProductos(); break;
            case 5: break;
            default: cout << "ERROR, Intente una opcion valida" << endl;
        }
    }while(opcion != 5);

    return 0;
}

//Funciones
void registrarNuevoProducto(){
    char nombre[30];
    char descripcion[100];
    float precio;
    int cantidad;

    Producto nuevo_producto;

    cout << "\t.......................................................\n";
    cin.ignore();
    nuevo_producto.id = lista_productos.size() + 1;
    cout << "\tNombre: "; cin.getline(nuevo_producto.nombre, 30);
    cout << "\tDescripcion: "; cin.getline(nuevo_producto.descripcion, 100);
    cout << "\tPrecio: "; cin >> nuevo_producto.precio;
    cout << "\tcantidad: "; cin >> nuevo_producto.cantidad;
    
    lista_productos.push_back(nuevo_producto);
}

void registrarNuevaVenta(){
    int id;
    vector<Producto> productos_venta;
    float total = 0;

    int id_aux_producto;
    Venta nueva_venta;

    id = lista_ventas.size() + 1;

    cout << "\t.......................................................\n";
    do{
        cout << "\tDigite el ID del producto o para salir presione 0: ";
        cin >> id_aux_producto;

        if (id_aux_producto != 0){ 
            lista_productos[id_aux_producto - 1].cantidad -= 1;
            productos_venta.push_back(lista_productos[id_aux_producto - 1]);
            total += lista_productos[id_aux_producto - 1].precio;
        }
        
    }while(id_aux_producto != 0);

    nueva_venta.id = id;
    nueva_venta.lista_compras = productos_venta;
    nueva_venta.total = total;

    lista_ventas.push_back(nueva_venta);
}
void consultarVentas(){
    cout << "\t.......................................................\n";
    for(auto v: lista_ventas){
        cout << "|" << v.id << "\t|" << v.total << "\t|"; imprimirProductosLinea(v.lista_compras);
        cout << endl;
    }
}
void consultarProductos(){
    cout << "\t.......................................................\n";
    for(auto p : lista_productos){
        cout << "|" << p.id << "\t|" << p.nombre << "\t|" << p.precio << "\t|" << p.cantidad << "\t|" << p.descripcion << "\t|" << endl;
    }
}

void imprimirProductosLinea(vector<Producto> v){
    for(auto p : v){
        cout << p.nombre <<", ";
    }
}