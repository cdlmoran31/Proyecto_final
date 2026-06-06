
/**********************************************************
 *                                                        *
 *        UNIVERSIDAD MARIANO GÁLVEZ DE GUATEMALA         *
 *                                                        *
 *                  PROYECTO FINAL                        *
 *                                                        *
 *  Curso       : Programación 1                          *
 *  Sección     : D                                       *
 *  Estudiante  : Cristian De León                        *
 *                                                        *
 *  Descripción:                                          *
 *  Proyecto desarrollado en C++ como parte               *
 *  de la evaluación final del curso de                   *
 *  Programación 1.                                       *
 *                                                        *
 **********************************************************/
#include <iostream>
using namespace std;
#include <fstream>


int main() {

    string linea[100];
    string linea2[100];
    string linea3[100];
    int menu;
    int Promedio = 0;
    int contador = 0;
    int contador2 = 0;
    int contador3 = 0;
    string Estudiante;
    string CarnetEstudiante[100];
    string NombreEstudiante[100];
    string Carnet[100];
    string Estado_estudiante[100];
    string CarnetNotas[100];
    string curso[100];
    string notas[100];
    bool encontrado = false;

    cout << "1. Mostrar estudiantes"<<endl;
    cout << "2. Buscar estudiante por carnet"<<endl;
    cout << "3. Calcular promedio de estudiante"<<endl;
    cout << "4. Insertar estudiantes activos en base de datos"<<endl;
    cout << "5. Reporte"<<endl;
    cout << "6. Salir"<<endl;


    do {

        cin >> menu;
        ifstream archivo;
        archivo.open ("D:\\Proyecto_final_Programacion1\\Notas\\nombres.txt");

        ifstream archivo2;
        archivo2.open ("D:\\Proyecto_final_Programacion1\\Notas\\estudiantes.txt");

        ifstream archivo3;
        archivo3.open ("D:\\Proyecto_final_Programacion1\\Notas\\notas.txt");

        while (getline(archivo,linea[contador])) {
            int coma = linea[contador].find(',');
            int coma1 = linea[contador].find(',' ,coma +1);
            CarnetEstudiante[contador] = linea[contador].substr(0,coma);
            NombreEstudiante[contador] = linea[contador].substr(coma+1,coma1 -coma -1);

            contador++;
            //cout <<linea<<endl;
        }

        while (getline(archivo2,linea2[contador2])) {
            int coma2 = linea2[contador2].find(',');
            int coma3 = linea2[contador2].find(',',coma2 +1);
            Carnet[contador2] = linea2[contador2].substr(0,coma2);
            Estado_estudiante[contador2] = linea2[contador2].substr(coma2 + 1,coma3-coma2-1);

           // cout <<linea2<<endl;

            contador2++;

        }
        while (getline(archivo3,linea3[contador3])) {
            int coma4 = linea3[contador3].find(',');
            int coma5 = linea3[contador3].find(',',coma4 +1);
            int coma6 = linea3[contador3].find(',',coma5 +1);
            CarnetNotas[contador3] = linea3[contador3].substr(0,coma4);
            curso[contador3] = linea3[contador3].substr(coma4 +1 ,coma5 -coma4 -1);
            notas[contador3] = linea3[contador3].substr(coma5 +1 ,coma6 -coma5 - 1);

            //cout<<linea3<<endl;
            contador3++;
        }

        switch (menu) {
            case 1:
                cout << "1. Mostrar estudiantes"<< endl;
                for (int i = 0; i<contador;i++) {
                    cout << endl << "Carnet: " << CarnetEstudiante[i] << endl << "Nombre Estudiante: " <<NombreEstudiante[i]<<endl;
                    for (int k = 0; k<contador2;k++) {
                        if (CarnetEstudiante[i] == Carnet[k]) {
                            cout << "El estado del estudiante es : " << Estado_estudiante[k]<< endl;
                    for (int j = 0 ; j<contador3; j++) {
                        if (CarnetEstudiante[i] == CarnetNotas[j]) {
                            cout << "Materia: " << curso[j] << " | " << "Nota: "<< notas[j]<<endl ;
                        }
                        }
                    }
                    }
                    }

                break;
            case 2:
                cout << "2. Buscar estudiante por carnet";
                cout << "Ingrese el carnet del estudiante : ";
                cin >> Estudiante;
                for (int i = 0; i<contador;i++) {
                    if (Estudiante == Carnet[i]) {
                    cout << endl << "Carnet: " << CarnetEstudiante[i] << endl << "Nombre Estudiante: " <<NombreEstudiante[i]<<endl;
                    for (int k = 0; k<contador2;k++) {
                        if (Estudiante == Carnet[k]) {
                            cout << "El estado del estudiante es : " << Estado_estudiante[k]<< endl;
                            for (int j = 0 ; j<contador3; j++) {
                                if (Estudiante == CarnetNotas[j]) {
                                    cout << "Materia: " << curso[j] << " | " << "Nota: "<< notas[j]<<endl ;
                                }
                            }
                            }
                        }

                    }
                }
                break;
            case 3:
                cout << "3. Calcular promedio de estudiante";
                cout << "Ingrese el carnet del estudiante : ";
                cin >> Estudiante;
                for (int i = 0; i<contador;i++) {
                    if (Estudiante == Carnet[i]) {
                        cout << endl << "Carnet: " << CarnetEstudiante[i] << endl << "Nombre Estudiante: " <<NombreEstudiante[i]<<endl;

                break;
            case 4:
                cout << "4. Insertar estudiante";
            case 5:
                cout << "5. Reporte";
            case 6:
                cout << "Salir";
        }


        archivo.close();
        archivo2.close();
        archivo3.close();

    } while (menu!=6);

}