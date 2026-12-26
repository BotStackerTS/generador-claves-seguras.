// Librerias a utilizar
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

// Todos los caracteres que usaremos
const char LOWER[] = "abcdefghijklmnopqrstuvwxyz";
const char UPPER[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char DIGITS[] = "0123456789";
const char SYMBOLS[] = "!@#$%^&*()-_=+[]{}|;:,.<>?";

// Función para sacar un número aleatorio
unsigned char random_byte() {
    int fd = open("/dev/urandom", O_RDONLY);
    unsigned char byte;
    if (fd == -1) {
        perror("❌ Error con /dev/urandom");
        exit(1);
    }
    read(fd, &byte, sizeof(byte));
    close(fd);
    return byte;
}

void generar_password(int largo) {
    if (largo < 8) largo = 8; // Menor a 8 caracteres es inseguro

    char *pass = calloc(largo + 1, sizeof(char));
    char todo[200] = "";
    
    // Juntamos todo
    strcat(todo, LOWER);
    strcat(todo, UPPER);
    strcat(todo, DIGITS);
    strcat(todo, SYMBOLS);
    int total_chars = strlen(todo);

    // Metemos uno de cada uno a fuerza para que sea compleja
    pass[0] = LOWER[random_byte() % strlen(LOWER)];
    pass[1] = UPPER[random_byte() % strlen(UPPER)];
    pass[2] = DIGITS[random_byte() % strlen(DIGITS)];
    pass[3] = SYMBOLS[random_byte() % strlen(SYMBOLS)];

    // El resto lo llenamos al azar
    for (int i = 4; i < largo; i++) {
        pass[i] = todo[random_byte() % total_chars];
    }

    // Barajamos la clave para que el orden no sea predecible
    for (int i = largo - 1; i > 0; i--) {
        int j = random_byte() % (i + 1);
        char temp = pass[i];
        pass[i] = pass[j];
        pass[j] = temp;
    }

    printf("🔐 Tu clave blindada: %s\n", pass);
    
    memset(pass, 0, largo); // Limpieza de seguridad
    free(pass);
}

int main(int argc, char *argv[]) {
    int longitud = 20; // Tamaño por defecto

    if (argc > 1) {
        longitud = atoi(argv[1]);
    }

    printf("--- Generador de Claves Pro ---\n");
    generar_password(longitud);

    return 0;
}
