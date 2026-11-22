#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

#define MAXALUMNOS 55
#define MAX_CLASES 100
#define MAX_MATERIAS 6
// #define ARCHIVO coso.csv

char nombre[MAXALUMNOS][50], profesor[50];
int dias, horas, totalclases, faltasMax;
int numAlumnos, clasesImpartidas, numMaterias;
char cuentas[50], nombres[50];
int listas, faltas;
int registro[MAXALUMNOS][MAX_CLASES];
double minimo = 80;
bool materiaLista, ListAlumCompleto;

int main(void) 
{
    int M1, confirmar;
    do
    {
        printf("================ SISTEMA DE INASISTENCIAS ================\n");
        printf(" Materias registradas: %d de %d \n", numMaterias, MAX_MATERIAS);
        if (numMaterias > 0)
        {
            printf(" Materia actual: %s | Alumnos registrados: %d\n", nombres, numAlumnos);
        }else
        {
            printf(" Materia actual: (ninguna).\n");
            printf("------------------------------------------------\n");
            printf(" 1. Registrar cambios (altas y bajas)\n");
            printf(" 2. Asistencias\n");
            printf(" 3. Generar reporte de asistencias\n");
            printf(" 0. Salir\n");
            printf("================================================\n");
            printf("Ingrese una opción: ");
        }
        scanf("%d", &M1);
        //system("cls");
        switch (M1)
        {
            case 1:
                // funcion cambio(nombre,profesor,dias,horas,totalClases,minimo,faltasMax,materiaLista,cuentas,nombres,listas,faltas,registro,numAlumnos,ListAlumCompleto,clasesImpartidas);
                break;
            case 2:
                if(materiaLista == false)
                {
                    printf("ERROR: primero da de alta la materia.\n");
                }else
                {
                    if(ListAlumCompleto == false)
                    {
                        printf("ERROR: no hay alumnos registrados, dalos de alta.\n");
                        
                    }else
                    {
                        if (clasesImpartidas>= totalclases)
                        {
                            printf("ERROR: ya registraste las %d clase del semestre/n", totalclases);
                        }else
                        {
                            // MODULO RegistrarAsistencia(listas,nombres,numAlumnos,registro,faltas,clasesImpartidas,totalClases);
                        }
                    }
                }
                //system("cls");
                break;
            case 3:
                if(materiaLista == false)
                {
                    printf("ERROR: primero da de alta la materia.\n");
                }else
                {
                    if(ListAlumCompleto == false)
                    {
                        printf("ERROR: no hay alumnos registrados, dalos de alta.\n");
                        
                    }else
                    {
                        if(clasesImpartidas == 0)
                        {
                            printf("ERROR: No se ha registrado ninguna clase");
                        }else
                        {
                            // MODULO ReporteAsistencias(nombre,profesor,dias,horas,totalClases,minimo,faltasMax,cuentas,nombres,listas,faltas,registro,numAlumnos,clasesImpartidas);
                        }
                    }
                }
                break;
            case 0:
                printf("Seguro que deseas salir? (1=si, salir / 0= no, volver al menú): ");
                scanf("%d", &confirmar);
                if(confirmar != 1)
                {
                    M1 = -1;
                }
                break;
            default:
                printf("Opción inválida. Intente nuevamente.\n");
        }
    } while (M1 != 0);

    return 0;
}