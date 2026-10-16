#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILA 5

typedef struct {
    int ano;
    int mes;
    int dia;
} Data;

typedef struct {
    int id;
    char marca[100];
    char modelo[100];
    int ano;
    char categoria[100];
    char combustivel[200];
    int cilindros;
    double cilindrada;
    char transmissao[100];
    char tracao[100];
    double consumoCidade;
    double consumoEstrada;
    double co2;
    int turbo;
    Data dataRegistro;
} Veiculo;

typedef struct {
    Veiculo array[MAX_FILA];
    int primeiro;
    int ultimo;
    int n;
} Fila;

Veiculo todosVeiculos[5000];
int totalVeiculos = 0;

void trim(char *str) {
    if (str == NULL) return;
    int len = strlen(str);
    while (len > 0 && (str[len - 1] == ' ' || str[len - 1] == '\t' || str[len - 1] == '\r' || str[len - 1] == '\n')) {
        str[--len] = '\0';
    }
    int start = 0;
    while (str[start] == ' ' || str[start] == '\t' || str[start] == '\r' || str[start] == '\n') {
        start++;
    }
    if (start > 0) {
        memmove(str, str + start, len - start + 1);
    }
}

char toLowerChar(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + 32;
    }
    return c;
}

int equalsIgnoreCase(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        if (toLowerChar(*s1) != toLowerChar(*s2)) {
            return 0;
        }
        s1++;
        s2++;
    }
    return *s1 == *s2;
}

void split_csv(const char *line, char fields[15][200]) {
    int col = 0;
    int j = 0;
    for (int i = 0; line[i] != '\0' && col < 15; i++) {
        if (line[i] == ',') {
            fields[col][j] = '\0';
            col++;
            j = 0;
        } else {
            if (j < 199) {
                fields[col][j++] = line[i];
            }
        }
    }
    fields[col][j] = '\0';
}

void parseVeiculo(const char *line, Veiculo *v) {
    char fields[15][200];
    for (int i = 0; i < 15; i++) {
        fields[i][0] = '\0';
    }
    split_csv(line, fields);
    for (int i = 0; i < 15; i++) {
        trim(fields[i]);
    }

    v->id = atoi(fields[0]);
    strcpy(v->marca, fields[1]);
    strcpy(v->modelo, fields[2]);
    v->ano = atoi(fields[3]);
    strcpy(v->categoria, fields[4]);

    if (strlen(fields[5]) > 0) {
        char comb_copy[200];
        strcpy(comb_copy, fields[5]);
        char formatted[200] = "[";
        char *token = strtok(comb_copy, ";");
        int first = 1;
        while (token != NULL) {
            trim(token);
            if (!first) {
                strcat(formatted, ", ");
            }
            strcat(formatted, token);
            first = 0;
            token = strtok(NULL, ";");
        }
        strcat(formatted, "]");
        strcpy(v->combustivel, formatted);
    } else {
        strcpy(v->combustivel, "[]");
    }

    v->cilindros = atoi(fields[6]);
    v->cilindrada = atof(fields[7]);
    strcpy(v->transmissao, fields[8]);
    strcpy(v->tracao, fields[9]);
    v->consumoCidade = atof(fields[10]);
    v->consumoEstrada = atof(fields[11]);
    v->co2 = atof(fields[12]);

    if (equalsIgnoreCase(fields[13], "true") || strcmp(fields[13], "1") == 0) {
        v->turbo = 1;
    } else {
        v->turbo = 0;
    }

    if (strlen(fields[14]) >= 10) {
        sscanf(fields[14], "%d-%d-%d", &v->dataRegistro.ano, &v->dataRegistro.mes, &v->dataRegistro.dia);
    } else {
        v->dataRegistro.ano = 0;
        v->dataRegistro.mes = 0;
        v->dataRegistro.dia = 0;
    }
}

void formatVeiculo(Veiculo v, char *buffer) {
    sprintf(buffer, "[%d ## %s ## %s ## %d ## %s ## %s ## %d ## %g ## %s ## %s ## %g ## %g ## %g ## %s ## %02d/%02d/%04d]",
            v.id, v.marca, v.modelo, v.ano, v.categoria, v.combustivel, v.cilindros,
            v.cilindrada, v.transmissao, v.tracao, v.consumoCidade, v.consumoEstrada,
            v.co2, v.turbo ? "true" : "false", v.dataRegistro.dia, v.dataRegistro.mes, v.dataRegistro.ano);
}

void lerCsv() {
    FILE *file = fopen("/tmp/veiculos.csv", "r");
    if (file == NULL) {
        file = fopen("veiculos.csv", "r");
    }
    if (file == NULL) return;

    char linha[1024];
    fgets(linha, sizeof(linha), file); // Descarta o cabeçalho
    while (fgets(linha, sizeof(linha), file) != NULL) {
        trim(linha);
        if (strlen(linha) > 0) {
            parseVeiculo(linha, &todosVeiculos[totalVeiculos]);
            totalVeiculos++;
        }
    }
    fclose(file);
}

int pesquisaSequencialPorId(int id) {
    for (int i = 0; i < totalVeiculos; i++) {
        if (todosVeiculos[i].id == id) {
            return i;
        }
    }
    return -1;
}

void startFila(Fila *f) {
    f->primeiro = 0;
    f->ultimo = 0;
    f->n = 0;
}

Veiculo remover(Fila *f) {
    Veiculo resp = f->array[f->primeiro];
    f->primeiro = (f->primeiro + 1) % MAX_FILA;
    f->n--;
    return resp;
}

void inserir(Fila *f, Veiculo x) {
    // Se a fila estiver cheia, remove o elemento do início primeiro
    if (f->n >= MAX_FILA) {
        Veiculo r = remover(f);
        printf("(R) %s %s\n", r.marca, r.modelo);
    }
    f->array[f->ultimo] = x;
    f->ultimo = (f->ultimo + 1) % MAX_FILA;
    f->n++;
}

void mostrar(Fila *f) {
    int pos = f->primeiro;
    for (int i = 0; i < f->n; i++) {
        char buffer[1024];
        formatVeiculo(f->array[pos], buffer);
        printf("%s\n", buffer);
        pos = (pos + 1) % MAX_FILA;
    }
}

int main() {
    lerCsv();

    Fila fila;
    startFila(&fila);

    char linha[200];

    // Parte 1: Leitura dos IDs iniciais para a fila
    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        trim(linha);
        if (strcmp(linha, "FIM") == 0 || strcmp(linha, "-1") == 0) {
            break;
        }
        if (strlen(linha) > 0) {
            int id = atoi(linha);
            int pos = pesquisaSequencialPorId(id);
            if (pos != -1) {
                inserir(&fila, todosVeiculos[pos]);
            }
        }
    }

    // Parte 2: Processamento dos comandos I e R
    if (fgets(linha, sizeof(linha), stdin) != NULL) {
        trim(linha);
        if (strlen(linha) > 0) {
            int q = atoi(linha);
            for (int i = 0; i < q; i++) {
                if (fgets(linha, sizeof(linha), stdin) == NULL) break;
                trim(linha);
                if (strlen(linha) == 0) continue;

                if (linha[0] == 'I') {
                    int id = atoi(linha + 2);
                    int pos = pesquisaSequencialPorId(id);
                    if (pos != -1) {
                        inserir(&fila, todosVeiculos[pos]);
                    }
                } else if (linha[0] == 'R') {
                    if (fila.n > 0) {
                        Veiculo r = remover(&fila);
                        printf("(R) %s %s\n", r.marca, r.modelo);
                    }
                }
            }
        }
    }

    // Exibe os elementos restantes na fila do primeiro ao último
    mostrar(&fila);

    return 0;
}