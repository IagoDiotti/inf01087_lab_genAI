#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

int main() {
    char str1[MAX], str2[MAX];
    int i, j, tamanho, palindromo = 1;

    printf("Digite uma string: ");
    fgets(str1, MAX, stdin);

    // Remove a quebra de linha ('\n') capturada pelo fgets
    str1[strcspn(str1, "\n")] = '\0';

    tamanho = strlen(str1);

    // Preenche str2 com os caracteres de str1 na ordem reversa
    for (i = 0, j = tamanho - 1; i < tamanho; i++, j--) {
        str2[i] = str1[j];
    }
    str2[tamanho] = '\0'; // Encerra str2 com o caractere nulo

    // Compara str1 e str2 ignorando diferenças entre maiúsculas e minúsculas
    for (i = 0; i < tamanho; i++) {
        if (tolower((unsigned char)str1[i]) != tolower((unsigned char)str2[i])) {
            palindromo = 0;
            break;
        }
    }

    printf("String reversa: %s\n", str2);

    if (palindromo) {
        printf("As strings sao palindromas.\n");
    } else {
        printf("As strings nao sao palindromas.\n");
    }

    return 0;
}
