#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

typedef struct Celula {
    Veiculo elemento;
    struct Celula *prox;
} Celula;

typedef struct {
    Celula *primeiro;
    Celula *ultimo;
    int tamanho;
} Lista;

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


Celula* novaCelula(Veiculo elemento) {
    Celula *nova = (Celula*) malloc(sizeof(Celula));
    nova->elemento = elemento;
    nova->prox = NULL;
    return nova;
}

void startLista(Lista *l) {
    l->primeiro = (Celula*) malloc(sizeof(Celula));
    l->primeiro->prox = NULL;
    l->ultimo = l->primeiro;
    l->tamanho = 0;
}

void inserirInicio(Lista *l, Veiculo x) {
    Celula *tmp = novaCelula(x);
    tmp->prox = l->primeiro->prox;
    l->primeiro->prox = tmp;
    if (l->primeiro == l->ultimo) {
        l->ultimo = tmp;
    }
    l->tamanho++;
}

void inserirFim(Lista *l, Veiculo x) {
    l->ultimo->prox = novaCelula(x);
    l->ultimo = l->ultimo->prox;
    l->tamanho++;
}

void inserir(Lista *l, Veiculo x, int pos) {
    if (pos < 0 || pos > l->tamanho) return;
    if (pos == 0) {
        inserirInicio(l, x);
    } else if (pos == l->tamanho) {
        inserirFim(l, x);
    } else {
        Celula *i = l->primeiro;
        for (int p = 0; p < pos; p++, i = i->prox);
        Celula *tmp = novaCelula(x);
        tmp->prox = i->prox;
        i->prox = tmp;
        l->tamanho++;
    }
}

Veiculo removerInicio(Lista *l) {
    if (l->primeiro == l->ultimo) {
        Veiculo v = {0};
        return v;
    }
    Celula *tmp = l->primeiro->prox;
    Veiculo resp = tmp->elemento;
    l->primeiro->prox = tmp->prox;
    if (tmp == l->ultimo) {
        l->ultimo = l->primeiro;
    }
    free(tmp);
    l->tamanho--;
    return resp;
}

Veiculo removerFim(Lista *l) {
    if (l->primeiro == l->ultimo) {
        Veiculo v = {0};
        return v;
    }
    Celula *i;
    for (i = l->primeiro; i->prox != l->ultimo; i = i->prox);
    Veiculo resp = l->ultimo->elemento;
    free(l->ultimo);
    l->ultimo = i;
    l->ultimo->prox = NULL;
    l->tamanho--;
    return resp;
}

Veiculo remover(Lista *l, int pos) {
    if (l->primeiro == l->ultimo || pos < 0 || pos >= l->tamanho) {
        Veiculo v = {0};
        return v;
    }
    if (pos == 0) return removerInicio(l);
    if (pos == l->tamanho - 1) return removerFim(l);

    Celula *i = l->primeiro;
    for (int p = 0; p < pos; p++, i = i->prox);
    Celula *tmp = i->prox;
    Veiculo resp = tmp->elemento;
    i->prox = tmp->prox;
    free(tmp);
    l->tamanho--;
    return resp;
}

void mostrar(Lista *l) {
    Celula *i = l->primeiro->prox;
    char buffer[1024];
    while (i != NULL) {
        formatVeiculo(i->elemento, buffer);
        printf("%s\n", buffer);
        i = i->prox;
    }
}

int main() {
    lerCsv();

    Lista lista;
    startLista(&lista);

    char linha[200];

    // Parte 1: Leitura dos IDs iniciais para a lista
    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        trim(linha);
        if (strcmp(linha, "FIM") == 0 || strcmp(linha, "-1") == 0) {
            break;
        }
        if (strlen(linha) > 0) {
            int id = atoi(linha);
            int pos = pesquisaSequencialPorId(id);
            if (pos != -1) {
                inserirFim(&lista, todosVeiculos[pos]);
            }
        }
    }

    // Parte 2: Processamento dos comandos de modificação
    if (fgets(linha, sizeof(linha), stdin) != NULL) {
        trim(linha);
        if (strlen(linha) > 0) {
            int q = atoi(linha);
            for (int i = 0; i < q; i++) {
                if (fgets(linha, sizeof(linha), stdin) == NULL) break;
                trim(linha);
                if (strlen(linha) == 0) continue;

                if (strncmp(linha, "II", 2) == 0) {
                    int id = atoi(linha + 3);
                    int pos = pesquisaSequencialPorId(id);
                    if (pos != -1) inserirInicio(&lista, todosVeiculos[pos]);
                } else if (strncmp(linha, "IF", 2) == 0) {
                    int id = atoi(linha + 3);
                    int pos = pesquisaSequencialPorId(id);
                    if (pos != -1) inserirFim(&lista, todosVeiculos[pos]);
                } else if (strncmp(linha, "RI", 2) == 0) {
                    Veiculo r = removerInicio(&lista);
                    printf("(R) %s %s\n", r.marca, r.modelo);
                } else if (strncmp(linha, "RF", 2) == 0) {
                    Veiculo r = removerFim(&lista);
                    printf("(R) %s %s\n", r.marca, r.modelo);
                } else if (linha[0] == 'I') {
                    int pos_ins, id;
                    sscanf(linha + 2, "%d %d", &pos_ins, &id);
                    int pos = pesquisaSequencialPorId(id);
                    if (pos != -1) inserir(&lista, todosVeiculos[pos], pos_ins);
                } else if (linha[0] == 'R') {
                    int pos_rem;
                    sscanf(linha + 2, "%d", &pos_rem);
                    Veiculo r = remover(&lista, pos_rem);
                    printf("(R) %s %s\n", r.marca, r.modelo);
                }
            }
        }
    }

    // Exibe os elementos restantes na lista do primeiro ao último
    mostrar(&lista);

    return 0;
}