#include <stdio.h>
#include <stdlib.h>

#define VAZIO -1

// Soma os algarismos de um inteiro não negativo (ex: 254 -> 11)
int somaAlgarismos(int x) {
    int soma = 0;
    while (x > 0) {
        soma += x % 10;
        x /= 10;
    }
    return soma;
}

// Função hash: soma dos algarismos módulo m (sempre cai na área principal)
int hash(int chave, int m) {
    return somaAlgarismos(chave) % m;
}

// Retorna: 1 (principal), 2 (reserva), 0 (descartada)
int inserir(int *tabela, int m, int r, int *usadosReserva, int chave) {
    int pos = hash(chave, m);

    // 1. Tenta inserir na área principal
    if (tabela[pos] == VAZIO) {
        tabela[pos] = chave;
        return 1;
    }

    // 2. Se houve colisão, tenta inserir na próxima posição livre da reserva
    if (*usadosReserva < r) {
        tabela[m + *usadosReserva] = chave;
        (*usadosReserva)++;
        return 2;
    }

    // 3. Reserva cheia: descarta
    return 0;
}

// Retorna a posição (0 a m + r - 1) ou -1 se não encontrada
int pesquisar(int *tabela, int m, int usadosReserva, int chave) {
    int pos = hash(chave, m);

    // 1. Verifica primeiro na área principal
    if (tabela[pos] == chave) {
        return pos;
    }

    // 2. Se não estiver lá, faz busca sequencial apenas na parte ocupada da reserva
    for (int i = 0; i < usadosReserva; i++) {
        if (tabela[m + i] == chave) {
            return m + i;
        }
    }

    return -1;
}

int main() {
    int m, r;

    // Lê pares (m, r) até EOF
    while (scanf("%d %d", &m, &r) == 2) {
        int total = m + r;
        int *tabela = (int *)malloc(total * sizeof(int));
        for (int i = 0; i < total; i++) {
            tabela[i] = VAZIO;
        }

        int n, p, chave;
        int principal = 0, reserva = 0, descartadas = 0;
        int usadosReserva = 0;

        scanf("%d", &n);
        for (int i = 0; i < n; i++) {
            scanf("%d", &chave);
            int res = inserir(tabela, m, r, &usadosReserva, chave);
            if (res == 1) principal++;
            else if (res == 2) reserva++;
            else descartadas++;
        }

        printf("%d %d %d\n", principal, reserva, descartadas);

        scanf("%d", &p);
        for (int i = 0; i < p; i++) {
            scanf("%d", &chave);
            printf("%d\n", pesquisar(tabela, m, usadosReserva, chave));
        }

        free(tabela);
    }

    return 0;
}