#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <algorithm>
using namespace std;

struct Usuario {
    int    idUsuario;
    string nombre;
    string correo;
    string clave;
    string direccion;
    string metodoPago;
};

struct Producto {
    int    idProducto;
    string nombre;
    string descripcion;
    double precio;
    int    stock;
};

struct Comentario {
    int    idComentario;
    string producto;
    string usuario;
    string comentario;
    string fecha;
};

struct Carrito {
    int              idCarrito;
    Usuario          usuario;
    vector<Producto> productos;
    double           subtotal;
    double           impuestos;
    bool             pagado;
    bool             tieneBono;  
    double           descuento;  
};

struct OrdenDeCompra {
    int              idOrden;
    Usuario          usuario;
    vector<Producto> productos;
    double           subtotal;
    double           impuestos;
    double           envio;
    double           total;
    bool             aplicoBono;
    double           descuentoAplicado;
};


vector<Usuario>      usuarios;
vector<Producto>     productos;
vector<Comentario>   comentarios;
vector<Carrito>      carritos;
vector<OrdenDeCompra> ordenes;


const double LIMITE_BONO = 500.0;

void cargarUsuarios()
{
    ifstream archivo("Usuarios.txt");
    string linea;
    if (!archivo) {
        cout << "No se pudo abrir Usuarios.txt" << endl;
        return;
    }
    getline(archivo, linea); 

    while (getline(archivo, linea))
    {
        stringstream ss(linea);
        Usuario u;
        string aux;

        getline(ss, aux, ',');
        u.idUsuario = atoi(aux.c_str());

        getline(ss, u.nombre,     ',');
        getline(ss, u.correo,     ',');
        getline(ss, u.clave,      ',');
        getline(ss, u.direccion,  ',');
        getline(ss, u.metodoPago);

 
        if (!u.correo.empty()    && u.correo[0]    == ' ') u.correo.erase(0,1);
        if (!u.clave.empty()     && u.clave[0]     == ' ') u.clave.erase(0,1);
        if (!u.direccion.empty() && u.direccion[0] == ' ') u.direccion.erase(0,1);
        if (!u.metodoPago.empty()&& u.metodoPago[0]==' ') u.metodoPago.erase(0,1);

        usuarios.push_back(u);
    }
    archivo.close();
}

void cargarProductos()
{
    ifstream archivo("Productos.txt");
    string linea;
    if (!archivo) {
        cout << "No se pudo abrir Productos.txt" << endl;
        return;
    }
    getline(archivo, linea);
    while (getline(archivo, linea))
    {
        stringstream ss(linea);
        Producto p;
        string aux;

        getline(ss, aux, ',');
        p.idProducto = atoi(aux.c_str());

        getline(ss, p.nombre,      ',');
        getline(ss, p.descripcion, ',');

        getline(ss, aux, ',');
        p.precio = atof(aux.c_str());

        getline(ss, aux);
        p.stock = atoi(aux.c_str());

        productos.push_back(p);
    }
    archivo.close();
}

void cargarComentarios()
{
    ifstream archivo("Comentarios.txt");
    string linea;
    if (!archivo) {
        cout << "No se pudo abrir Comentarios.txt" << endl;
        return;
    }
    getline(archivo, linea);

    while (getline(archivo, linea))
    {
        stringstream ss(linea);
        Comentario c;
        string aux;

        getline(ss, aux, ',');
        c.idComentario = atoi(aux.c_str());

        getline(ss, c.producto,   ',');
        getline(ss, c.usuario,    ',');
        getline(ss, c.comentario, ',');
        getline(ss, c.fecha);

        comentarios.push_back(c);
    }
    archivo.close();
}
int login()
{
    string correo, clave;

    cout << "Correo: ";
    cin  >> correo;

    cout << "Clave: ";
    cin  >> clave;

    for (int i = 0; i < (int)usuarios.size(); i++)
    {
        if (usuarios[i].correo == correo &&
            usuarios[i].clave  == clave)
        {
            return i;
        }
    }
    return -1;
}


void listarProductos()
{
    cout << "\n--- Productos con stock < 15 ---\n";
    for (int i = 0; i < (int)productos.size(); i++)
    {
        if (productos[i].stock < 15)
        {
            cout << productos[i].idProducto << " "
                 << productos[i].nombre     << " "
                 << "Stock: " << productos[i].stock << endl;
        }
    }
}

void comentariosFecha()
{
    string fecha;
    cout << "Ingrese fecha (YYYY-MM-DD): ";
    cin  >> fecha;

    cout << "\n--- Comentarios desde " << fecha << " ---\n";
    for (int i = 0; i < (int)comentarios.size(); i++)
    {
        if (comentarios[i].fecha >= fecha)
        {
            cout << comentarios[i].producto   << " - "
                 << comentarios[i].usuario    << " - "
                 << comentarios[i].comentario << endl;
        }
    }
}

void listarUsuarios()
{
    cout << "\n--- Usuarios registrados ---\n";
    for (int i = 0; i < (int)usuarios.size(); i++)
    {
        string nombreMayus = usuarios[i].nombre;
        for (int j = 0; j < (int)nombreMayus.length(); j++)
            nombreMayus[j] = toupper(nombreMayus[j]);

        cout << usuarios[i].idUsuario << " "
             << nombreMayus           << " "
             << usuarios[i].correo    << endl;
    }
}

void crearCarrito(Usuario usuarioActual)
{

    int cantidad = 0;
    for (int i = 0; i < (int)carritos.size(); i++)
    {
        if (carritos[i].usuario.idUsuario == usuarioActual.idUsuario
            && !carritos[i].pagado)
        {
            cantidad++;
        }
    }

    if (cantidad >= 2)
    {
        cout << "El usuario ya tiene 2 carritos activos." << endl;
        return;
    }

    Carrito nuevo;
    nuevo.idCarrito  = (int)carritos.size() + 1;
    nuevo.usuario    = usuarioActual;
    nuevo.subtotal   = 0;
    nuevo.impuestos  = 0;
    nuevo.pagado     = false;
    nuevo.tieneBono  = false;
    nuevo.descuento  = 0;

    
    for (int i = 0; i < (int)ordenes.size(); i++)
    {
        if (ordenes[i].usuario.idUsuario == usuarioActual.idUsuario
            && ordenes[i].aplicoBono)
        {
        
            bool bonoUsado = false;
            for (int j = 0; j < (int)carritos.size(); j++)
            {
                if (carritos[j].usuario.idUsuario == usuarioActual.idUsuario
                    && carritos[j].tieneBono)
                {
                    bonoUsado = true;
                    break;
                }
            }
            if (!bonoUsado)
            {
                nuevo.tieneBono = true;
                cout << "*** Este carrito tiene un bono de descuento del 50% aplicado ***\n";
                break;
            }
        }
    }

    carritos.push_back(nuevo);
    cout << "Carrito creado. ID: " << nuevo.idCarrito << endl;
}

void agregarProductoCarrito(Usuario usuarioActual)
{
    int idCarrito, idProducto;

    cout << "ID carrito: ";
    cin  >> idCarrito;

    cout << "ID producto: ";
    cin  >> idProducto;

    for (int i = 0; i < (int)carritos.size(); i++)
    {
        if (carritos[i].idCarrito == idCarrito
            && carritos[i].usuario.idUsuario == usuarioActual.idUsuario
            && !carritos[i].pagado)
        {
            for (int j = 0; j < (int)productos.size(); j++)
            {
                if (productos[j].idProducto == idProducto)
                {
                    if (productos[j].stock <= 0)
                    {
                        cout << "Sin stock." << endl;
                        return;
                    }

                    carritos[i].productos.push_back(productos[j]);
                    productos[j].stock--;

                    carritos[i].subtotal  += productos[j].precio;
                    carritos[i].impuestos  = carritos[i].subtotal * 0.19;

                    cout << "Producto agregado." << endl;
                    return;
                }
            }
            cout << "Producto no encontrado." << endl;
            return;
        }
    }
    cout << "Carrito no encontrado o ya pagado." << endl;
}

void verCarrito(Usuario usuarioActual)
{
    for (int i = 0; i < (int)carritos.size(); i++)
    {
        if (carritos[i].usuario.idUsuario == usuarioActual.idUsuario)
        {
            cout << "\n====================";
            cout << "\nCarrito: " << carritos[i].idCarrito;

            if (carritos[i].pagado) cout << " (PAGADO)";
            else                    cout << " (ACTIVO)";

            if (carritos[i].tieneBono)
                cout << " [BONO 50% APLICADO]";

            cout << "\nProductos:\n";
            for (int j = 0; j < (int)carritos[i].productos.size(); j++)
            {
                cout << "  " << carritos[i].productos[j].nombre
                     << " - $" << carritos[i].productos[j].precio << endl;
            }

            cout << "Subtotal:  $" << carritos[i].subtotal  << endl;
            cout << "Impuestos: $" << carritos[i].impuestos << endl;

            if (carritos[i].tieneBono)
                cout << "Descuento (50%): $" << carritos[i].subtotal * 0.50 << endl;
        }
    }
}


void pagarCarrito(Usuario usuarioActual)
{
    int idCarrito;
    cout << "ID del carrito a pagar: ";
    cin  >> idCarrito;

    for (int i = 0; i < (int)carritos.size(); i++)
    {
        if (carritos[i].idCarrito == idCarrito
            && carritos[i].usuario.idUsuario == usuarioActual.idUsuario
            && !carritos[i].pagado)
        {
            if (carritos[i].productos.empty())
            {
                cout << "El carrito esta vacio." << endl;
                return;
            }

           
            OrdenDeCompra orden;
            orden.idOrden  = (int)ordenes.size() + 1;
            orden.usuario  = usuarioActual;
            orden.productos = carritos[i].productos;
            orden.subtotal  = carritos[i].subtotal;
            orden.impuestos = carritos[i].impuestos;
            orden.envio     = 15.00;

            double totalBase = orden.subtotal + orden.impuestos + orden.envio;

         
            double descuento = 0;
            if (carritos[i].tieneBono)
            {
                descuento = orden.subtotal * 0.50;
                orden.aplicoBono         = true;
                orden.descuentoAplicado  = descuento;
            }
            else
            {
                orden.aplicoBono        = false;
                orden.descuentoAplicado = 0;
            }

            orden.total = totalBase - descuento;

     
            carritos[i].pagado    = true;
            carritos[i].descuento = descuento;

          
            ordenes.push_back(orden);

           
            bool ganaraBono = (orden.total > LIMITE_BONO);

           
            ostringstream ossNombre;
            ossNombre << "OrdenCompra_" << orden.idOrden << ".txt";
            string nombreArchivo = ossNombre.str();
            ofstream arch(nombreArchivo.c_str());

            arch << "==============================\n";
            arch << "       ORDEN DE COMPRA        \n";
            arch << "==============================\n";
            arch << "idOrden  : " << orden.idOrden               << "\n";
            arch << "Usuario  : " << orden.usuario.nombre        << "\n";
            arch << "Correo   : " << orden.usuario.correo        << "\n";
            arch << "Direccion: " << orden.usuario.direccion     << "\n";
            arch << "Metodo   : " << orden.usuario.metodoPago    << "\n";
            arch << "------------------------------\n";
            arch << "PRODUCTOS:\n";
            for (int j = 0; j < (int)orden.productos.size(); j++)
            {
                arch << "  [" << orden.productos[j].idProducto << "] "
                     << orden.productos[j].nombre
                     << " - $" << orden.productos[j].precio << "\n";
            }
            arch << "------------------------------\n";
            arch << "Subtotal : $" << orden.subtotal  << "\n";
            arch << "Impuestos: $" << orden.impuestos << "\n";
            arch << "Envio    : $" << orden.envio     << "\n";

            if (orden.aplicoBono)
                arch << "Descuento(50%): -$" << orden.descuentoAplicado << "\n";

            arch << "TOTAL    : $" << orden.total << "\n";
            arch << "==============================\n";

            if (ganaraBono)
            {
                arch << "** El usuario gana un BONO del 50% "
                        "para su proximo carrito **\n";
            }
            arch << "==============================\n";
            arch.close();

            
            if (ganaraBono)
                ordenes.back().aplicoBono = true; 

            cout << "\nPago exitoso. Orden generada: " << nombreArchivo << endl;
            cout << "Total pagado: $" << orden.total << endl;

            if (ganaraBono)
                cout << "*** Su proxima compra tiene un bono del 50% de descuento! ***\n";

            return;
        }
    }
    cout << "Carrito no encontrado o ya pagado." << endl;
}

struct InfoVenta {
    int         idProducto;
    string      nombre;
    int         cantidad;
    vector<int> idsOrdenes;
};


void productosMasVendidos()
{
    vector<InfoVenta> ventas;

    // Recorrer todas las ordenes
    for (int i = 0; i < (int)ordenes.size(); i++)
    {
        for (int j = 0; j < (int)ordenes[i].productos.size(); j++)
        {
            int id = ordenes[i].productos[j].idProducto;

            bool encontrado = false;
            for (int k = 0; k < (int)ventas.size(); k++)
            {
                if (ventas[k].idProducto == id)
                {
                    ventas[k].cantidad++;
                    ventas[k].idsOrdenes.push_back(ordenes[i].idOrden);
                    encontrado = true;
                    break;
                }
            }
            if (!encontrado)
            {
                InfoVenta iv;
                iv.idProducto = id;
                iv.nombre     = ordenes[i].productos[j].nombre;
                iv.cantidad   = 1;
                iv.idsOrdenes.push_back(ordenes[i].idOrden);
                ventas.push_back(iv);
            }
        }
    }

    // Ordenar de mayor a menor cantidad vendida
    for (int i = 0; i < (int)ventas.size()-1; i++)
        for (int j = 0; j < (int)ventas.size()-1-i; j++)
            if (ventas[j].cantidad < ventas[j+1].cantidad)
                swap(ventas[j], ventas[j+1]);

    cout << "\n--- Productos mas vendidos ---\n";
    if (ventas.empty())
    {
        cout << "Aun no hay ordenes de compra.\n";
        return;
    }

    for (int i = 0; i < (int)ventas.size(); i++)
    {
        cout << "ID: "       << ventas[i].idProducto
             << " | Nombre: "<< ventas[i].nombre
             << " | Vendidos: " << ventas[i].cantidad
             << " | Ordenes: ";
        for (int j = 0; j < (int)ventas[i].idsOrdenes.size(); j++)
        {
            cout << "#" << ventas[i].idsOrdenes[j];
            if (j < (int)ventas[i].idsOrdenes.size()-1) cout << ", ";
        }
        cout << endl;
    }
}

void verGanancias()
{
    if (ordenes.empty())
    {
        cout << "Aun no hay ordenes de compra.\n";
        return;
    }

    double totalSubtotal  = 0;
    double totalImpuestos = 0;
    double totalGeneral   = 0;

    cout << "\n--- Detalle de ordenes ---\n";
    for (int i = 0; i < (int)ordenes.size(); i++)
    {
        cout << "Orden #" << ordenes[i].idOrden
             << " | " << ordenes[i].usuario.nombre
             << " | Sub: $" << ordenes[i].subtotal
             << " | Imp: $" << ordenes[i].impuestos
             << " | Total: $" << ordenes[i].total;

        if (ordenes[i].aplicoBono)
            cout << " [BONO GANADO]";

        cout << endl;

        totalSubtotal  += ordenes[i].subtotal;
        totalImpuestos += ordenes[i].impuestos;
        totalGeneral   += ordenes[i].total;
    }

    cout << "\n==============================\n";
    cout << "GANANCIAS TOTALES:\n";
    cout << "  Subtotal total : $" << totalSubtotal  << endl;
    cout << "  Impuestos total: $" << totalImpuestos << endl;
    cout << "  Total general  : $" << totalGeneral   << endl;
    cout << "==============================\n";
    cout << "(Ordenes que superan $" << LIMITE_BONO
         << " reciben bono 50% para proximo carrito)\n";
}

int main()
{
    cargarUsuarios();
    cargarProductos();
    cargarComentarios();

    int pos = login();

    if (pos == -1)
    {
        cout << "Usuario invalido." << endl;
        return 0;
    }

    Usuario actual = usuarios[pos];
    cout << "\nBienvenido, " << actual.nombre << "!\n";

    int op;
    do
    {
        cout << "\n=============================";
        cout << "\n  MENU PRINCIPAL";
        cout << "\n=============================";
        cout << "\n1. Listar productos (stock < 15)";
        cout << "\n2. Comentarios por fecha";
        cout << "\n3. Listar usuarios";
        cout << "\n4. Crear carrito";
        cout << "\n5. Agregar producto al carrito";
        cout << "\n6. Ver mis carritos";
        cout << "\n7. Pagar carrito";
        cout << "\n8. Productos mas vendidos";
        cout << "\n9. Ver ganancias de la plataforma";
        cout << "\n10. Salir";
        cout << "\nOpcion: ";
        cin  >> op;

        switch (op)
        {
            case 1:  listarProductos();               break;
            case 2:  comentariosFecha();              break;
            case 3:  listarUsuarios();                break;
            case 4:  crearCarrito(actual);            break;
            case 5:  agregarProductoCarrito(actual);  break;
            case 6:  verCarrito(actual);              break;
            case 7:  pagarCarrito(actual);            break;
            case 8:  productosMasVendidos();          break;
            case 9:  verGanancias();                  break;
            case 10: cout << "Hasta luego!\n"; break;
            default: cout << "Opcion invalida.\n";
        }

    } while (op != 10);

    return 0;
}
