#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Definicion de las estructuras para los alumnos
struct Alumno {
    char nombre[50];
    int matricula;
    float notaTareas;              // Suma de todas las tareas
    float notaExamenes;            // Suma de todos los examenes
    float notaPracticasLaboratorio; // Suma de todas las practicas
    float notaProyectoFinal;       // Calificacion del proyecto
    float notaPortafolio;          // Calificacion del portafolio
    float promedio;                // Porcentaje total
    float promedioFinal;           // Calificacion en escala 1-10
};

// Variables globales para el numero de actividades
int numTareas = 0;
int numExamenes = 0;
int numPracticas = 0;

// Declaracion de funciones
void definirCantidadActividades();
void registro(int numeroEstudiantes);
void generarTablaExcel(struct Alumno alumnos[], int cantidad);
void generarTablaOrdenada(struct Alumno alumnos[], int cantidad);
void ordenarPorPromedio(struct Alumno alumnos[], int cantidad);
float validarCalificacion(float calificacion, const char *rubro, int numero);
float convertirAPromedio10(float porcentajeTotal);
float redondearCalificacion(float calificacion);
void guardarTablaEnArchivo(struct Alumno alumnos[], int cantidad);

// Variable global para almacenar los alumnos registrados
struct Alumno *alumnosRegistrados = NULL;
int totalAlumnos = 0;

// Funcion para definir la cantidad de cada tipo de actividad
void definirCantidadActividades() {
    printf("\n=== DEFINICION DE CANTIDAD DE ACTIVIDADES ===\n\n");
    
    printf("Ingrese cuantas tareas seran evaluadas: ");
    scanf("%d", &numTareas);
    while(numTareas < 0) {
        printf("ERROR: La cantidad no puede ser negativa\n");
        printf("Ingrese cuantas tareas seran evaluadas: ");
        scanf("%d", &numTareas);
    }
    
    printf("Ingrese cuantos examenes seran evaluados: ");
    scanf("%d", &numExamenes);
    while(numExamenes < 0) {
        printf("ERROR: La cantidad no puede ser negativa\n");
        printf("Ingrese cuantos examenes seran evaluados: ");
        scanf("%d", &numExamenes);
    }
    
    printf("Ingrese cuantas practicas de laboratorio seran evaluadas: ");
    scanf("%d", &numPracticas);
    while(numPracticas < 0) {
        printf("ERROR: La cantidad no puede ser negativa\n");
        printf("Ingrese cuantas practicas de laboratorio seran evaluadas: ");
        scanf("%d", &numPracticas);
    }
    
    printf("\nResumen de actividades:\n");
    printf("- Tareas: %d\n", numTareas);
    printf("- Examenes: %d\n", numExamenes);
    printf("- Practicas de laboratorio: %d\n", numPracticas);
    printf("- Proyecto final: 1\n");
    printf("- Portafolio de evidencias: 1\n");
    
    // Limpiar buffer
    while(getchar() != '\n');
}

// Funcion para validar que la calificacion este entre 0 y 10
float validarCalificacion(float calificacion, const char *rubro, int numero) {
    while(calificacion < 0 || calificacion > 10) {
        printf("ERROR: La calificacion para %s #%d debe estar entre 0 y 10\n", rubro, numero);
        printf("Ingrese nuevamente la calificacion: ");
        scanf("%f", &calificacion);
    }
    return calificacion;
}

// Funcion para convertir porcentaje total a calificacion de 1-10
float convertirAPromedio10(float porcentajeTotal) {
    // La calificacion maxima seria 100% = 10, 10% = 1
    return (porcentajeTotal / 10.0);
}

// Funcion para redondear calificaciones segun las reglas especificadas
float redondearCalificacion(float calificacion) {
    // Si la calificacion es menor que 5, se redondea a 5
    if(calificacion < 5.0) {
        return 5.0;
    }
    
    // Reglas de redondeo para calificaciones mayores o iguales a 5
    if(calificacion >= 5.01 && calificacion <= 5.49) {
        return 5.0;
    }
    else if(calificacion >= 5.50 && calificacion <= 5.99) {
        return 6.0;
    }
    else if(calificacion >= 6.01 && calificacion <= 6.49) {
        return 6.0;
    }
    else if(calificacion >= 6.50 && calificacion <= 6.99) {
        return 7.0;
    }
    else if(calificacion >= 7.01 && calificacion <= 7.49) {
        return 7.0;
    }
    else if(calificacion >= 7.50 && calificacion <= 7.99) {
        return 8.0;
    }
    else if(calificacion >= 8.01 && calificacion <= 8.49) {
        return 8.0;
    }
    else if(calificacion >= 8.50 && calificacion <= 8.99) {
        return 9.0;
    }
    else if(calificacion >= 9.01 && calificacion <= 9.49) {
        return 9.0;
    }
    else if(calificacion >= 9.50 && calificacion <= 9.99) {
        return 10.0;
    }
    else if(calificacion == 10.0) {
        return 10.0;
    }
    
    return calificacion; // En caso de que no entre en ninguna regla
}

// Funcion para registrar los datos de los alumnos
void registro(int numeroEstudiantes) {
    
    // Asignar memoria para el arreglo de alumnos
    alumnosRegistrados = (struct Alumno*)malloc(numeroEstudiantes * sizeof(struct Alumno));
    totalAlumnos = numeroEstudiantes;
    
    printf("\n=== REGISTRO DE ALUMNOS ===\n\n");
    printf("NOTA: Cada calificacion debe estar en escala 0-10\n");
    printf("Las calificaciones se convertiran a porcentajes con los siguientes pesos:\n");
    printf("- Tareas: 20%% total (repartido entre %d tareas)\n", numTareas);
    printf("- Examenes: 20%% total (repartido entre %d examenes)\n", numExamenes);
    printf("- Practicas de Laboratorio: 20%% total (repartido entre %d practicas)\n", numPracticas);
    printf("- Proyecto Final: 20%%\n");
    printf("- Portafolio de Evidencias: 20%%\n");
    printf("Total: 100%%\n");
    printf("\nNOTA DE REDONDEO:\n");
    printf("- Calificaciones menores a 5 se redondean a 5\n");
    printf("- 5.01 a 5.49 se redondean a 5\n");
    printf("- 5.50 a 5.99 se redondean a 6\n");
    printf("- 6.01 a 6.49 se redondean a 6\n");
    printf("- 6.50 a 6.99 se redondean a 7\n");
    printf("- y asi sucesivamente...\n\n");
    
    // Solicitar datos para cada alumno
    for(int i = 0; i < numeroEstudiantes; i++) {
        float sumaTareas = 0;
        float sumaExamenes = 0;
        float sumaPracticas = 0;
        float calificacion;
        
        printf("--- Datos del alumno #%d ---\n", i + 1);
        
        // Solicitar nombre
        printf("Ingrese el nombre del alumno: ");
        fgets(alumnosRegistrados[i].nombre, 50, stdin);
        
        // Eliminar el salto de linea que fgets captura
        alumnosRegistrados[i].nombre[strcspn(alumnosRegistrados[i].nombre, "\n")] = 0;
        
        // Solicitar matricula
        printf("Ingrese la matricula del alumno (9 digitos): ");
        scanf("%d", &alumnosRegistrados[i].matricula);
        
        // Registrar calificaciones de tareas
        if(numTareas > 0) {
            printf("\n--- CALIFICACIONES DE TAREAS ---\n");
            for(int t = 1; t <= numTareas; t++) {
                printf("Ingrese la calificacion de la tarea #%d (0-10): ", t);
                scanf("%f", &calificacion);
                calificacion = validarCalificacion(calificacion, "tarea", t);
                calificacion = redondearCalificacion(calificacion);
                sumaTareas += calificacion;
            }
        }
        
        // Registrar calificaciones de examenes
        if(numExamenes > 0) {
            printf("\n--- CALIFICACIONES DE EXAMENES ---\n");
            for(int e = 1; e <= numExamenes; e++) {
                printf("Ingrese la calificacion del examen #%d (0-10): ", e);
                scanf("%f", &calificacion);
                calificacion = validarCalificacion(calificacion, "examen", e);
                calificacion = redondearCalificacion(calificacion);
                sumaExamenes += calificacion;
            }
        }
        
        // Registrar calificaciones de practicas
        if(numPracticas > 0) {
            printf("\n--- CALIFICACIONES DE PRACTICAS DE LABORATORIO ---\n");
            for(int p = 1; p <= numPracticas; p++) {
                printf("Ingrese la calificacion de la practica #%d (0-10): ", p);
                scanf("%f", &calificacion);
                calificacion = validarCalificacion(calificacion, "practica", p);
                calificacion = redondearCalificacion(calificacion);
                sumaPracticas += calificacion;
            }
        }
        
        // Registrar calificacion del proyecto final
        printf("\n--- CALIFICACION DEL PROYECTO FINAL ---\n");
        printf("Ingrese la calificacion del proyecto final (0-10): ");
        scanf("%f", &alumnosRegistrados[i].notaProyectoFinal);
        alumnosRegistrados[i].notaProyectoFinal = validarCalificacion(alumnosRegistrados[i].notaProyectoFinal, "proyecto final", 1);
        alumnosRegistrados[i].notaProyectoFinal = redondearCalificacion(alumnosRegistrados[i].notaProyectoFinal);
        
        // Registrar calificacion del portafolio de evidencias
        printf("\n--- CALIFICACION DEL PORTAFOLIO DE EVIDENCIAS ---\n");
        printf("Ingrese la calificacion del portafolio de evidencias (0-10): ");
        scanf("%f", &alumnosRegistrados[i].notaPortafolio);
        alumnosRegistrados[i].notaPortafolio = validarCalificacion(alumnosRegistrados[i].notaPortafolio, "portafolio", 1);
        alumnosRegistrados[i].notaPortafolio = redondearCalificacion(alumnosRegistrados[i].notaPortafolio);
        
        // Calcular porcentajes
        float porcentajeTareas = 0;
        float porcentajeExamenes = 0;
        float porcentajePracticas = 0;
        float porcentajeProyecto = 0;
        float porcentajePortafolio = 0;
        float porcentajeTotal = 0;
        
        // Calcular porcentaje de tareas (maximo 20%)
        if(numTareas > 0) {
            float promedioTareas = sumaTareas / numTareas;
            porcentajeTareas = (promedioTareas * 20.0) / 10.0; // Convertir a porcentaje del 20%
        }
        
        // Calcular porcentaje de examenes (maximo 20%)
        if(numExamenes > 0) {
            float promedioExamenes = sumaExamenes / numExamenes;
            porcentajeExamenes = (promedioExamenes * 20.0) / 10.0; // Convertir a porcentaje del 20%
        }
        
        // Calcular porcentaje de practicas (maximo 20%)
        if(numPracticas > 0) {
            float promedioPracticas = sumaPracticas / numPracticas;
            porcentajePracticas = (promedioPracticas * 20.0) / 10.0; // Convertir a porcentaje del 20%
        }
        
        // Calcular porcentaje del proyecto (maximo 20%)
        porcentajeProyecto = (alumnosRegistrados[i].notaProyectoFinal * 20.0) / 10.0; // Convertir a porcentaje del 20%
        
        // Calcular porcentaje del portafolio (maximo 20%)
        porcentajePortafolio = (alumnosRegistrados[i].notaPortafolio * 20.0) / 10.0; // Convertir a porcentaje del 20%
        
        // Guardar las calificaciones promedio
        alumnosRegistrados[i].notaTareas = (numTareas > 0) ? (sumaTareas / numTareas) : 0;
        alumnosRegistrados[i].notaExamenes = (numExamenes > 0) ? (sumaExamenes / numExamenes) : 0;
        alumnosRegistrados[i].notaPracticasLaboratorio = (numPracticas > 0) ? (sumaPracticas / numPracticas) : 0;
        
        // Redondear las calificaciones promedio
        alumnosRegistrados[i].notaTareas = redondearCalificacion(alumnosRegistrados[i].notaTareas);
        alumnosRegistrados[i].notaExamenes = redondearCalificacion(alumnosRegistrados[i].notaExamenes);
        alumnosRegistrados[i].notaPracticasLaboratorio = redondearCalificacion(alumnosRegistrados[i].notaPracticasLaboratorio);
        
        // Calcular porcentaje total
        porcentajeTotal = porcentajeTareas + porcentajeExamenes + porcentajePracticas + 
                         porcentajeProyecto + porcentajePortafolio;
        
        // Asegurar que no exceda 100%
        if(porcentajeTotal > 100.0) {
            porcentajeTotal = 100.0;
        }
        
        // Guardar los porcentajes
        alumnosRegistrados[i].promedio = porcentajeTotal;
        
        // Convertir a calificacion de 1-10
        float calificacionSinRedondear = convertirAPromedio10(porcentajeTotal);
        
        // Aplicar redondeo a la calificacion final
        alumnosRegistrados[i].promedioFinal = redondearCalificacion(calificacionSinRedondear);
        
        // Limpiar el buffer de entrada
        while(getchar() != '\n');
        
        printf("\n");
    }
    
    // Mostrar los datos registrados
    printf("\n=== DATOS REGISTRADOS ===\n");
    for(int i = 0; i < numeroEstudiantes; i++) {
        printf("\n--- Alumno #%d ---\n", i + 1);
        printf("Nombre: %s\n", alumnosRegistrados[i].nombre);
        printf("Matricula: %d\n", alumnosRegistrados[i].matricula);
        
        if(numTareas > 0) {
            printf("Promedio de tareas (redondeado): %.2f/10\n", alumnosRegistrados[i].notaTareas);
        }
        if(numExamenes > 0) {
            printf("Promedio de examenes (redondeado): %.2f/10\n", alumnosRegistrados[i].notaExamenes);
        }
        if(numPracticas > 0) {
            printf("Promedio de practicas (redondeado): %.2f/10\n", alumnosRegistrados[i].notaPracticasLaboratorio);
        }
        
        printf("Calificacion proyecto final (redondeada): %.2f/10\n", alumnosRegistrados[i].notaProyectoFinal);
        printf("Calificacion portafolio (redondeada): %.2f/10\n", alumnosRegistrados[i].notaPortafolio);
        printf("Porcentaje total: %%%2.2f\n", alumnosRegistrados[i].promedio);
        printf("Calificacion final (redondeada 1-10): %2.2f\n", alumnosRegistrados[i].promedioFinal);
    }
}

// Funcion para generar tabla tipo Excel (matriz con todos los datos)
void generarTablaExcel(struct Alumno alumnos[], int cantidad) {
    printf("\n=== TABLA EXCEL DE CALIFICACIONES ===\n\n");
    
    // Encabezados de la tabla
    printf("+----------------------+-----------+");
    if(numTareas > 0) printf("----------+");
    if(numExamenes > 0) printf("----------+");
    if(numPracticas > 0) printf("---------------------------+");
    printf("------------------+----------------+----------+------------------+\n");
    
    printf("| Nombre               | Matricula |");
    if(numTareas > 0) printf(" Tareas   |");
    if(numExamenes > 0) printf(" Examenes |");
    if(numPracticas > 0) printf(" Practicas de Laboratorio |");
    printf(" Proyecto Final   | Portafolio     | Total %%  | Calificacion (10)|\n");
    
    printf("+----------------------+-----------+");
    if(numTareas > 0) printf("----------+");
    if(numExamenes > 0) printf("----------+");
    if(numPracticas > 0) printf("---------------------------+");
    printf("------------------+----------------+----------+------------------+\n");
    
    // Datos de cada alumno
    for(int i = 0; i < cantidad; i++) {
        printf("| %-20s | %9d |", alumnos[i].nombre, alumnos[i].matricula);
        
        if(numTareas > 0) printf(" %8.2f |", alumnos[i].notaTareas);
        if(numExamenes > 0) printf(" %8.2f |", alumnos[i].notaExamenes);
        if(numPracticas > 0) printf(" %25.2f |", alumnos[i].notaPracticasLaboratorio);
        
        printf(" %16.2f | %14.2f | %8.2f | %16.2f |\n",
               alumnos[i].notaProyectoFinal,
               alumnos[i].notaPortafolio,
               alumnos[i].promedio,
               alumnos[i].promedioFinal);
    }
    
    printf("+----------------------+-----------+");
    if(numTareas > 0) printf("----------+");
    if(numExamenes > 0) printf("----------+");
    if(numPracticas > 0) printf("---------------------------+");
    printf("------------------+----------------+----------+------------------+\n");
    
    printf("\nNOTA: Todas las calificaciones ya estan redondeadas segun las reglas establecidas.\n");
}

// Funcion para ordenar alumnos por calificacion final (de mayor a menor)
void ordenarPorPromedio(struct Alumno alumnos[], int cantidad) {
    struct Alumno temp;
    
    for(int i = 0; i < cantidad - 1; i++) {
        for(int j = i + 1; j < cantidad; j++) {
            if(alumnos[i].promedioFinal < alumnos[j].promedioFinal) {
                // Intercambiar los alumnos
                temp = alumnos[i];
                alumnos[i] = alumnos[j];
                alumnos[j] = temp;
            }
        }
    }
}

// Funcion para generar tabla ordenada por calificacion final
void generarTablaOrdenada(struct Alumno alumnos[], int cantidad) {
    // Crear una copia del arreglo para no modificar el original
    struct Alumno *alumnosCopia = (struct Alumno*)malloc(cantidad * sizeof(struct Alumno));
    
    for(int i = 0; i < cantidad; i++) {
        alumnosCopia[i] = alumnos[i];
    }
    
    // Ordenar la copia por calificacion final
    ordenarPorPromedio(alumnosCopia, cantidad);
    
    printf("\n=== TABLA ORDENADA POR CALIFICACION (Mayor a Menor) ===\n\n");
    printf("+-------+----------------------+------------+------------------+\n");
    printf("| Pos.  | Nombre               | Matricula  | Calificacion (10)|\n");
    printf("+-------+----------------------+------------+------------------+\n");
    
    for(int i = 0; i < cantidad; i++) {
        printf("| %5d | %-20s | %10d | %16.2f |\n", 
               i + 1, 
               alumnosCopia[i].nombre, 
               alumnosCopia[i].matricula, 
               alumnosCopia[i].promedioFinal);
    }
    
    printf("+-------+----------------------+------------+------------------+\n");
    
    // Calcular promedio del grupo
    float sumaPromedios = 0;
    for(int i = 0; i < cantidad; i++) {
        sumaPromedios += alumnosCopia[i].promedioFinal;
    }
    float promedioGrupo = sumaPromedios / cantidad;
    
    // Mostrar promedio del grupo
    printf("+------------------------------------------------+------------------+\n");
    printf("| PROMEDIO DEL GRUPO                            | %16.2f |\n", promedioGrupo);
    printf("+------------------------------------------------+------------------+\n");
    
    // Liberar memoria
    free(alumnosCopia);
}

// Funcion para guardar la tabla en un archivo de texto
void guardarTablaEnArchivo(struct Alumno alumnos[], int cantidad) {
    char nombreArchivo[100];
    char nombreArchivoCompleto[110]; // Para agregar .txt si no lo tiene
    
    printf("\nIngrese el nombre del archivo para guardar la tabla: ");
    scanf("%s", nombreArchivo);
    
    // Concatenar .txt si no lo tiene
    if(strstr(nombreArchivo, ".txt") == NULL) {
        sprintf(nombreArchivoCompleto, "%s.txt", nombreArchivo);
    } else {
        strcpy(nombreArchivoCompleto, nombreArchivo);
    }
    
    // Abrir el archivo en modo escritura
    FILE *archivo = fopen(nombreArchivoCompleto, "w");
    
    if(archivo == NULL) {
        printf("Error al crear el archivo.\n");
        return;
    }
    
    // Escribir informacion de actividades en el archivo
    fprintf(archivo, "=== INFORMACION DE ACTIVIDADES ===\n");
    fprintf(archivo, "- Tareas: %d\n", numTareas);
    fprintf(archivo, "- Examenes: %d\n", numExamenes);
    fprintf(archivo, "- Practicas de laboratorio: %d\n", numPracticas);
    fprintf(archivo, "- Proyecto final: 1\n");
    fprintf(archivo, "- Portafolio de evidencias: 1\n\n");
    
    // Escribir tabla Excel en el archivo
    fprintf(archivo, "=== TABLA EXCEL DE CALIFICACIONES ===\n\n");
    
    // Encabezados de la tabla
    fprintf(archivo, "+----------------------+-----------+");
    if(numTareas > 0) fprintf(archivo, "----------+");
    if(numExamenes > 0) fprintf(archivo, "----------+");
    if(numPracticas > 0) fprintf(archivo, "---------------------------+");
    fprintf(archivo, "------------------+----------------+----------+------------------+\n");
    
    fprintf(archivo, "| Nombre               | Matricula |");
    if(numTareas > 0) fprintf(archivo, " Tareas   |");
    if(numExamenes > 0) fprintf(archivo, " Examenes |");
    if(numPracticas > 0) fprintf(archivo, " Practicas de Laboratorio |");
    fprintf(archivo, " Proyecto Final   | Portafolio     | Total %%  | Calificacion (10)|\n");
    
    fprintf(archivo, "+----------------------+-----------+");
    if(numTareas > 0) fprintf(archivo, "----------+");
    if(numExamenes > 0) fprintf(archivo, "----------+");
    if(numPracticas > 0) fprintf(archivo, "---------------------------+");
    fprintf(archivo, "------------------+----------------+----------+------------------+\n");
    
    // Escribir datos de cada alumno en el archivo
    for(int i = 0; i < cantidad; i++) {
        fprintf(archivo, "| %-20s | %9d |", alumnos[i].nombre, alumnos[i].matricula);
        
        if(numTareas > 0) fprintf(archivo, " %8.2f |", alumnos[i].notaTareas);
        if(numExamenes > 0) fprintf(archivo, " %8.2f |", alumnos[i].notaExamenes);
        if(numPracticas > 0) fprintf(archivo, " %25.2f |", alumnos[i].notaPracticasLaboratorio);
        
        fprintf(archivo, " %16.2f | %14.2f | %8.2f | %16.2f |\n",
               alumnos[i].notaProyectoFinal,
               alumnos[i].notaPortafolio,
               alumnos[i].promedio,
               alumnos[i].promedioFinal);
    }
    
    fprintf(archivo, "+----------------------+-----------+");
    if(numTareas > 0) fprintf(archivo, "----------+");
    if(numExamenes > 0) fprintf(archivo, "----------+");
    if(numPracticas > 0) fprintf(archivo, "---------------------------+");
    fprintf(archivo, "------------------+----------------+----------+------------------+\n");
    
    // Escribir tambien la tabla ordenada
    fprintf(archivo, "\n\n=== TABLA ORDENADA POR CALIFICACION (Mayor a Menor) ===\n\n");
    fprintf(archivo, "+-------+----------------------+------------+------------------+\n");
    fprintf(archivo, "| Pos.  | Nombre               | Matricula  | Calificacion (10)|\n");
    fprintf(archivo, "+-------+----------------------+------------+------------------+\n");
    
    // Crear una copia para ordenar
    struct Alumno *alumnosCopia = (struct Alumno*)malloc(cantidad * sizeof(struct Alumno));
    for(int i = 0; i < cantidad; i++) {
        alumnosCopia[i] = alumnos[i];
    }
    ordenarPorPromedio(alumnosCopia, cantidad);
    
    for(int i = 0; i < cantidad; i++) {
        fprintf(archivo, "| %5d | %-20s | %10d | %16.2f |\n", 
               i + 1, 
               alumnosCopia[i].nombre, 
               alumnosCopia[i].matricula, 
               alumnosCopia[i].promedioFinal);
    }
    
    fprintf(archivo, "+-------+----------------------+------------+------------------+\n");
    
    // Calcular y escribir promedio del grupo
    float sumaPromedios = 0;
    for(int i = 0; i < cantidad; i++) {
        sumaPromedios += alumnosCopia[i].promedioFinal;
    }
    float promedioGrupo = sumaPromedios / cantidad;
    
    fprintf(archivo, "+------------------------------------------------+------------------+\n");
    fprintf(archivo, "| PROMEDIO DEL GRUPO                            | %16.2f |\n", promedioGrupo);
    fprintf(archivo, "+------------------------------------------------+------------------+\n");
    
    // Escribir nota sobre redondeo
    fprintf(archivo, "\nNOTA DE REDONDEO APLICADO:\n");
    fprintf(archivo, "- Calificaciones menores a 5 se redondean a 5\n");
    fprintf(archivo, "- 5.01 a 5.49 se redondean a 5\n");
    fprintf(archivo, "- 5.50 a 5.99 se redondean a 6\n");
    fprintf(archivo, "- 6.01 a 6.49 se redondean a 6\n");
    fprintf(archivo, "- 6.50 a 6.99 se redondean a 7\n");
    fprintf(archivo, "- 7.01 a 7.49 se redondean a 7\n");
    fprintf(archivo, "- 7.50 a 7.99 se redondean a 8\n");
    fprintf(archivo, "- 8.01 a 8.49 se redondean a 8\n");
    fprintf(archivo, "- 8.50 a 8.99 se redondean a 9\n");
    fprintf(archivo, "- 9.01 a 9.49 se redondean a 9\n");
    fprintf(archivo, "- 9.50 a 9.99 se redondean a 10\n");
    
    // Cerrar el archivo
    fclose(archivo);
    free(alumnosCopia);
    
    printf("Tabla guardada exitosamente en el archivo: %s\n", nombreArchivoCompleto);
}

// Funcion principal
int main() {
    int Estudiantes;
    
    // Primero definir la cantidad de actividades
    definirCantidadActividades();
    
    printf("\nIngrese el numero de estudiantes: ");
    scanf("%d", &Estudiantes);
    while(getchar() != '\n'); // Limpiar buffer
    
    // Llamar a la funcion de registro
    registro(Estudiantes);
    
    // Generar la tabla tipo Excel
    if(alumnosRegistrados != NULL) {
        generarTablaExcel(alumnosRegistrados, totalAlumnos);
        
        // Generar la tabla ordenada por calificacion
        generarTablaOrdenada(alumnosRegistrados, totalAlumnos);
        
        // Preguntar si desea guardar en archivo
        char respuesta;
        printf("\n¿Desea guardar la tabla en un archivo de texto? (s/n): ");
        scanf(" %c", &respuesta);
        
        if(respuesta == 's' || respuesta == 'S') {
            guardarTablaEnArchivo(alumnosRegistrados, totalAlumnos);
        }
    }
    
    // Liberar memoria
    if(alumnosRegistrados != NULL) {
        free(alumnosRegistrados);
    }
    
    return 0;
}

