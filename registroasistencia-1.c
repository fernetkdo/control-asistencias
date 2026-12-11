// SISTEMA DE CONTROL DE ASISTENCIAS PC 04
#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <stdbool.h>

//DEFINIR ACCIONES DE WINDOWS O LINUX
#ifdef _WIN32
#define LIMPIAR "cls"
#else
#define LIMPIAR "clear"
#endif

#define MAX_ALUMNOS 55
#define MAX_CLASES 100
#define MAX_MATERIAS 6
#define ARCHIVO "asistencia.csv"
#define MAXN 100 // Maximo de letras para el nombre (99 letras + '\0' de fin de texto)
#define MAXC 11 // Se da espacio de sobra para que fgets NO recorte si escriben de mas

// VARIABLES GLOBALES. En la parte inicial tiene el clasificador por materia
int mActual = 0; // indicador de la materia actual (1 a 6)
int numMaterias = 0; // contador de materias registradas

char profesor[MAX_MATERIAS][MAXN], materia[MAX_MATERIAS][MAXN];
int dias[MAX_MATERIAS], horas[MAX_MATERIAS];
int totalClases[MAX_MATERIAS], faltasMax[MAX_MATERIAS], numAlumnos[MAX_MATERIAS], clasesImpartidas[MAX_MATERIAS];
double minimo = 80;
// bool materiaLista, ListAlumCompleto ya no son necesarias, se encarga el contador de alumnos y materias de indicar si hay datos o no
 
char cuentas[MAX_MATERIAS][MAX_ALUMNOS + 1][MAXC]; 
char nombres[MAX_MATERIAS][MAX_ALUMNOS + 1][MAXN];
int listas[MAX_MATERIAS][MAX_ALUMNOS + 1], faltas[MAX_MATERIAS][MAX_ALUMNOS + 1];
int registro[MAX_MATERIAS][MAX_ALUMNOS + 1][MAX_CLASES + 1];

// FUNCIONES PERTINENTES (ENTRADA Y SALIDA DE DATOS, VALIDACION Y PAUSA)
void leerTexto(char *destino) 
{
    scanf(" %99[^\n]", destino); // Lee hasta 99 caracteres o hasta encontrar un salto de linea
}

void Pausa(const char *mensaje){// Muestra un mensaje y espera a que el usuario presione ENTER
    printf("\n%s\n", mensaje);
    getchar();
    system(LIMPIAR);
}

// Pide un entero dentro de un rango, repite hasta que sea valido
int pedirRango(const char *pregunta, int min, int max) {
    int v;
    do 
    {
        printf("%s", pregunta);
        v = -1; 
        scanf("%d", &v); while (getchar() != '\n');
        if (v < min || v > max)
        {
            printf("Valor no valido. Debe ser un numero entero entre %d y %d.\n", min, max);
        }
    } while (v < min || v > max);
    return v;
}

// DECLARACION DE FUNCIONES DE GUARDADO Y CARGA DE DATOS
void guardarCSV(void);
void cargarCSV(void);

// FUNCIONES DE ELECCIoN DE MATERIA
void elegirMateria(void) {
    printf("================ MATERIAS REGISTRADAS (%d de %d) ================\n", numMaterias, MAX_MATERIAS);
    if (numMaterias == 0) 
    { 
        printf("No hay materias registradas.\n"); return; 
    }
    for (int i = 0; i < numMaterias; i++) // Recorre todas las materias registradas y las muestra en pantalla
    {
        printf(" %d. %s | Prof. %s | %d alumno(s) | %d de %d clases",i + 1, materia[i], profesor[i], numAlumnos[i], clasesImpartidas[i], totalClases[i]);

        if (i == mActual) 
        {
            printf("  <- actual");
        }
        printf("\n");
    }
    mActual = pedirRango("Elige la materia: ", 1, numMaterias) - 1;
    printf("Materia seleccionada: %s\n", materia[mActual]);
    Pausa("Presiona ENTER para continuar...");
    system(LIMPIAR);
}

// FUNCIONES PARA CaLCULOS
int calcularFaltasMaximas(int total, double min) {
    return (int)(total * (100 - min) / 100);// Devuelve el numero maximo de faltas permitidas segun el total de clases y el porcentaje minimo de asistencia
}

double CalcularPorcentaje(int asistencias, int clases) {
    return round(((asistencias * 100.0) / clases) * 100) / 100; // Devuelve el porcentaje de asistencia redondeado a dos decimales
}

int calcularMargen(int fMax, int faltasAlumno) {
    return fMax - faltasAlumno; // Devuelve el margen de faltas restantes para un alumno segun el maximo permitido y las faltas acumuladas
}

// Devuelve la posicion (1..cantidad) del alumno o 0 si no existe
int BuscarAlumno(int m, int cantidad, const char *cuentaBuscada) {
    for (int i = cantidad; i >= 1; i--) // Busca desde el ultimo alumno registrado hasta el primero para encontrar coincidencia con el numero de cuenta
        if (strcmp(cuentas[m][i], cuentaBuscada) == 0) return i;
    return 0;
}


// FUNCIONES DE VALIDACION DE DATOS DE ALUMNOS Y MATERIAS
// Funcion que pide y valida el numero de cuenta
void pedirCuenta(char cuenta[][MAXC], int idx){   
    bool error; //Dice si hubo algun error al escribir (true = repetir o sea que hubo error)

    do{ 
        error= false;  // Al iniciar cada intento se entiende que no hay errores
        
        printf("Ingrese el numero de cuenta: ");
        // fgets lee texto desde el teclado (stdin = entrada estandar)
        // Lee maximo MAXC - 1 caracteres, al final agrega automaticamente \0
        fgets(cuenta[idx],MAXC,stdin);
        // strlen cuenta cuantos caracteres tiene la cadena sin contar el \0
        size_t len = strlen(cuenta[idx]);
        // Si el ultimo caracter es '\n', significa que todo cupo en el arreglo
        if (len > 0 && cuenta[idx][len - 1] == '\n') {  //Reemplaza el /n por un \0
            cuenta[idx][len - 1] = '\0';
        } else {     // Si NO termino en \n, quedo basura pendiente en el teclado
            int c;
            // Lee y desecha todo lo que sobro hasta encontrar el \n
            while ((c = getchar()) != '\n' && c != EOF) {
            }   
        }
        //Revisar que no este vacio o solo haya espacios
        bool tieneAlgo = false;
        for (int j=0; cuenta[idx][j] != '\0'; j++)
        {
             // Si encontramos al menos un caracter que NO sea espacio ni tabulador, no esta vacio
            if (cuenta[idx][j] != ' ' && cuenta[idx][j] != '\t' && cuenta[idx][j] != '\n') { //Aqui solo checa que no este vacio
            tieneAlgo = true;
            }
        }
        if (!tieneAlgo){ //Aqui se detecto
            printf("El numero de cuenta del alumno o alumna no puede estar vacio, intentelo de nuevo\n");   
            error =true; 
        }
        //Revisar que tenga exactamente 9 caracteres
        // Usamos 'else if' para no mostrar este error si ya se sabe que esta vacio
        else if (strlen(cuenta[idx]) != 9) {
            printf("El numero de cuenta debe contener 9 caracteres numericos\n");
            error = true;
        }    
    //Revisar que la cuenta no este repetida  
    // Comparamos la cuenta actual (idx) contra todas las registradas antes (0 hasta idx-1) 
        for (int conta=1; conta<idx; conta++)
        {
            // strcmp compara dos textos, si devuelve 0 (son iguales)
            if (strcmp(cuenta[conta], cuenta[idx]) == 0)
            {
                printf("Ese numero de cuenta ya esta registrado\n");
                error = true;
            }
        }    
    } while (error); // Si hay error, vuelve a pedir el numero de cuenta
}

//Pide y valida el nombre del alumno
void pedirNom(char nomAlu[][MAXN], int idx) {
    bool error;

    do {
        error = false;

        printf("Ingrese el nombre del alumno o alumna (sin acentos) :\t");
        fgets(nomAlu[idx], MAXN, stdin); //Lee hasta 99 caracteres desde el teclado (stdin)

        size_t len = strlen(nomAlu[idx]);
        
        // Limpieza del salto de linea \n o del exceso de caracteres 
        if (len > 0 && nomAlu[idx][len - 1] == '\n') {
            // Si el ultimo caracter es \n, si cupo completo solo lo borramos
            nomAlu[idx][len - 1] = '\0';
        } else {
            // Si NO termino en '\n', quedo basura pendiente en el teclado:
            // limpiamos hasta encontrar el '\n' del Enter.
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
        }

        //Revisar que no este vacio o solo con espacios/tabs
        bool noVacios= false;
        for (int k = 0; nomAlu[idx][k] != '\0'; k++) {
            if (nomAlu[idx][k] != ' ' && nomAlu[idx][k] != '\t' && nomAlu[idx][k] != '\n') {
                noVacios = true;
            }
        }

        if (!noVacios) {
            printf("El nombre del alumno o alumna no puede estar vacio, intentelo de nuevo\n");
            error = true;
        }

        //Revisar que solo tenga letras/espacios
        bool soloLetras = false;
        for (int i = 0; nomAlu[idx][i] != '\0'; i++) {
            // isalpha verifica si es letra. Si NO es letra y tampoco es espacio, es invalido.
            if (!isalpha((unsigned char)nomAlu[idx][i]) && nomAlu[idx][i] != ' ') {
                soloLetras = true;
            }
        }

        if (soloLetras) {
            printf("El nombre solo puede contener letras y espacios, intentelo de nuevo\n");
            error = true;
        }

    } while (error);
}

// MODULO ALTAS
// ALTA DE MATERIA
// Aqui dias, horas y totalClases se pasan  por Valor (solo se  necesita imprimir los numeros, no cambiarlos)

void informe(char materia[MAXN],char profesor[MAXN],int dias,int horas,int totalClases){ //imprime el reporte
    int faltasMax = calcularFaltasMaximas(totalClases, minimo); //idk si lo pusieron, pero aqui se deberia llamar a la funcion
    printf("--- Materia registrada exitosamente--- \n");
    printf("Materia: %s\n", materia);
    printf("Profesor/Profesora: %s\n", profesor);
    printf("Horario: %d dia(s) por semana, %d hora(s) por semana\n", dias, horas);
    printf("Total de clases: %d\n", totalClases);
    printf("Asistencia minima: %.2f\n", minimo);
    printf("Faltas maximas permitidas: %d\n", faltasMax);
    printf("Datos guardados exitosamente\n");
    Pausa("Presiona ENTER para volver al menu...");
}

void clasesSms(int *totalClases){ //pide el total de clases hasta que se ponga un valor valido
    do{
        printf("Total de clases del semestre\n");
        printf("Ejemplo: 2 dias x 16 semanas= 32 clases\n");
        printf("Total clases (entre 1 y 100): \t");
        scanf("%d",totalClases);
        while (getchar() != '\n');  
        if (*totalClases<=0 || *totalClases>100) {
            printf("Valor no valido, debe ser un numero ENTERO entre 1 y 100\n");
        }
    }while(*totalClases<=0 || *totalClases>100);
}

void horasDia(int *horas){ //se repite hasta que el usuario de un valor valido
    do{
        printf("Horas por dia (entre 1 y 4):\t ");
        scanf("%d", horas);
        while (getchar() != '\n'); 
        if (*horas<=0 || *horas>4){ //que sean positivas y menores a 4
            printf("Valor no valido, debe ser un numero ENTERO entre 1 y 4\n");  
        }    
    }while(*horas<=0 || *horas>4);
}

void diasAsig(int *dias){ //se repite hasta que el usuario de un valor valido
do{
        printf("Dias asignados a la semana (entre 1 y 6) \t"); 
        scanf("%d", dias);
        while (getchar() != '\n'); 
        if (*dias<=0 || *dias>6) { //que sean dias positivos y menores a 6
            printf("Valor no valido, debe ser un numero ENTERO entre 1 y 6\n");
        }
    } while(*dias<=0 || *dias>6);
}

void nomProfe (char profesor[MAXN]){ //pide el nombre del profesor/profesora
    
    bool error;

do {
        error = false;
        bool noVacios= false; //se supone que esta vaciio hasta que se muestre lo contrario
        bool soloLetras= true; //todo esta bien hasta encontrar algo invalido

        printf("Nombre del profesor/profesora:\t ");
        fgets(profesor, MAXN , stdin); //Lee 99 caracteres y \n

        size_t len = strlen(profesor);
        
        // Limpieza del salto de linea \n o del exceso de caracteres 
        if (len > 0 && profesor[len - 1] == '\n') {
            // Si el ultimo caracter es \n, si cupo completo solo lo borramos
            profesor[len - 1] = '\0';
        } else {
            // Si NO termino en '\n', quedo basura pendiente en el teclado:
            // limpiamos hasta encontrar el '\n' del Enter.
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
        }
        
        //Revisar que no este vacio o solo con espacios/tabs
        for (int i=0; profesor[i] != '\0'; i++) { //Aqui solo checa que no este vacio
            if (profesor[i] != ' ' && profesor [i] != '\t'){
                noVacios = true; //En efecto, no esta vacio
            }
        } 

        if (!noVacios) {
            printf("El nombre del profesor o de la profesora no puede estar vacio, intentelo de nuevo\n");
            error = true;
        }

        //Revisar que solo tenga letras/espacios
            for (int i= 0; profesor[i] != '\0'; i++) { //revisa cada caracter ingresado hasta llegar al final
                if (!isalpha((unsigned char)profesor[i]) && profesor[i] != ' ') { //si No es una letra o espacio 
                    soloLetras= false; //encontro algo invalido
                }    
            } 
       
        if (!soloLetras) {
            printf("El nombre solo puede contener letras y espacios, intentelo de nuevo\n");
            error = true;
        }    

    } while (error);
}

void pedirMateria(char materia[MAXN]) {
    bool error;

    do {
        error = false;
        bool noVacios= false; //se supone que esta vaciio hasta que se muestre lo contrario
        bool soloLetras= true; //todo esta bien hasta encontrar algo invalido

        printf("Materia\t");
        fgets(materia, MAXN, stdin); //Lee hasta 99 caracteres desde el teclado (stdin)

        size_t len = strlen(materia);
        
        // Limpieza del salto de linea \n o del exceso de caracteres 
        if (len > 0 && materia[len - 1] == '\n') {
            // Si el ultimo caracter es \n, si cupo completo solo lo borramos
            materia[len - 1] = '\0';
        } else {
            // Si NO termino en '\n', quedo basura pendiente en el teclado:
            // limpiamos hasta encontrar el '\n' del Enter.
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
        }
        
        //Revisar que no este vacio o solo con espacios/tabs
        for (int i=0; materia[i] != '\0'; i++) { //Aqui solo checa que no este vacio
            if (materia[i] != ' ' && materia [i] != '\t'){
                noVacios = true; //En efecto, no esta vacio
            }
        } 

        if (!noVacios) {
            printf("El nombre de la materia no puede estar vacio, intentelo de nuevo\n");
            error = true;
        }

        //Revisar que solo tenga letras/espacios
            for (int i= 0; materia[i] != '\0'; i++) { //revisa cada caracter ingresado hasta llegar al final
                if (!isalpha((unsigned char)materia[i]) && materia[i] != ' ') { //si No es una letra o espacio 
                    soloLetras= false; //encontro algo invalido
                }    
            } 
       
        if (!soloLetras) {
            printf("El nombre solo puede contener letras y espacios, intentelo de nuevo\n");
            error = true;
        }    

    } while (error);
}


/*registrarMateria, diasAsig, horasDia y clasesSms les pasas la direccion (int *)
porque necesitan escribir el numero que el usuario teclea y que ese cambio se refleje al salir de la funcion.
*/
void AltaMateria(char materia[MAXN],char profesor[MAXN],int *dias,int *horas,int *totalClases) //funcion que llama a todas las demas, lo hice para que el main quedara mas limpio
{
    printf("===== Alta de materia =====\n");
    printf("Ingrese los datos socilitados y presione ENTER\n");
    printf("Nombre de la materia:\n ");
    pedirMateria(materia);
    nomProfe(profesor);
    diasAsig(dias);
    horasDia(horas);
    clasesSms(totalClases);
    system(LIMPIAR);
    informe(materia,profesor,*dias,*horas,*totalClases);
        
}

// ALTA DE ALUMNO
int solicitarDatosAlu(int m, int nalu) // funcion que pide los datos de los alumnos y los guarda en las variables globales
{
    printf("\n====== REGISTRAR ALUMNOS Y/O ALUMNAS DEL GRUPO ======\n");
    for (int i = 1; i <= nalu; i++)
    {
        printf("\n--- Alumno %d de %d ---\n", i, nalu);
        pedirCuenta(cuentas[m], i);
        pedirNom(nombres[m], i);
        listas[m][i] = i;
        faltas[m][i] = 0;
        for (int j = 0; j <= MAX_CLASES; j++) registro[m][i][j] = 0;
    }
    printf("\nSe registraron %d alumnos/alumnas.\n", nalu);
    return nalu;
}


// MODULO BAJAS
// BAJA DE MATERIA
void limpiarMateria(int m) // vacia todos los datos de la materia m con caracteres nulos y ceros
{
    materia[m][0] = '\0';
    profesor[m][0] = '\0';
    dias[m] = horas[m] = totalClases[m] = faltasMax[m] = 0;
    numAlumnos[m] = clasesImpartidas[m] = 0;

    for (int i = 0; i <= MAX_ALUMNOS; i++) // Recorre todos los alumnos y borra sus datos
    {
        cuentas[m][i][0] = '\0';
        nombres[m][i][0] = '\0';
        listas[m][i] = 0;
        faltas[m][i] = 0;
        for (int c = 0; c <= MAX_CLASES; c++)
            registro[m][i][c] = 0;
    }
}

void copiarMateria(int d, int s) // copia todos los datos de la materia origen (s) a la materia destino (d)
{
    strcpy(materia[d], materia[s]); 
    strcpy(profesor[d], profesor[s]);
    dias[d] = dias[s];
    horas[d] = horas[s];
    totalClases[d] = totalClases[s];
    faltasMax[d] = faltasMax[s];
    numAlumnos[d] = numAlumnos[s];
    clasesImpartidas[d] = clasesImpartidas[s];

    for (int i = 0; i <= MAX_ALUMNOS; i++) // copia todos los datos de los alumnos de la materia origen a la materia destino
    {
        strcpy(cuentas[d][i], cuentas[s][i]);
        strcpy(nombres[d][i], nombres[s][i]);
        listas[d][i] = listas[s][i];
        faltas[d][i] = faltas[s][i];
        for (int c = 0; c <= MAX_CLASES; c++)
            registro[d][i][c] = registro[s][i][c];
    }
}

void BajaMateria(int m) // da de baja la materia m y todos sus datos, alumnos y asistencias
{
    int confi = 0;
    printf("Dar de baja una materia\n");
    printf("Materia: %s\n", materia[m]);
    printf("Se BORRARaN los datos de la materia actual, los %d alumnos registrados y las %d sesiones de asistencia.\n", numAlumnos[m], clasesImpartidas[m]);
    printf("esta accion no se puede deshacer\n");
    confi = pedirRango("Confirmas? (1 = Borrar todo, 2 = No, cancelar): ", 1, 2);

    if (confi == 1)
    {
        for (int i = m; i < numMaterias - 1; i++) // Recorre las materias que le siguen y las copia a la posicion anterior
        {
            copiarMateria(i, i + 1);
        }
        limpiarMateria(numMaterias - 1); // Limpia la ultima materia que quedo duplicada
        printf("Materia eliminada exitosamente\n");
        numMaterias--;
        mActual = 0;
    }
    else
    {
        printf("Operacion cancelada. No se elimino ningun dato.\n");
    }
}


// BAJA DE ALUMNO
void bajaAlumno(int m)
{
    int i, j, pos, confi; // pos guarda la posicion del alumno q se va a borrar
    char cuentaBuscada[100]; //guarda el numero de cuenta
    printf("Dar de baja a un alumno\n");
    printf("Alumnos registrados\n");
    for (i = 1; i <= numAlumnos[m]; i++) // Recorre todos los alumnos registrados y los muestra en pantalla
    {
        printf("No. %d | No, de cuenta: %s | %s\n", listas[m][i], cuentas[m][i], nombres[m][i]);
    }
    printf("\n");
    printf("Ingresa el numero de cuenta del alumno a dar de baja: ");
    leerTexto(cuentaBuscada);
    while (getchar() != '\n'); // Borra el enter
    pos = BuscarAlumno(m,numAlumnos[m], cuentaBuscada); //Compara la cuenta ingresada con las registradas
    if (pos == 0)
    {
        printf("ERROR: No se encontro ningun alumno con ese numero de cuenta.\n");
    }
    else
    {
        printf("Se eliminara el alumnx: %s (No. %d). \n", nombres[m][pos], listas[m][pos]);
        printf("Se borraran sus asistencias y sus %d falta(s) registrada(s).\n", faltas[m][pos]);  
        confi = pedirRango("Confirmas? (1=Dar de baja, 2=No, cancelar): ", 1, 2); //PedirRango repite la pregunta hasta que el usuario escriba 1 o 2.
        if (confi == 1)
        {
            for (i = pos; i <= numAlumnos[m] - 1; i++) // Sobreescribe al alumno en la posicion anterior
            {
                strcpy(cuentas[m][i], cuentas[m][i + 1]); //strcpy copia un texto sobre otro
                strcpy(nombres[m][i], nombres[m][i + 1]);
                faltas[m][i] = faltas[m][i + 1]; //Pasa las faltas del siguiente alumno
                listas[m][i] = i; // Renumera al alumno en su nueva posicion
                for (j = 1; j <= clasesImpartidas[m]; j++) //Este ciclo copia todas las asistencias para q se conserve el historial
                {
                    registro[m][i][j] = registro[m][i + 1][j];
                }
            }
            numAlumnos[m]--; //Baja el total de alumnos
            printf("Alumno eliminado exitosamente, alumnos restantes: %d\n", numAlumnos[m]);
            if (numAlumnos[m] == 0)
            {
                numAlumnos[m] = 0;
                clasesImpartidas[m] = 0;
                printf("Ya no quedan alumnos registrados, se eliminaron las clases, da de alta el grupo nuevamente\n");
            }
        }
        else
        {
            printf("Operacion cancelada. No se elimino ningun dato.\n");
        }
    }
}

// MENU CAMBIOS
void cambio(void) 
{
    int c = -1;
    int nalu; //Cantidad de alumnos que el usuario quiere registrar 
    int m = mActual; // Materia actual
    printf("================ REGISTRO CAMBIOS ================\n");
    printf(" 1. Dar de alta (alumno o materia)\n");
    printf(" 2. Dar de baja (alumno o materia)\n");
    printf(" 0. Volver al menu principal\n");
    
    c = pedirRango("Opcion: ", 0, 2); // Lee la opcion del usuario
    
    if (c == 1) 
    {
        printf("\n 1. Dar de alta la materia\n");
        printf(" 2. Dar de alta a los alumnos del grupo\n");
        printf(" 0. Volver al menu principal\n");
        int da = -1; 
        da = pedirRango("Opcion: ", 0, 2);
        if (da == 1) 
        {
            system(LIMPIAR);
            if (numMaterias >= MAX_MATERIAS)
            {
               printf("ERROR: ya hay %d materias registradas (maximo).\n", MAX_MATERIAS);
            }
            else
            {
                AltaMateria(materia[numMaterias], profesor[numMaterias],&dias[numMaterias], &horas[numMaterias], &totalClases[numMaterias]);
                faltasMax[numMaterias] = calcularFaltasMaximas(totalClases[numMaterias], minimo);    
                mActual = numMaterias;      // la nueva queda seleccionada
                numMaterias++;
            }
        }
        if (da == 2) 
        {
            system(LIMPIAR);
            if (numMaterias == 0) 
            {
                printf("ERROR: primero da de alta la materia\n");
            } else if (clasesImpartidas[m] > 0) 
            {
                printf("ERROR: ya hay sesiones registradas y la lista de alumnos no puede cambiar.\n");
            } else 
            {
                nalu = pedirRango("Numero de alumnos a registrar (1 a 55): ", 1, MAX_ALUMNOS);
                numAlumnos[m] = solicitarDatosAlu(m, nalu);
            }
            Pausa("Presiona ENTER para volver al menu...");
        }
    }
    if (c == 2) 
    {
        printf("\n 1. Dar de baja a un alumno\n");
        printf(" 2. Dar de baja la materia\n");
        printf(" 0. Volver al menu principal\n");
        int db = -1; 
        db = pedirRango("Opcion: ", 0, 2);
        
        if (db == 1) 
        {
            system(LIMPIAR);
            if (numAlumnos[m] == 0) 
            {
                printf("ERROR: no hay alumnos registrados.\n");
            }
            else 
            {
                bajaAlumno(m);
            }
            Pausa("Presiona ENTER para volver al menu...");
            system(LIMPIAR);
        }
        if (db == 2) 
        {
            system(LIMPIAR);
            if (numMaterias == 0) 
            {
                printf("ERROR: no hay una materia registrada.\n");
            }
            else 
            {
                BajaMateria(m);
            }
            Pausa("Presiona ENTER para volver al menu...");
            system(LIMPIAR);
        }
    }
    guardarCSV(); // Guarda los cambios en el archivo CSV después de dar de alta o baja
}

//MODULO GENERAR NOTIFICACION
const char *obtenerNotificacion(int faltasAlumno, int faltasMax, int destinatario)
{
    const char *aviso;
    int margen;

    margen = calcularMargen(faltasMax, faltasAlumno);

    if (faltasAlumno > faltasMax) {
        if (destinatario == 1) {
            aviso = "[SIN DERECHO - NP] Has superado el limite de faltas";
        } else {
            aviso = "[AVISO URGENTE - NP] El alumno excedio el limite de faltas";
        }
    } else {
        if (margen <= 1) {
            if (destinatario == 1) {
                aviso = "[ALERTA DE RIESGO!] Estas en el limite de inasistencias";
            } else {
                aviso = "[AVISO!] Alumno a punto de exceder el limite de inasistencias. Avisar en clase";
            }
        } else {
            if (destinatario == 1) {
                aviso = "[ESTADO REGULAR] Cumples con el porcentaje de asistencia requerido";
            } else {
                aviso = "[REGULAR] Asistencia dentro de lo normal";
            }
        }
    }

    return aviso;
}

// MODULO REGISTRO DE ASISTENCIAS
void RegistrarAsistencia(int m)
{
    int numclase, asist, falt, estado, i, gu; // asist y falt-> contadores de cuantos asistieron o faltaron
    // estado-> guarda la respuesta de un alumno (1 o 0)
    // gu-> guarda el usuario que quiere guardar o quitar.
    int temp[MAX_ALUMNOS + 1]; 
 
    // valores iniciales:
    numclase= clasesImpartidas[m]+1;
    asist=0;
     falt=0;
      printf("REGISTRO DE ASISTENCIA: CLASE %d DE %d\n ", numclase, totalClases[m]);
      printf("1= asistio, 0= falto\n");
 
    // Aqui pasa la lista:
    for (i=1; i<= numAlumnos[m]; i++)
    {
        
        printf ("No. %d - %s",  listas[m][i], nombres[m][i]);
        estado= pedirRango("->", 0, 1); // muestra la pregunta y si el numero es diferente de 1 o 0, vuelve a preguntar
        temp[i]= estado; // guarda la respuesta en el arreglo temporal
        if (estado == 1)
        {
            asist++;
        }
        else
        {
            falt++;
        }
    }
    printf ("\nAsistieron %d y faltaron %d.\n", asist, falt);
    gu= pedirRango("Quieres guardar los cambios? 1= si, guardar / 0= No, descartar y volver al menu: ", 0, 1);
    if (gu==1) //Se guardan los datos si confirmo
    {
      for(i=1; i<= numAlumnos[m]; i++)
        {
            registro[m][i][numclase] = temp[i]; // Se pasan los datos guardados del arreglo temporal "temp" a la tabla definitiva de asistencias y faltas, donde registro es una matriz
            if (temp[i] == 0)
            {
                faltas[m][i]++; // Le suma una falta
            }
        }
        clasesImpartidas[m] = numclase;
        guardarCSV(); // Guarda los cambios en el archivo CSV después de registrar la asistencia
        printf("Cambios guardados, %d de %d clases registradas\n", clasesImpartidas[m], totalClases[m]);
        Pausa("Presiona ENTER para volver al menu...");
    }
    else
    {
        printf("No se guardo ningun dato\n");
        Pausa("Presiona ENTER para volver al menu...");
    }
}


// MODULO GENERAR REPORTE DE ASISTENCIAS
void ReporteAsistencias(int m)
{
    int op, i, j, pos, asistencias, margen, alertasProf;
    float porcentaje;
    char cuentaBuscada[20];
    
    do {
        system(LIMPIAR);
        printf("================ REPORTE DE ASISTENCIAS ================\n");
        printf("1. Reporte y Notificacion para el Alumno\n");
        printf("2. Reporte de Materia y Notificaciones para el Profesor\n");
        printf("0. Volver al Menu Principal\n");
        printf("========================================================\n");
        op = pedirRango("Opcion: ", 0, 2);

        switch (op) {
            case 0:
                printf("Regresando al menu principal\n");
                Pausa("Presiona Enter para volver al menu...");
                break;

            case 1:
                system(LIMPIAR);
                printf("================ CONSULTA Y NOTIFICACION AL ALUMNO ================\n");
                printf("Ingresa el Numero de Cuenta: ");
                scanf("%19s", cuentaBuscada);
                while (getchar() != '\n');

                pos = BuscarAlumno(m, numAlumnos[m], cuentaBuscada);

                if (pos == 0) {
                    printf("ERROR: No se encontro el numero de cuenta\n");
                } else {
                    asistencias = clasesImpartidas[m] - faltas[m][pos];
                    porcentaje = CalcularPorcentaje(asistencias, clasesImpartidas[m]);
                    margen = calcularMargen(faltasMax[m], faltas[m][pos]);

                    printf("\nAlumno: %s (No.Lista: %d | No. de Cuenta: %s)\n", nombres[m][pos], listas[m][pos], cuentas[m][pos]);
                    printf("Materia: %s | Profesor: %s\n", materia[m], profesor[m]);
                    printf("===================================================================\n");
                    printf("Clases Impartidas: %d de %d\n", clasesImpartidas[m], totalClases[m]);
                    printf("Asistencias Registradas: %d\n", asistencias);
                    printf("Faltas Acumuladas: %d de %d Permitidas\n", faltas[m][pos], faltasMax[m]);
                    printf("Porcentaje Actual: %.2f%% (Minimo requerido: %.2f%%)\n", porcentaje, minimo);

                    if (margen >= 0) {
                        printf("Margen de Faltas: Te quedan %d falta/s disponible/s\n", margen);
                    } else {
                        printf("Margen de Faltas: 0 (Excedido por %d falta/s)\n", faltas[m][pos] - faltasMax[m]);
                    } 

                    printf("Historial de Sesiones (1=Asistio, 0=Falto):");
                    for (j = 1; j <= clasesImpartidas[m]; j++) {
                        printf("[%d:%d]", j, registro[m][pos][j]);
                    }                       
                    printf("\n===================================================================\n");
                    printf("Notificacion al Alumno\n");
                    printf("-> %s\n", obtenerNotificacion(faltas[m][pos], faltasMax[m], 1));   
                }
                Pausa("Presiona Enter para volver al submenu...");
                break;   
            case 2:
                system(LIMPIAR);
                printf("================ REPORTE DE MATERIA(PROFESOR) ================\n");
                printf("Materia: %s | Profesor: %s\n", materia[m], profesor[m]);
                printf("Horario: %d dia(s)/semana , %d hora(s)/dia\n", dias[m], horas[m]);
                printf("Sesiones: %d de %d impartidas | Limite de Faltas: %d (%.2f%% min.)\n", clasesImpartidas[m], totalClases[m], faltasMax[m], minimo);
                printf("========================================================\n");    

                alertasProf = 0;
                for (i = 1; i <= numAlumnos[m]; i++) {
                    asistencias = clasesImpartidas[m] - faltas[m][i];
                    porcentaje = CalcularPorcentaje(asistencias, clasesImpartidas[m]);
                    margen = calcularMargen(faltasMax[m], faltas[m][i]);

                    printf("No. %d | No. de Cuenta: %s | %s\n", listas[m][i], cuentas[m][i], nombres[m][i]);
                    printf(" Asistencias: %d / %d (%.2f%%) | Faltas: %d/%d | Margen: %d\n", asistencias, clasesImpartidas[m], porcentaje, faltas[m][i], faltasMax[m], margen);
                    printf("\t\tEstado: %s\n", obtenerNotificacion(faltas[m][i], faltasMax[m], 2));
                    printf("========================================================\n"); 

                    if (margen <= 1) {
                        alertasProf = alertasProf + 1;
                    } 
                }
                printf("================ REPORTE NOTIFICACIONES PROFESOR ================\n");
                if (alertasProf == 0) {
                    printf("Ningun Alumno ha excedido ni esta a punto de exceder el limite de faltas\n");
                } else {
                    printf("ATENCION: hay %d alumno(s) que requieren aviso:\n", alertasProf);
                    for (i = 1; i <= numAlumnos[m]; i++) {
                        margen = calcularMargen(faltasMax[m], faltas[m][i]);
                        if (margen <= 1) {
                            printf("* %s (No. de Cuenta: %s)  -> %s\n", nombres[m][i], cuentas[m][i], obtenerNotificacion(faltas[m][i], faltasMax[m], 2));
                        }  
                    }
                }
                Pausa("Presiona Enter para volver al submenu...");
                break;
            default:  
                printf("ERROR: Ingresa un valor valido\n");
                Pausa("Presiona Enter para volver al submenu...");
                break;     
        }    
    } while (op != 0);
}

// MODULO DE CARGA Y LECTURA DE ARCHIVOS
void guardarCSV(void)
{
    FILE *f = fopen(ARCHIVO, "w");
    if (f == NULL)
    {
        printf("ERROR: no se pudo guardar %s\n", ARCHIVO);
        return;
    }

    for (int m = 0; m < numMaterias; m++) // recorre todas las materias registradas
    {
        fprintf(f, "Materia,\"%s\"\n", materia[m]); 
        fprintf(f, "Profesor,\"%s\"\n", profesor[m]);
        fprintf(f, "Dias por semana,%d\n", dias[m]);
        fprintf(f, "Horas por dia,%d\n", horas[m]);
        fprintf(f, "Total de clases,%d\n", totalClases[m]);
        fprintf(f, "Asistencia minima %%,%.0f\n", minimo);
        fprintf(f, "Faltas maximas,%d\n", faltasMax[m]);
        fprintf(f, "Clases impartidas,%d\n\n", clasesImpartidas[m]);

        fprintf(f, "No.,Cuenta,Nombre");
        for (int c = 1; c <= clasesImpartidas[m]; c++)
        {
            fprintf(f, ",Clase %d", c);
        }
        fprintf(f, ",Asistencias,Faltas,Porcentaje,Estado\n");

        for (int i = 1; i <= numAlumnos[m]; i++) // recorre todos los alumnos de la materia m
        {
            int asist = clasesImpartidas[m] - faltas[m][i];

            fprintf(f, "%d,=\"%s\",\"%s\"", listas[m][i], cuentas[m][i], nombres[m][i]);
            for (int c = 1; c <= clasesImpartidas[m]; c++)
            {
                fprintf(f, ",%d", registro[m][i][c]);
            }
            fprintf(f, ",%d,%d,", asist, faltas[m][i]);

            if (clasesImpartidas[m] > 0)
            {
                fprintf(f, "%.2f,\"%s\"",
                        CalcularPorcentaje(asist, clasesImpartidas[m]),
                        obtenerNotificacion(faltas[m][i], faltasMax[m], 2));
            }
            else
            {
                fprintf(f, ","); // porcentaje y estado vacios
            }

            fprintf(f, "\n");
        }
        fprintf(f, "\n"); // linea en blanco entre materias
    }
    fclose(f);
}

void cargarCSV(void)
{
    char linea[512];
    FILE *f = fopen(ARCHIVO, "r");
    if (f == NULL)
    {
        return; // si no existe el archivo, no hace nada
    }

    int m = -1; // indice de la materia actual
    int leyendoAlumnos = 0;
    int v, usados;

    while (fgets(linea, sizeof(linea), f)) // lee una linea del archivo
    {
        char *p = linea;
        if ((unsigned char)p[0] == 0xEF)
        {
            p += 3; // salta el BOM
        }
        p[strcspn(p, "\r\n")] = '\0';

        if (p[0] == '\0') // linea en blanco: termina la tabla
        {
            leyendoAlumnos = 0;
            continue;
        }

        if (strncmp(p, "Materia,", 8) == 0) // encabezado de una nueva materia
        {
            if (numMaterias >= MAX_MATERIAS)
            {
                break;
            }
            m = numMaterias++;
            sscanf(p, "Materia,\"%99[^\"]\"", materia[m]); // lee el nombre de la materia entre comillas
        }
        else if (m < 0)
        {
            continue; // si no se ha leido ninguna materia, ignora las lineas hasta encontrar una
        }
        else if (strncmp(p, "Profesor,", 9) == 0) // encabezado del profesor de la materia
        {
            sscanf(p, "Profesor,\"%99[^\"]\"", profesor[m]);
        }
        else if (strncmp(p, "Dias por semana,", 16) == 0) // encabezado de los dias por semana
        {
            sscanf(p, "Dias por semana,%d", &dias[m]);
        }
        else if (strncmp(p, "Horas por dia,", 14) == 0) // encabezado de las horas por dia
        {
            sscanf(p, "Horas por dia,%d", &horas[m]);
        }
        else if (strncmp(p, "Total de clases,", 16) == 0) // encabezado del total de clases
        {
            sscanf(p, "Total de clases,%d", &totalClases[m]);
            faltasMax[m] = calcularFaltasMaximas(totalClases[m], minimo);
        }
        else if (strncmp(p, "Clases impartidas,", 18) == 0) // encabezado de las clases impartidas
        {
            sscanf(p, "Clases impartidas,%d", &clasesImpartidas[m]);
        }
        else if (strncmp(p, "No.,", 4) == 0) // encabezado de la tabla de alumnos
        {
            leyendoAlumnos = 1; // encabezado de la tabla de alumnos
        }
        else if (leyendoAlumnos) // lee los datos de un alumno
        {
            int n, i = numAlumnos[m] + 1;

            if (i > MAX_ALUMNOS)
            {
                continue; // si ya se alcanzo el maximo de alumnos, ignora la linea
            }

            if (sscanf(p, "%*d,=\"%10[^\"]\",\"%99[^\"]\"%n",cuentas[m][i], nombres[m][i], &n) < 2)
            {
                continue; // si no se pudo leer la cuenta y el nombre, ignora la linea
            }

            numAlumnos[m] = i;
            listas[m][i] = i;
            p += n;

            for (int c = 1; c <= clasesImpartidas[m]; c++) // lee las asistencias de cada clase
            {
                if (sscanf(p, ",%d%n", &v, &usados) != 1)
                {
                    break;
                }
                registro[m][i][c] = v;
                if (v == 0)
                {
                    faltas[m][i]++;
                }
                p += usados;
            }
        }
    }
    fclose(f);
    mActual = 0;
}

// PORTADA DEL PROYECTO EN EL CoDIGO
void portadaProyecto(void)
{
    system(LIMPIAR);
    printf("====================================================================\n");
    printf("            UNIVERSIDAD NACIONAL AUTONOMA DE MEXICO\n");
    printf("                    FACULTAD DE INGENIERIA\n");
    printf("                 Division de Ciencias Basicas\n");
    printf("                   Pensamiento computacional\n");
    printf("                      Semestre 2027-1\n");
    printf("====================================================================\n\n");
    printf("          SISTEMA INTEGRADO DE REGISTRO DE ASISTENCIA\n\n");
    printf("  Tematica:   Educacion\n");
    printf("  Profesora:  Ing. Castillo Corona Dulce Monica\n");
    printf("  Grupo: 04            Equipo: 1\n");
    printf("  Fecha de entrega: 11 de Diciembre del 2026\n\n");
    printf("  Integrantes:\n");
    printf("    - Aguilar Díaz Adair Leonardo 324048852\n");
    printf("    - Chavelas Ortiz Gabriela Itandehui 320155419\n");
    printf("    - Corchado Gil Luis Fernando 324303894\n");
    printf("    - Gomez Garcia Julieta Lissete 324103838\n");
    printf("    - Lopez Barcenas Ariadna 324064300\n");
    printf("    - Manrique Lazaro Jesus Emiliano 324205200\n");
    printf("    - Moreno Hernandez Emiliano 324276088\n");
    printf("    - Rodriguez Gomez Dulce Giovanna 324053960\n");
    printf("    - Valdez Rojas Ixchel Estrella 324123676\n");
    printf("    - Velazquez Hurtado Kelly Citlally 324158333\n");
    printf("    - Zurita Navarrete Elizabeth 324302055\n");
    printf("====================================================================\n\n");
    Pausa("Presiona ENTER para iniciar el programa...");
  
}


// MODULO PRINCIPAL
int main(void) 
{
    int M1, confirmar;
    int m; 
    cargarCSV(); // Carga los datos del archivo CSV al iniciar el programa
    portadaProyecto(); // Muestra la portada del proyecto al iniciar el programa
    do
    {
        m = mActual; // Materia actual
        printf("================ SISTEMA DE INASISTENCIAS ================\n");
        printf(" Materias registradas: %d de %d \n", numMaterias, MAX_MATERIAS);
        if (numMaterias > 0)
        {
            printf(" Materia actual: %s | Alumnos registrados: %d\n", materia[m], numAlumnos[m]);
        } else
        {
            printf(" Materia actual: (ninguna).\n");
        }
        printf("------------------------------------------------\n");
        printf(" 1. Registrar cambios (altas y bajas)\n");
        printf(" 2. Asistencias\n");
        printf(" 3. Generar reporte de asistencias\n");
        printf(" 4. Elegir materia\n");
        printf(" 0. Salir\n");
        printf("================================================\n");
        M1 = pedirRango("Ingrese una opcion: ", 0, 4);
        system(LIMPIAR);
        switch (M1)
        {
            case 1:
                cambio();
                break;
            case 2:
                if (numMaterias == 0)
                {
                    printf("ERROR: primero da de alta la materia.\n");
                } else
                {
                    if (numAlumnos[m] == 0)
                    {
                        printf("ERROR: no hay alumnos registrados, dalos de alta.\n");
                    } else
                    {
                        if (clasesImpartidas[m] >= totalClases[m])
                        {
                            printf("ERROR: ya registraste las %d clase del semestre\n", totalClases[m]);
                        } else
                        {
                            RegistrarAsistencia(m);
                        }
                    }
                }
                break;
            case 3:
                if (numMaterias == 0)
                {
                    printf("ERROR: primero da de alta la materia.\n");
                } else
                {
                    if (numAlumnos[m] == 0)
                    {
                        printf("ERROR: no hay alumnos registrados, dalos de alta.\n");
                    } else
                    {
                        if (clasesImpartidas[m] == 0)
                        {
                            printf("ERROR: No se ha registrado ninguna clase\n");
                        } else
                        {
                            ReporteAsistencias(m);
                        }
                    }
                }
                break;
            case 4:
                elegirMateria();
                break;
            case 0:
                confirmar = pedirRango("Seguro que deseas salir? (1 = Si, salir / 0 = no, volver al menu): ", 0, 1);
                if (confirmar != 1)
                {
                    M1 = -1;
                }
                break;
            default:
                printf("Opcion invalida. Intente nuevamente.\n");
        }
    } while (M1 != 0);

    return 0;
}