#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

int main(int argc, char *argv[]) {
    int n, inf, sup;
    pid_t pidC;
    int status;
    int suma = 0;
    int aleatorio;
    pid_t *pids;

    // Validar argumentos
    if (argc != 4) {
        fprintf(stderr, "Uso: %s n inf sup\n", argv[0]);
        exit(1);
    }

    n = atoi(argv[1]);
    inf = atoi(argv[2]);
    sup = atoi(argv[3]);

    // Validar parámetros
    if (n <= 0) {
        fprintf(stderr, "Error: n debe ser mayor que 0\n");
        exit(1);
    }

    if (inf >= sup) {
        fprintf(stderr, "Error: inf debe ser menor que sup\n");
        exit(1);
    }

    // Asignar memoria para almacenar los PIDs de los hijos
    pids = (pid_t *)malloc(n * sizeof(pid_t));
    if (pids == NULL) {
        perror("Error en malloc");
        exit(1);
    }

    pid_t padre_pid = getpid();

    // Crear n hijos
    for (int i = 0; i < n; i++) {
        pidC = fork();

        if (pidC == -1) {
            perror("Error en fork");
            exit(1);
        }

        if (pidC == 0) {
            // Código del hijo
            // Inicializar generador de números aleatorios en el hijo con seed única
            srand(time(NULL) + getpid());
            aleatorio = inf + (rand() % (sup - inf + 1));
            printf("Hijo: PID = %d, valor aleatorio calculado %d\n", getpid(), aleatorio);
            
            // Dormir el número de segundos igual al aleatorio
            sleep(aleatorio);
            
            // Terminar con el número aleatorio como código de salida
            exit(aleatorio);
        } else {
            // Código del padre
            printf("Entrada padre %d, al crear HIJO %d, iter %d\n", padre_pid, pidC, i);
            // Guardar el PID del hijo
            pids[i] = pidC;
        }
    }

    // Esperar a los hijos en el orden en que fueron creados usando waitpid()
    for (int i = 0; i < n; i++) {
        pidC = waitpid(pids[i], &status, 0);
        
        if (pidC != -1) {
            // Extraer el código de salida del hijo
            aleatorio = WEXITSTATUS(status);
            printf("PADRE de PID = %d, HIJO de PID = %d terminado, st = %d\n", 
                   padre_pid, pidC, aleatorio);
            suma += aleatorio;
        }
    }

    printf("La suma es %d\n", suma);

    // Liberar memoria
    free(pids);

    return 0;
}
