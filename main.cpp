#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int MAX = 200;

// =====================
// ARREGLOS CORRECTOS
// =====================

// nombres.txt
string carnetNombre[MAX];
string nombreEst[MAX];

// estudiantes.txt
string carnetEstado[MAX];
string estadoEst[MAX];

// notas.txt
string carnetNotas[MAX];
string curso[MAX];
string nota[MAX];

int cNom = 0, cEst = 0, cNot = 0;

// =====================
// CARGAR ARCHIVOS
// =====================
void cargarDatos()
{
    ifstream f1("D:\\Proyecto_final_Programacion1\\Notas\\nombres.txt");
    ifstream f2("D:\\Proyecto_final_Programacion1\\Notas\\estudiantes.txt");
    ifstream f3("D:\\Proyecto_final_Programacion1\\Notas\\notas.txt");

    if (!f1 || !f2 || !f3)
    {
        cout << "Error: no se pudieron abrir archivos\n";
        return;
    }

    string line;

    // ================= nombres.txt =================
    while (getline(f1, line))
    {
        int p = line.find(',');

        carnetNombre[cNom] = line.substr(0, p);
        nombreEst[cNom] = line.substr(p + 1);

        cNom++;
    }

    // ================= estudiantes.txt =================
    while (getline(f2, line))
    {
        int p = line.find(',');

        carnetEstado[cEst] = line.substr(0, p);
        estadoEst[cEst] = line.substr(p + 1);

        cEst++;
    }

    // ================= notas.txt =================
    while (getline(f3, line))
    {
        int p1 = line.find(',');
        int p2 = line.find(',', p1 + 1);

        carnetNotas[cNot] = line.substr(0, p1);
        curso[cNot] = line.substr(p1 + 1, p2 - p1 - 1);
        nota[cNot] = line.substr(p2 + 1);

        cNot++;
    }

    cout << "Datos cargados correctamente\n";
}

// =====================
// PROMEDIO
// =====================
float promedio(string carnet)
{
    int suma = 0, cont = 0;

    for (int i = 0; i < cNot; i++)
    {
        if (carnetNotas[i] == carnet)
        {
            suma += stoi(nota[i]);
            cont++;
        }
    }

    return (cont > 0) ? (float)suma / cont : 0;
}

// =====================
// MOSTRAR ESTUDIANTES
// =====================
void mostrar()
{
    for (int i = 0; i < cNom; i++)
    {
        string carnet = carnetNombre[i];

        cout << "\n========================";
        cout << "\nCarnet: " << carnet;
        cout << "\nNombre: " << nombreEst[i];

        string estado = "Inactivo";

        for (int j = 0; j < cEst; j++)
        {
            if (carnetEstado[j] == carnet)
                estado = estadoEst[j];
        }

        cout << "\nEstado: " << estado;

        cout << "\nCursos:\n";

        for (int k = 0; k < cNot; k++)
        {
            if (carnetNotas[k] == carnet)
            {
                cout << curso[k] << " -> " << nota[k] << endl;
            }
        }
    }
}

// =====================
// BUSCAR
// =====================
void buscar()
{
    string buscar;
    cout << "Ingrese carnet: ";
    cin >> buscar;

    bool found = false;

    for (int i = 0; i < cNom; i++)
    {
        if (carnetNombre[i] == buscar)
        {
            found = true;

            cout << "\nNombre: " << nombreEst[i];

            string estado = "Inactivo";

            for (int j = 0; j < cEst; j++)
                if (carnetEstado[j] == buscar)
                    estado = estadoEst[j];

            cout << "\nEstado: " << estado;

            cout << "\nCursos:\n";

            for (int k = 0; k < cNot; k++)
                if (carnetNotas[k] == buscar)
                    cout << curso[k] << " -> " << nota[k] << endl;

            cout << "\nPromedio: " << promedio(buscar) << endl;
        }
    }

    if (!found)
        cout << "Estudiante no encontrado\n";
}

// =====================
// REPORTES
// =====================
void reportes()
{
    int op;

    do
    {
        cout << "\n==== REPORTES ====";
        cout << "\n1. Promedio >= 61";
        cout << "\n2. Mejor promedio";
        cout << "\n3. Cantidad activos";
        cout << "\n4. Regresar";
        cout << "\nOpcion: ";
        cin >> op;

        if (op == 1)
        {
            for (int i = 0; i < cNom; i++)
            {
                float p = promedio(carnetNombre[i]);
                if (p >= 61)
                    cout << carnetNombre[i] << " -> " << p << endl;
            }
        }

        else if (op == 2)
        {
            float maxP = -1;
            string best;

            for (int i = 0; i < cNom; i++)
            {
                float p = promedio(carnetNombre[i]);
                if (p > maxP)
                {
                    maxP = p;
                    best = carnetNombre[i];
                }
            }

            cout << "Mejor estudiante: " << best << " -> " << maxP << endl;
        }

        else if (op == 3)
        {
            int count = 0;

            for (int i = 0; i < cEst; i++)
            {
                if (estadoEst[i] == "Activo")
                    count++;
            }

            cout << "Activos: " << count << endl;
        }

    } while (op != 4);
}

// =====================
// GENERAR SQL
// =====================
void generarSQL()
{
    cout << "\n-- INSERTS SQL --\n";

    for (int i = 0; i < cNom; i++)
    {
        string carnet = carnetNombre[i];

        string estado = "Inactivo";

        for (int j = 0; j < cEst; j++)
            if (carnetEstado[j] == carnet)
                estado = estadoEst[j];

        if (estado == "Activo")
        {
            cout << "INSERT INTO estudiantes_activos (carnet,nombre,promedio) VALUES ('"
                 << carnet << "','" << nombreEst[i] << "',"
                 << promedio(carnet) << ");\n";
        }
    }
}

// =====================
// MAIN MENU
// =====================
int main()
{
    int op;

    cargarDatos();

    do
    {
        cout << "\n====================";
        cout << "\n CONTROL ACADEMICO";
        cout << "\n====================";
        cout << "\n1. Mostrar estudiantes";
        cout << "\n2. Buscar estudiante";
        cout << "\n3. Promedio";
        cout << "\n4. Reportes";
        cout << "\n5. Generar SQL";
        cout << "\n6. Salir";
        cout << "\nOpcion: ";
        cin >> op;

        switch (op)
        {
        case 1:
            mostrar();
            break;

        case 2:
            buscar();
            break;

        case 3:
        {
            string c;
            cout << "Carnet: ";
            cin >> c;
            cout << "Promedio: " << promedio(c) << endl;
            break;
        }

        case 4:
            reportes();
            break;

        case 5:
            generarSQL();
            break;

        case 6:
            cout << "Saliendo...\n";
            break;

        default:
            cout << "Opcion invalida\n";
        }

    } while (op != 6);

    return 0;
}