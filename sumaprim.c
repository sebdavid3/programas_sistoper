#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

// Función para verificar si un número es primo
int es_primo(int num) {
    if (num < 2) return 0;
    if (num == 2) return 1;
    if (num % 2 == 0) return 0;
    for (int i = 3; i * i <= num; i += 2) {
        if (num % i == 0) return 0;
    }
    return 1;
}

// Función para obtener el n-ésimo número primo
int obtener_n_esimo_primo(int n) {
    int contador = 0;
    int num = 2;
    while (contador < n) {
        if (es_primo(num)) {
            contador++;
            if (contador == n) return num;
        }
        num++;
    }
    return num;
}

int main(int argc, char *argv[]) {
    int n;
    pid_t pidC;
    int status;
    pid_t *pids;

    // Validar argumentos
    if (argc != 2) {
        fprintf(stderr, "Uso: %s n\n", argv[0]);
        exit(1);
    }

    n = atoi(argv[1]);

    // Validar parámetros
    if (n <= 0) {
        fprintf(stderr, "Error: n debe ser mayor que 0\n");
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
            pid_t hijo_pid = getpid();
            
            // Calcular el rango de primos
            // Iteración i: comenzar desde el primo de índice (i+1) 
            // y generar 2*(i+1) - (i+1) = i+1 primos
            // Total de primos a generar: i+2
            int primo_inicio_idx = i + 1;          // índice del primer primo
            int num_primos = i + 2;                // cantidad de primos a generar
            
            printf("Listado de primos impresos para proceso %d, iteración %d\n", 
                   hijo_pid, i);
            
            int suma = 0;
            int contador = 0;
            int num = obtener_n_esimo_primo(primo_inicio_idx);
            
            // Generar num_primos primos comenzando desde num
            while (contador < num_primos) {
                if (es_primo(num)) {
                    printf("Proceso %d, primo %d\n", hijo_pid, num);
                    suma += num;
                    contador++;
                }
                num++;
            }
            
            // Terminar con la suma como código de salida
            exit(suma);
        } else {
            // Código del padre
            // Guardar el PID del hijo
            pids[i] = pidC;
        }
    }

    // Esperar a los hijos en el orden en que fueron creados usando waitpid()
    for (int i = 0; i < n; i++) {
        pidC = waitpid(pids[i], &status, 0);
        
        if (pidC != -1 && WIFEXITED(status)) {
            // Extraer el código de salida del hijo
            int suma = WEXITSTATUS(status);
            printf("Hijo %d terminó con suma: %d\n", pidC, suma);
        }
    }

    // Liberar memoria
    free(pids);

    return 0;
}
