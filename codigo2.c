#include <ctype.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

/**
 * Lê uma linha da entrada padrão com validação de EOF, erro de I/O,
 * estouro de buffer (truncamento) e string vazia.
 */
static bool read_line_safe(char *buffer, size_t size) {
    if (buffer == NULL || size < 2) {
        return false;
    }

    errno = 0;
    if (fgets(buffer, (int)size, stdin) == NULL) {
        if (ferror(stdin)) {
            perror("Erro de leitura na entrada padrao");
        } else {
            fprintf(stderr, "Erro: fim de arquivo (EOF) inesperado ou nenhuma entrada fornecida.\n");
        }
        return false;
    }

    char *newline = strchr(buffer, '\n');
    if (newline != NULL) {
        *newline = '\0';
    } else if (!feof(stdin)) {
        // Descarta o restante da linha que ficou no buffer do teclado
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* flush */
        }
        fprintf(stderr, "Erro: a entrada excedeu o limite maximo de %zu caracteres.\n", size - 2);
        return false;
    }

    if (buffer[0] == '\0') {
        fprintf(stderr, "Erro: a string nao pode ser vazia.\n");
        return false;
    }

    return true;
}

/**
 * Aloca dinamicamente e retorna uma nova string com o conteúdo de `src` invertido.
 * O chamador é responsável por liberar a memória com free().
 */
static char *create_reversed_string(const char *src) {
    if (src == NULL) {
        return NULL;
    }

    size_t len = strlen(src);
    char *reversed = malloc(len + 1);
    if (reversed == NULL) {
        perror("Erro ao alocar memoria para str2");
        return NULL;
    }

    for (size_t i = 0; i < len; i++) {
        reversed[i] = src[len - 1 - i];
    }
    reversed[len] = '\0';

    return reversed;
}

/**
 * Compara duas strings ignorando diferença entre maiúsculas e minúsculas.
 */
static bool equals_ignore_case(const char *s1, const char *s2) {
    if (s1 == NULL || s2 == NULL) {
        return false;
    }

    size_t i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        unsigned char c1 = (unsigned char)s1[i];
        unsigned char c2 = (unsigned char)s2[i];

        if (tolower(c1) != tolower(c2)) {
            return false;
        }
        i++;
    }

    return s1[i] == s2[i];
}

int main(void) {
    char str1[BUFFER_SIZE];

    printf("Digite uma string (max. %d caracteres): ", BUFFER_SIZE - 2);
    if (!read_line_safe(str1, sizeof(str1))) {
        return EXIT_FAILURE;
    }

    char *str2 = create_reversed_string(str1);
    if (str2 == NULL) {
        return EXIT_FAILURE;
    }

    bool palindromo = equals_ignore_case(str1, str2);

    printf("Original (str1): %s\n", str1);
    printf("Reversa  (str2): %s\n", str2);
    printf("Resultado: %s\n", palindromo ? "As strings sao palindromas." : "As strings nao sao palindromas.");

    free(str2);
    str2 = NULL;

    return EXIT_SUCCESS;
}
