#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>
#include <cstdlib>
#include <iomanip>
using namespace std;

// CONSTANTES
const int MAX_PRODUCTOS = 100;
const int MAX_VENTAS = 500;
const int DIAS_MES[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

const char ARCHIVO_PRODUCTOS[] = "productos.dat";
const char ARCHIVO_VENTAS[] = "ventas.dat";

// ESTRUCTURAS
struct Producto{
    int codigo;
    char nombre[30];
    float precio;
    int stock;
    bool estado;
    int dia;
    int mes;
    int anio;
};

struct Venta{
    int codigoVenta;
    int codigoProducto;
    int cantidad;
    float total;
    int dia;
    int mes;
    int anio;
};

// FUNCIONES GENERALES
void pausa(){
    system("pause");
}

void mostrarMenu(){
    cout << "\n========== SISTEMA NEXSTOCK ==========" << endl;
    cout << "1. Registro de Ingreso (Producto)" << endl;
    cout << "2. Listar productos" << endl;
    cout << "3. Buscar producto" << endl;
    cout << "4. Modificar producto" << endl;
    cout << "5. Inhabilitar/Habilitar producto" << endl;
    cout << "6. Productos inhabilitados" << endl;
    cout << "7. Registrar venta" << endl;
    cout << "8. Listar ventas" << endl;
    cout << "9. Valor total del inventario" << endl;
    cout << "10. Productos con bajo stock" << endl;
    cout << "11. Ingresos totales por ventas" << endl;
    cout << "12. Producto mas vendido" << endl;
    cout << "13. Reponer stock" << endl;
    cout << "14. Ingresos por periodo" << endl;
    cout << "15. Ingresos por mes" << endl;
    cout << "16. Reporte de articulos vencidos" << endl;
    cout << "0. Salir" << endl;
    cout << "======================================" << endl;
    cout << "Seleccione una opcion: ";
}

//------------------------------------------------------------------------------------------------------------
// FUNCIONES DE ARCHIVOS
void cargarProductos(vector<Producto>& productos){
    ifstream archivo(ARCHIVO_PRODUCTOS, ios::binary);
    if (!archivo)
        return;
    Producto p;
    while (archivo.read((char*)&p, sizeof(Producto))){
        if (productos.size() < MAX_PRODUCTOS){
            if (p.estado)
                p.estado = true;
            else
                p.estado = false;
            productos.push_back(p);
        }
    }
    archivo.close();
}

bool guardarProductos(vector<Producto>& productos){
    ofstream archivo(ARCHIVO_PRODUCTOS, ios::binary | ios::trunc);
    if (!archivo) {
        cout << "No se pudo guardar el archivo de productos." << endl;
        return false;
    }
    for (int i = 0; i < (int)productos.size(); i++)
        archivo.write((char*)&productos[i], sizeof(Producto));
    bool guardado = true;
    if (!archivo)
        guardado = false;
    archivo.close();
    return guardado;
}

void cargarVentas(vector<Venta>& ventas){
    ifstream archivo(ARCHIVO_VENTAS, ios::binary);
    if (!archivo)
        return;
    Venta v;
    while (archivo.read((char*)&v, sizeof(Venta))){
        if (ventas.size() < MAX_VENTAS)
            ventas.push_back(v);
    }
    archivo.close();
}

bool guardarVentas(vector<Venta>& ventas){
    ofstream archivo(ARCHIVO_VENTAS, ios::binary | ios::trunc);
    if (!archivo) {
        cout << "No se pudo guardar el archivo de ventas." << endl;
        return false;
    }
    for (int i = 0; i < (int)ventas.size(); i++)
        archivo.write((char*)&ventas[i], sizeof(Venta));
    bool guardado = true;
    if (!archivo)
        guardado = false;
    archivo.close();
    return guardado;
}
//------------------------------------------------------------------------------------------------------------


//------------------------------------------------------------------------------------------------------------
// FUNCIONES COMPARTIDAS 
int leerEntero(const char mensaje[], int minimo){
    int valor;
    char entrada[50];
    for(;;){
        cout << mensaje;
        cin >> setw(50) >> entrada;
        cin.ignore(1000, '\n');
        bool valido = entrada[0] != '\0';
        valor = 0;
        for (int i = 0; entrada[i] != '\0'; i++){
            if (entrada[i] < '0' || entrada[i] > '9'){
                valido = false;
                break;
            }
            int digito = entrada[i] - '0';
            if (valor > (2147483647 - digito) / 10){
                valido = false;
                break;
            }
            valor = valor * 10 + digito;
        }
        if (valido && valor >= minimo)
            break;
        else
            cout << "Ingrese un numero entero valido mayor o igual a " << minimo << "." << endl;
    }
    return valor;
}

float leerReal(const char mensaje[]){
    float valor;
    char entrada[50];
    for (;;) {
        cout << mensaje;
        cin >> setw(50) >> entrada;
        cin.ignore(1000, '\n');
        bool valido = entrada[0] != '\0';
        int puntos = 0;
        for (int i = 0; entrada[i] != '\0'; i++){
            if (entrada[i] == '.' || entrada[i] == ','){
                puntos++;
                if (puntos > 1 || i == 0 || entrada[i + 1] == '\0')
                    valido = false;
            }
            else if (entrada[i] < '0' || entrada[i] > '9')
                valido = false;
        }
        for (int i = 0; entrada[i] != '\0'; i++)
            if (entrada[i] == ',')
                entrada[i] = '.';
        valor = 0;
        if (valido){
            double numero = 0;
            double divisor = 1;
            bool decimales = false;
            for (int i = 0; entrada[i] != '\0'; i++){
                if (entrada[i] == '.')
                    decimales = true;
                else if (decimales){
                    divisor = divisor * 10;
                    numero = numero + (entrada[i] - '0') / divisor;
                }
                else
                    numero = numero * 10 + (entrada[i] - '0');
            }
            valor = (float)numero;
        }
        if (valido && valor > 0)
            break;
        else
            cout << "Ingrese un numero valido mayor a cero." << endl;
    }
    return valor;
}

void leerTexto(const char mensaje[], char destino[], int tam){
    char entrada[1000];
    for (;;) {
        cout << mensaje;
        cin >> ws;
        cin.getline(entrada, 1000);
        int i = 0;
        while (entrada[i] != '\0' && i < tam - 1){
            destino[i] = entrada[i];
            i++;
        }
        destino[i] = '\0';
        if (destino[0] != '\0')
            break;
        else
            cout << "El texto no puede estar vacio." << endl;
    }
}

bool confirmarAccion(const char pregunta[]){
    char respuesta;
    for(;;){
        cout << pregunta << " (s/n): ";
        cin >> respuesta;
        cin.ignore(1000, '\n');
        if (respuesta == 's' || respuesta == 'S' || respuesta == 'n' || respuesta == 'N')
            break;
        else
            cout << "Respuesta no valida." << endl;
    }
    return respuesta == 's' || respuesta == 'S';
}

int buscarProducto(vector<Producto>& productos, int codigo){
    for (int i = 0; i < (int)productos.size(); i++){
        if (productos[i].codigo == codigo)
            return i;
    }
    return -1;
}

bool existeCodigo(vector<Producto>& productos, int codigo){
    int p = buscarProducto(productos, codigo);
    return p != -1;
}

void mostrarProducto(const Producto& p){
    cout << "Codigo: " << p.codigo << endl;
    cout << "Nombre: " << p.nombre << endl;
    cout << "Precio: Bs. " << p.precio << endl;
    cout << "Stock: " << p.stock << endl;
    cout << "Vence: " << p.dia << "/" << p.mes << "/" << p.anio << endl;
}

bool productoDesactivado(vector<Producto>& productos, int codigo){
    int pos = buscarProducto(productos, codigo);
    if (pos == -1 || productos[pos].estado)
        return false;
    cout << "PRODUCTO DESACTIVADO. Activelo en la opcion 5." << endl;
    return true;
}

int fechaComoNumero(int dia, int mes, int anio) {
    return anio * 10000 + mes * 100 + dia;
}
//------------------------------------------------------------------------------------------------------------

//------------------------------------------------------------------------------------------------------------
// FUNCIONES DE STOCK
void actualizarStock(Producto& p, int variacion) {
    p.stock += variacion;
}

void ingresarReposicion(vector<Producto>& productos, int& codigo, int& unidades) {
    cout << "\n===== REPONER STOCK =====" << endl;
    codigo = leerEntero("Codigo del producto: ", 1);
    if (!existeCodigo(productos, codigo)) {
        cout << "Producto no encontrado." << endl;
        unidades = 0;
        return;
    }
    if (productoDesactivado(productos, codigo)) {
        unidades = 0;
        return;
    }
    unidades = leerEntero("Unidades recibidas: ", 1);
}

void reponerStock(vector<Producto>& productos, int codigo, int unidades) {
    int pos = buscarProducto(productos, codigo);
    if (pos == -1) {
        cout << "Producto no encontrado." << endl;
        return;
    }
    actualizarStock(productos[pos], unidades);
    cout << "Stock actualizado. Nuevo stock: " << productos[pos].stock << " uds." << endl;
}
//------------------------------------------------------------------------------------------------------------

//------------------------------------------------------------------------------------------------------------
// FUNCIONES DE VENTAS 
int generarCodigoVenta(vector<Venta>& ventas) {
    if (ventas.empty())
        return 1;
    return ventas.back().codigoVenta + 1;
}

bool hayStock(vector<Producto>& productos, int codigo, int cantidad){
    int pos = buscarProducto(productos, codigo);
    if (pos == -1)
        return false;
    return productos[pos].stock >= cantidad;
}

float calcularTotalVenta(vector<Producto>& productos, int codigo, int cantidad){
    int pos = buscarProducto(productos, codigo);
    if (pos == -1)
        return 0;
    return productos[pos].precio * cantidad;
}
//------------------------------------------------------------------------------------------------------------


//------------------------------------------------------------------------------------------------------------
// FUNCIONES DE FECHA
bool esBisiesto(int anio) {
    return (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
}

int diasDelMes(int mes, int anio) {
    if (mes == 2 && esBisiesto(anio))
        return 29;
    return DIAS_MES[mes - 1];
}

bool fechaValida(int dia, int mes, int anio) {
    if (anio < 2000 || mes < 1 || mes > 12)
        return false;
    int maxDias = diasDelMes(mes, anio);
    return dia >= 1 && dia <= maxDias;
}

void leerFecha(int& dia, int& mes, int& anio) {
    for(;;){
        dia = leerEntero("  Dia: ", 1);
        mes = leerEntero("  Mes: ", 1);
        anio = leerEntero("  Anio: ", 2000);
        if (fechaValida(dia, mes, anio))
            break;
        cout << "Fecha inexistente en el calendario. Intente nuevamente." << endl;
    }
}
//------------------------------------------------------------------------------------------------------------

// OPCION 1: REGISTRAR PRODUCTO
Producto ingresarProducto(vector<Producto>& productos) {
    Producto p;
    cout << "\n===== REGISTRAR PRODUCTO =====" << endl;
    for (;;) {
        p.codigo = leerEntero("Codigo: ", 1);
        if (!existeCodigo(productos, p.codigo))
            break;
        cout << "Ese codigo ya esta registrado." << endl;
    }
    leerTexto("Nombre: ", p.nombre, 30);
    p.precio = leerReal("Precio en Bs: ");
    p.stock = leerEntero("Stock inicial: ", 0);
    cout << "Fecha de vencimiento:" << endl;
    leerFecha(p.dia, p.mes, p.anio);
    p.estado = true;
    return p;
}

void agregarProducto(vector<Producto>& productos, const Producto& p) {
    if (productos.size() >= MAX_PRODUCTOS) {
        cout << "Se alcanzo el maximo de productos." << endl; return;
    }
    productos.push_back(p);
    cout << "Producto registrado correctamente." << endl;
}

// OPCION 2: LISTAR PRODUCTOS
void mostrarProductos(vector<Producto>& productos) {
    int activos = 0;
    for (int i = 0; i < (int)productos.size(); i++)
        if (productos[i].estado)
            activos++;
    cout << "\n============================= LISTADO DE PRODUCTOS (" << activos << ") =============================" << endl;
    if (activos == 0) {cout << "No hay productos activos." << endl; return;}
    cout << "CODIGO\t | NOMBRE\t | PRECIO\t | STOCK\t | TOTAL\t | VENCE" << "\n";
    cout << "------------------------------------------------------------------------------------" << endl;
    for (int i = 0; i < (int)productos.size(); i++) {
        if (!productos[i].estado)
            continue;
        cout << productos[i].codigo << " \t| " << productos[i].nombre << " \t| Bs. "<< productos[i].precio << " \t| " << productos[i].stock << " uds." << " \t|Bs. " << productos[i].precio * productos[i].stock << " \t| " << productos[i].dia << "/" << productos[i].mes << "/" << productos[i].anio << endl;
    }
    cout << "------------------------------------------------------------------------------------" << endl;
}

// OPCION 3: BUSCAR PRODUCTO
void consultarProducto(vector<Producto>& productos, int codigo){
    int pos = buscarProducto(productos, codigo);
    if (pos == -1)
        cout << "Producto no encontrado." << endl;
    else {
        mostrarProducto(productos[pos]);
        productoDesactivado(productos, codigo);
    }
}

// OPCION 4: MODIFICAR PRODUCTO
bool ingresarModificacion(vector<Producto>& productos, int& codigo) {
    cout << "\n===== MODIFICAR PRODUCTO =====" << endl;
    codigo = leerEntero("Codigo del producto: ", 1);
    if (!existeCodigo(productos, codigo)) {
        cout << "Producto no encontrado." << endl;
        return false;
    }
    return !productoDesactivado(productos, codigo);
}

void modificarProducto(vector<Producto>& productos, int codigo) {
    int pos = buscarProducto(productos, codigo);
    if (pos == -1) {
        cout << "Producto no encontrado." << endl;
        return;
    }
    int opcion;
    for (;;) {
		cout << "\n----- Que desea modificar? -----" << endl;
        mostrarProducto(productos[pos]);
        cout << "--------------------------------" << endl;
        cout << "1. Nombre" << endl;
        cout << "2. Precio" << endl;
        cout << "3. Stock" << endl;
        cout << "4. Fecha de vencimiento" << endl;
        cout << "0. Terminar" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 0);
        if (opcion == 0)
            break;
        system("cls");
		switch (opcion) {
            case 1: {
                char nombre[30];
                leerTexto("Nuevo nombre: ", nombre, 30);
                if (confirmarAccion("Esta seguro de modificar el nombre?")) {
                    strcpy(productos[pos].nombre, nombre);
                    cout << "Nombre modificado correctamente." << endl;
                }
                break;
            }
            case 2: {
                float precio = leerReal("Nuevo precio en Bs: ");
                if (confirmarAccion("Esta seguro de modificar el precio?")) {
                    productos[pos].precio = precio;
                    cout << "Precio modificado correctamente." << endl;
                }
                break;
            }
            case 3: {
                int stock = leerEntero("Nuevo stock: ", 0);
                if (confirmarAccion("Esta seguro de modificar el stock?")) {
                    productos[pos].stock = stock;
                    cout << "Stock modificado correctamente." << endl;
                }
                break;
            }
            case 4: {
                int dia, mes, anio;
                cout << "Nueva fecha de vencimiento:" << endl;
                leerFecha(dia, mes, anio);
                if (confirmarAccion("Esta seguro de modificar la fecha?")) {
                    productos[pos].dia = dia;
                    productos[pos].mes = mes;
                    productos[pos].anio = anio;
                    cout << "Fecha modificada correctamente." << endl;
                }
                break;
            }
            default:
                cout << "Opcion incorrecta." << endl;
                break;
        }
    }
    cout << "Modificacion finalizada." << endl;
}

// OPCION 5: INHABILITAR / HABILITAR PRODUCTO
void ingresarInhabilitacion(vector<Producto>& productos, int& codigo, bool& confirmado) {
    cout << "\n===== INHABILITAR / HABILITAR PRODUCTO =====" << endl;
    codigo = leerEntero("Codigo del producto: ", 1);
    int pos = buscarProducto(productos, codigo);
    if (pos == -1) {
        confirmado = false;
        return;
    }
    if (productos[pos].estado)
        confirmado = confirmarAccion("El producto esta activo. Desea inhabilitarlo?");
    else
        confirmado = confirmarAccion("El producto esta inhabilitado. Desea habilitarlo?");
}

void cambiarEstadoProducto(vector<Producto>& productos, int codigo, bool confirmado) {
    int pos = buscarProducto(productos, codigo);
    if (pos == -1) {
        cout << "Producto no encontrado." << endl; return;
    }
    if (!confirmado) {
        cout << "Se cancelo la operacion." << endl; return;
    }
    productos[pos].estado = !productos[pos].estado;
    if (productos[pos].estado)
        cout << "Producto habilitado correctamente." << endl;
    else
        cout << "Producto inhabilitado correctamente. Ya no se mostrara en el listado." << endl;
}

// OPCION 6: REGISTRAR VENTAS
void ingresarVenta(vector<Producto>& productos, int& codigo, int& cantidad, int& dia, int& mes, int& anio){
    cout << "\n===== REGISTRAR VENTA =====" << endl;
    codigo = leerEntero("Codigo del producto: ", 1);
    if (!existeCodigo(productos, codigo)) {
        cout << "Producto no encontrado." << endl;
        cantidad = 0;
        return;
    }
    if (productoDesactivado(productos, codigo)) {
        cantidad = 0;
        return;
    }
    cantidad = leerEntero("Cantidad: ", 1);
    cout << "Fecha de la venta:" << endl;
    leerFecha(dia, mes, anio);
}
void registrarVenta(vector<Producto>& productos, vector<Venta>& ventas, int codigo, int cantidad, int dia, int mes, int anio){
    int pos = buscarProducto(productos, codigo);
    if (pos == -1){
        cout << "Producto no encontrado." << endl; return;}
    if (cantidad <= 0){
        cout << "La cantidad debe ser mayor a cero." << endl; return;}
    if (ventas.size() >= MAX_VENTAS){
        cout << "Se alcanzo el maximo de ventas." << endl; return;}
    if (!hayStock(productos, codigo, cantidad)){
        cout << "Stock insuficiente. Disponible: " << productos[pos].stock << " Uds." << endl; return;}
    Venta v;
    v.codigoVenta = generarCodigoVenta(ventas);
    v.codigoProducto = codigo;
    v.cantidad = cantidad;
    v.total = calcularTotalVenta(productos, codigo, cantidad);
    v.dia = dia;
    v.mes = mes;
    v.anio = anio;
    actualizarStock(productos[pos], -cantidad);
    ventas.push_back(v);
    cout << "Venta #" << v.codigoVenta<< " registrada. Total: Bs. " << v.total << endl;
}

// OPCION 7: LISTAR VENTAS
void mostrarVentas(vector<Venta>& ventas) {
    if (ventas.size() == 0) {
        cout << "No hay ventas registradas." << endl;
        return;
    }   
	cout << "\n======================== LISTADO DE VENTAS (NexTock) ========================\n";
    cout << "COD. VENTA | COD. PRODUCTO\t | CANTIDAD\t | TOTAL\t | FECHA" << "\n";
	cout << "-----------------------------------------------------------------------------\n";
    for (int i = 0; i < (int)ventas.size(); i++) {
        cout << ventas[i].codigoVenta << " \t| " << ventas[i].codigoProducto << " \t\t\t| " << ventas[i].cantidad << " \t\t| Bs. " << ventas[i].total << " \t| " << ventas[i].dia << "/" << ventas[i].mes << "/" << ventas[i].anio << endl;
    }
    cout << "-----------------------------------------------------------------------------\n";
}

// OPCION 8: VALOR TOTAL DEL INVENTARIO 
float calcularValorInventario(vector<Producto>& productos) {
    float total = 0;
    for (int i = 0; i < (int)productos.size(); i++)
        total += productos[i].precio * productos[i].stock;
    return total;
}
void mostrarValorInventario(vector<Producto>& productos) {
    cout << "\n===== VALOR TOTAL DEL INVENTARIO =====" << endl;
    cout << "Valor total: Bs. " << calcularValorInventario(productos) << endl;
}

// OPCION 9: PRODUCTOS CON BAJO STOCK
void mostrarStockBajo(vector<Producto>& productos, int limite) {
    int contador = 0;
    cout << "\n===================== PRODUCTOS CON STOCK BAJO =====================\n";
    cout << "CODIGO\t | NOMBRE\t | PRECIO\t | STOCK\t | TOTAL" << "\n";
    cout << "--------------------------------------------------------------------" << endl;
    for (int i = 0; i < (int)productos.size(); i++) {
        if (productos[i].stock <= limite){
        	cout << productos[i].codigo << " \t| " << productos[i].nombre << " \t| Bs. "<< productos[i].precio << " \t| " << productos[i].stock << " uds." << " \t|Bs. " << productos[i].precio * productos[i].stock << endl;
			contador++;
			    
		} 
    }
    cout << "--------------------------------------------------------------------" << endl; 
    cout << "CANTIDAD DE PRODUCTOS: " << contador << "\n" << endl;
    if (contador == 0)
        cout << "No hay productos con stock igual o menor al limite." << endl;
}

// OPCION 10: INGRESOS TOTALES
float calcularIngresosTotales(vector<Venta>& ventas) {
    float total = 0;
    for (int i = 0; i < (int)ventas.size(); i++)
        total += ventas[i].total;
    return total;
}
void mostrarIngresosTotales(vector<Venta>& ventas) {
    cout << "\n===== INGRESOS TOTALES POR VENTAS =====" << endl;
    cout << "Monto total: Bs. " << calcularIngresosTotales(ventas) << endl;
}

// OPCION 11: PRODUCTO MAS VENDIDO
int calcularUnidadesVendidas(vector<Venta>& ventas, int codigo) {
    int total = 0;
    for (int i = 0; i < (int)ventas.size(); i++){
        if (ventas[i].codigoProducto == codigo)
            total += ventas[i].cantidad;
    }
    return total;
}

int buscarMasVendido(vector<Producto>& productos, vector<Venta>& ventas) {
    int mejor = -1;
    int maximo = 0;
    for (int i = 0; i < (int)productos.size(); i++) {
        int unidades = calcularUnidadesVendidas(ventas, productos[i].codigo);
        if (unidades > maximo) {
            maximo = unidades;
            mejor = productos[i].codigo;
        }
    }
    return mejor;
}

void mostrarMasVendido(vector<Producto>& productos, vector<Venta>& ventas) {
    int codigo = buscarMasVendido(productos, ventas);
    if (codigo == -1) {
        cout << "Todavia no hay productos vendidos." << endl;
        return;
    }
    int pos = buscarProducto(productos, codigo);
    cout << "\n===== PRODUCTO MAS VENDIDO =====" << endl;
    cout << "--------------------------------\n";
    mostrarProducto(productos[pos]);
    cout << "Unidades vendidas: " << calcularUnidadesVendidas(ventas, codigo) << endl;
    cout << "--------------------------------\n" << endl;
}


// OPCION 13: INGRESOS POR PERIODO
float calcularIngresosPeriodo(vector<Venta>& ventas, int fechaInicial, int fechaFinal) {
    float total = 0;
    for (int i = 0; i < (int)ventas.size(); i++){
        int fecha = fechaComoNumero(ventas[i].dia, ventas[i].mes, ventas[i].anio);
        if (fecha >= fechaInicial && fecha <= fechaFinal)
            total += ventas[i].total;
    }
    return total;
}

void mostrarIngresosPeriodo(vector<Venta>& ventas, int fechaInicial, int fechaFinal) {
    if (fechaInicial > fechaFinal) {
        cout << "La fecha inicial no puede ser posterior a la fecha final." << endl;
        return;
    }
    cout << "Ingresos del periodo: Bs. " << calcularIngresosPeriodo(ventas, fechaInicial, fechaFinal) << endl;
}

// OPCION 14: INGRESOS POR MES
void calcularIngresosPorMes(vector<Venta>& ventas, int anio, float ingresos[12]) {
    for (int m = 0; m < 12; m++)
        ingresos[m] = 0;
    for (int i = 0; i < (int)ventas.size(); i++) {
        if (ventas[i].anio == anio) {
            int m = ventas[i].mes - 1;
            ingresos[m] += ventas[i].total;
        }
    }
}

void mostrarIngresosPorMes(vector<Venta>& ventas, int anio) {
    const char NOMBRES_MES[12][12] = {"Enero", "Febrero", "Marzo", "Abril", "Mayo", "Junio","Julio", "Agosto", "Septiembre", "Octubre", "Noviembre", "Diciembre"};
    float ingresos[12];
    float sumar = 0;
    calcularIngresosPorMes(ventas, anio, ingresos);
    cout << "\n===== INGRESOS POR MES (" << anio << ") =====";
    cout << "\n--------------------------------" << endl;
    cout << "MES | INGRESOS (Bs.)" << endl;
    cout << "_____________________\n";
    for (int m = 0; m < 12; m++){
        cout << NOMBRES_MES[m] << " | Bs. " << ingresos[m] << endl;
        sumar += ingresos[m];
	}
    cout << "_____________________\n";
    cout << "\nIngreso total de la gestion: " << sumar << endl;
	cout << "--------------------------------\n" << endl;
}


// OPCION 15: PRODUCTOS INHABILITADOS
void mostrarProductosInactivos(vector<Producto>& productos) {
    int inactivos = 0;
    for (int i = 0; i < (int)productos.size(); i++)
        if (!productos[i].estado)
            inactivos++;
    cout << "\n================== PRODUCTOS INHABILITADOS (" << inactivos << ") ==================" << endl;
    if (inactivos == 0) {cout << "No hay productos inhabilitados." << endl; return;}
    cout << "CODIGO\t | NOMBRE\t | PRECIO\t | STOCK\t | TOTAL" << "\n";
    cout << "--------------------------------------------------------------------" << endl;
    for (int i = 0; i < (int)productos.size(); i++) {
        if (productos[i].estado)
            continue;
        cout << productos[i].codigo << " \t| " << productos[i].nombre << " \t| Bs. "<< productos[i].precio << " \t| " << productos[i].stock << " uds." << " \t|Bs. " << productos[i].precio * productos[i].stock << endl;
    }
    cout << "--------------------------------------------------------------------" << endl;
}

// OPCION 16: REPORTE DE ARTICULOS VENCIDOS
void mostrarProductosVencidos(vector<Producto>& productos, int dia, int mes, int anio, int dias) {
    int hoy = fechaComoNumero(dia, mes, anio);
    int diaLimite = dia;
    int mesLimite = mes;
    int anioLimite = anio;
    for (int i = 0; i < dias; i++) {
        diaLimite++;
        if (diaLimite > diasDelMes(mesLimite, anioLimite)) {
            diaLimite = 1;
            mesLimite++;
            if (mesLimite > 12) {
                mesLimite = 1;
                anioLimite++;
            }
        }
    }
    int limite = fechaComoNumero(diaLimite, mesLimite, anioLimite);
    int vencidos = 0;
    int porVencer = 0;
    for (int i = 0; i < (int)productos.size(); i++) {
        if (!productos[i].estado)
            continue;
        int fecha = fechaComoNumero(productos[i].dia, productos[i].mes, productos[i].anio);
        if (fecha < hoy)
            vencidos++;
        else if (fecha <= limite)
            porVencer++;
    }
    cout << "\n" << dia << "/" << mes << "/" << anio << endl;
    cout << "Reporte de articulos vencidos" << endl;
    cout << "\n============================= PRODUCTOS VENCIDOS (" << vencidos << ") =============================" << endl;
    if (vencidos == 0)
        cout << "No hay productos vencidos." << endl;
    else {
        cout << "CODIGO\t | NOMBRE\t | PRECIO\t | STOCK\t | TOTAL\t | VENCIO" << "\n";
        cout << "------------------------------------------------------------------------------------" << endl;
        for (int i = 0; i < (int)productos.size(); i++) {
            if (!productos[i].estado)
                continue;
            int fecha = fechaComoNumero(productos[i].dia, productos[i].mes, productos[i].anio);
            if (fecha < hoy)
                cout << productos[i].codigo << " \t| " << productos[i].nombre << " \t| Bs. "<< productos[i].precio << " \t| " << productos[i].stock << " uds." << " \t|Bs. " << productos[i].precio * productos[i].stock << " \t| " << productos[i].dia << "/" << productos[i].mes << "/" << productos[i].anio << endl;
        }
        cout << "------------------------------------------------------------------------------------" << endl;
    }
    cout << "\n============================= PRODUCTOS POR VENCER (" << porVencer << ") =============================" << endl;
    if (porVencer == 0)
        cout << "No hay productos por vencer en los proximos " << dias << " dias." << endl;
    else {
        cout << "CODIGO\t | NOMBRE\t | PRECIO\t | STOCK\t | TOTAL\t | VENCE" << "\n";
        cout << "------------------------------------------------------------------------------------" << endl;
        for (int i = 0; i < (int)productos.size(); i++) {
            if (!productos[i].estado)
                continue;
            int fecha = fechaComoNumero(productos[i].dia, productos[i].mes, productos[i].anio);
            if (fecha >= hoy && fecha <= limite)
                cout << productos[i].codigo << " \t| " << productos[i].nombre << " \t| Bs. "<< productos[i].precio << " \t| " << productos[i].stock << " uds." << " \t|Bs. " << productos[i].precio * productos[i].stock << " \t| " << productos[i].dia << "/" << productos[i].mes << "/" << productos[i].anio << endl;
        }
        cout << "------------------------------------------------------------------------------------" << endl;
    }
}

// OPCION 0: GUARDAR Y SALIR
void guardarAutomaticamente(vector<Producto>& productos, vector<Venta>& ventas) {
    bool productosGuardados = guardarProductos(productos);
    bool ventasGuardadas = guardarVentas(ventas);
    if (!productosGuardados || !ventasGuardadas)
        cout << "Advertencia: no se pudieron guardar todos los cambios." << endl;
}

void guardarYSalir(vector<Producto>& productos, vector<Venta>& ventas) {
    bool productosGuardados = guardarProductos(productos);
    bool ventasGuardadas = guardarVentas(ventas);
    if (productosGuardados && ventasGuardadas)
        cout << "\nDatos guardados correctamente. Hasta luego." << endl;
    else
        cout << "\nNo se pudieron guardar todos los datos. Revise los archivos." << endl;
}

void MenuFinal(vector<Producto>& productos, vector<Venta>&ventas){
	int opcion;
    for (;;) {
        system("cls");
        mostrarMenu();
        opcion = leerEntero("", 0);
        system("cls");
        switch (opcion){
            case 1: { Producto p = ingresarProducto(productos);agregarProducto(productos, p);guardarAutomaticamente(productos, ventas);pausa();break;}
            case 2:mostrarProductos(productos);pausa();break;
            case 3: {int codigo = leerEntero("Codigo del producto: ", 1);consultarProducto(productos, codigo);pausa();break;}
            case 4: {int codigo;
                if (ingresarModificacion(productos, codigo))
                    modificarProducto(productos, codigo);
                guardarAutomaticamente(productos, ventas);pausa();break;}
            case 5: {int codigo;bool confirmado;ingresarInhabilitacion(productos, codigo, confirmado);cambiarEstadoProducto(productos, codigo, confirmado);guardarAutomaticamente(productos, ventas);pausa();break;}
            case 6: mostrarProductosInactivos(productos);pausa();break;
			case 7: {int codigo, cantidad, dia = 0, mes = 0, anio = 0;ingresarVenta(productos, codigo, cantidad, dia, mes, anio);
                if (cantidad > 0)
                    registrarVenta(productos, ventas, codigo, cantidad, dia, mes, anio);
                guardarAutomaticamente(productos, ventas);pausa();break;}
            case 8:mostrarVentas(ventas);pausa();break;
            case 9:mostrarValorInventario(productos);pausa();break;
            case 10: {int limite = leerEntero("Umbral de stock: ", 0);mostrarStockBajo(productos, limite);pausa();break;}
            case 11:mostrarIngresosTotales(ventas);pausa();break;
            case 12:mostrarMasVendido(productos, ventas);pausa();break;
            case 13: {int codigo, unidades;ingresarReposicion(productos, codigo, unidades);
                if (unidades > 0)
                    reponerStock(productos, codigo, unidades);
                guardarAutomaticamente(productos, ventas);pausa();break;}
            case 14: {int d1, m1, a1, d2, m2, a2; cout << "\nFecha inicial:" << endl;leerFecha(d1, m1, a1);cout << "\nFecha final:" << endl;leerFecha(d2, m2, a2);mostrarIngresosPeriodo(ventas,fechaComoNumero(d1, m1, a1),fechaComoNumero(d2, m2, a2));pausa();break;}
            case 15: {int anio = leerEntero("Anio: ", 2000); mostrarIngresosPorMes(ventas, anio);pausa();break;}
            case 16: {int dia, mes, anio; cout << "\nFecha de hoy:" << endl;leerFecha(dia, mes, anio);mostrarProductosVencidos(productos, dia, mes, anio, 7);pausa();break;}
            case 0:guardarYSalir(productos, ventas);pausa();exit(0);
            default:cout << "Opcion incorrecta." << endl;pausa();break;
        }
    }
}

// MAIN
int main() {
    vector<Producto> productos;
    vector<Venta> ventas;
    cargarProductos(productos);
    cargarVentas(ventas);
	MenuFinal(productos,ventas);
	return 0;
}

