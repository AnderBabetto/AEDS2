#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int bool;
#define true 1
#define false 0

typedef struct {
    int ano;
    int mes;
    int dia;
} Data;

Data parseData(char* s) {
    Data d;
    d.ano = 0;
    d.mes = 0;
    d.dia = 0;
    sscanf(s, "%d-%d-%d", &d.ano, &d.mes, &d.dia);
    return d;
}

void formatData(Data d, char* buffer) {
    sprintf(buffer, "%02d/%02d/%04d", d.dia, d.mes, d.ano);
}

void formatConsumo(double val, char* buf) {
    if (val == (long)val) {
        sprintf(buf, "%ld", (long)val);
    } else {
        sprintf(buf, "%.2f", val);
    }
}

void formatDoubleJava(double val, char* buf) {
    if (val == (long)val) {
        sprintf(buf, "%.1f", val);
    } else {
        sprintf(buf, "%g", val);
    }
}

typedef struct {
    int id;
    char marca[100];
    char modelo[100];
    int ano;
    char categoria[100];
    char combustivel[10][50];
    int numCombustiveis;
    int cilindros;
    double cilindrada;
    char transmissao[100];
    char tracao[100];
    double consumoCidade;
    double consumoEstrada;
    double co2;
    bool turbo;
    Data dataRegistro;
} Veiculo;

void trim(char* str) {
    int start = 0;
    int i = 0;
    int len;

    if (!str) return;

    while (str[start] == ' ' || str[start] == '\t' || str[start] == '\r' || str[start] == '\n') {
        start++;
    }
    if (start > 0) {
        while (str[start + i] != '\0') {
            str[i] = str[start + i];
            i++;
        }
        str[i] = '\0';
    }
    len = (int)strlen(str);
    while (len > 0 && (str[len - 1] == ' ' || str[len - 1] == '\t' || str[len - 1] == '\r' || str[len - 1] == '\n')) {
        str[--len] = '\0';
    }
}

Veiculo parseVeiculo(char* s) {
    Veiculo v;
    char copia[1024];
    char campos[15][200];
    int col = 0;
    int ptr = 0;
    int len;
    int i;
    char combCopy[200];
    char* token;

    strcpy(copia, s);
    len = (int)strlen(copia);

    for (i = 0; i <= len && col < 15; i++) {
        if (copia[i] == ',' || copia[i] == '\0' || copia[i] == '\r' || copia[i] == '\n') {
            campos[col][ptr] = '\0';
            trim(campos[col]);
            col++;
            ptr = 0;
        } else {
            campos[col][ptr++] = copia[i];
        }
    }

    v.id = atoi(campos[0]);
    strcpy(v.marca, campos[1]);
    strcpy(v.modelo, campos[2]);
    v.ano = atoi(campos[3]);
    strcpy(v.categoria, campos[4]);

    v.numCombustiveis = 0;
    strcpy(combCopy, campos[5]);
    token = strtok(combCopy, ";");
    while (token != NULL && v.numCombustiveis < 10) {
        trim(token);
        strcpy(v.combustivel[v.numCombustiveis++], token);
        token = strtok(NULL, ";");
    }

    v.cilindros = atoi(campos[6]);
    v.cilindrada = atof(campos[7]);
    strcpy(v.transmissao, campos[8]);
    strcpy(v.tracao, campos[9]);
    v.consumoCidade = atof(campos[10]);
    v.consumoEstrada = atof(campos[11]);
    v.co2 = atof(campos[12]);

    if (strcmp(campos[13], "true") == 0 || strcmp(campos[13], "TRUE") == 0 || strcmp(campos[13], "1") == 0) {
        v.turbo = true;
    } else {
        v.turbo = false;
    }

    v.dataRegistro = parseData(campos[14]);
    return v;
}

void formatVeiculo(Veiculo v, char* buffer) {
    char dataBuf[30];
    char combBuf[200];
    char cilBuf[30], consCidBuf[30], consEstBuf[30], co2Buf[30];
    int i;

    formatData(v.dataRegistro, dataBuf);

    strcpy(combBuf, "[");
    for (i = 0; i < v.numCombustiveis; i++) {
        strcat(combBuf, v.combustivel[i]);
        if (i < v.numCombustiveis - 1) {
            strcat(combBuf, ",");
        }
    }
    strcat(combBuf, "]");

    formatDoubleJava(v.cilindrada, cilBuf);
    formatDoubleJava(v.co2, co2Buf);

    formatConsumo(v.consumoCidade, consCidBuf);
    formatConsumo(v.consumoEstrada, consEstBuf);

    sprintf(buffer, "[%d ## %s ## %s ## %d ## %s ## %s ## %d ## %s ## %s ## %s ## %s ## %s ## %s ## %s ## %s]",
            v.id, v.marca, v.modelo, v.ano, v.categoria, combBuf,
            v.cilindros, cilBuf, v.transmissao, v.tracao,
            consCidBuf, consEstBuf, co2Buf,
            v.turbo ? "true" : "false", dataBuf);
}

Veiculo* lerCsv(const char* caminhoArquivo, int* n) {
    FILE* file = fopen(caminhoArquivo, "r");
    Veiculo* veiculos;
    char linha[1024];
    int capacidade = 5000;
    int count = 0;

    if (!file) {
        file = fopen("veiculos.csv", "r");
    }

    if (!file) {
        *n = 0;
        return NULL;
    }

    veiculos = (Veiculo*) malloc((size_t)capacidade * sizeof(Veiculo));
    if (!veiculos) {
        fclose(file);
        *n = 0;
        return NULL;
    }

    if (fgets(linha, sizeof(linha), file) == NULL) {
        fclose(file);
        *n = 0;
        return veiculos;
    }

    while (fgets(linha, sizeof(linha), file) != NULL) {
        trim(linha);
        if (strlen(linha) > 0) {
            if (count == capacidade) {
                capacidade *= 2;
                Veiculo* tmp = (Veiculo*) realloc(veiculos, (size_t)capacidade * sizeof(Veiculo));
                if (!tmp) {
                    break;
                }
                veiculos = tmp;
            }
            veiculos[count++] = parseVeiculo(linha);
        }
    }

    fclose(file);
    *n = count;
    return veiculos;
}

int pesquisaSequencial(Veiculo* veiculos, int n, int idProcurado) {
    int i;
    for (i = 0; i < n; i++) {
        if (veiculos[i].id == idProcurado) {
            return i;
        }
    }
    return -1;
}

typedef struct No {
    Veiculo elemento;
    struct No* esq;
    struct No* dir;
    bool cor; /* true = vermelho, false = preto */
} No;

typedef struct {
    No* raiz;
} ArvoreAlvinegra;

No* novoNo(Veiculo v, bool cor) {
    No* no = (No*) malloc(sizeof(No));
    if (no != NULL) {
        no->elemento = v;
        no->esq = NULL;
        no->dir = NULL;
        no->cor = cor;
    }
    return no;
}

No* rotacionarDir(No* no) {
    No* noEsq = no->esq;
    No* noEsqDir = noEsq->dir;

    noEsq->dir = no;
    no->esq = noEsqDir;

    return noEsq;
}

No* rotacionarEsq(No* no) {
    No* noDir = no->dir;
    No* noDirEsq = noDir->esq;

    noDir->esq = no;
    no->dir = noDirEsq;

    return noDir;
}

No* rotacionarDirEsq(No* no) {
    no->dir = rotacionarDir(no->dir);
    return rotacionarEsq(no);
}

No* rotacionarEsqDir(No* no) {
    no->esq = rotacionarEsq(no->esq);
    return rotacionarDir(no);
}

No* balancear(ArvoreAlvinegra* arvore, No* bisavo, No* avo, No* pai, No* i) {
    No* novaSubraiz = avo;

    if (pai->cor == true) {
        if (strcmp(pai->elemento.modelo, avo->elemento.modelo) > 0) {
            if (strcmp(i->elemento.modelo, pai->elemento.modelo) > 0) {
                novaSubraiz = rotacionarEsq(avo);
            } else {
                novaSubraiz = rotacionarDirEsq(avo);
            }
        } else {
            if (strcmp(i->elemento.modelo, pai->elemento.modelo) < 0) {
                novaSubraiz = rotacionarDir(avo);
            } else {
                novaSubraiz = rotacionarEsqDir(avo);
            }
        }

        if (bisavo == NULL) {
            arvore->raiz = novaSubraiz;
        } else if (strcmp(novaSubraiz->elemento.modelo, bisavo->elemento.modelo) < 0) {
            bisavo->esq = novaSubraiz;
        } else {
            bisavo->dir = novaSubraiz;
        }

        novaSubraiz->cor = false;
        novaSubraiz->esq->cor = true;
        novaSubraiz->dir->cor = true;
    }

    return novaSubraiz;
}

void inserirRec(ArvoreAlvinegra* arvore, Veiculo v, No* bisavo, No* avo, No* pai, No* i) {
    if (i == NULL) {
        if (strcmp(v.modelo, pai->elemento.modelo) < 0) {
            i = pai->esq = novoNo(v, true);
        } else {
            i = pai->dir = novoNo(v, true);
        }
        if (pai->cor == true) {
            balancear(arvore, bisavo, avo, pai, i);
        }
    } else {
        No* proxBisavo = avo;
        No* proxAvo = pai;

        /* Fragmenta 4-nó (dois filhos preto) na descida */
        if (i->esq != NULL && i->dir != NULL && i->esq->cor == true && i->dir->cor == true) {
            i->cor = true;
            i->esq->cor = i->dir->cor = false;
            if (i == arvore->raiz) {
                i->cor = false;
            } else if (pai->cor == true) {
                No* novaSubraiz = balancear(arvore, bisavo, avo, pai, i);
                if (novaSubraiz == i) {
                    /* Rotação dupla i assumiu o lugar de avo */
                    proxBisavo = NULL;
                    proxAvo = bisavo;
                } else {
                    /* Rotação simples pai assumiu o lugar de avo */
                    proxBisavo = bisavo;
                    proxAvo = pai;
                }
            }
        }

        int cmp = strcmp(v.modelo, i->elemento.modelo);
        if (cmp < 0) {
            inserirRec(arvore, v, proxBisavo, proxAvo, i, i->esq);
        } else if (cmp > 0) {
            inserirRec(arvore, v, proxBisavo, proxAvo, i, i->dir);
        }
        /* Se cmp == 0, o modelo já existe na árvore e não é reinserido */
    }
}

void inserir(ArvoreAlvinegra* arvore, Veiculo v) {
    if (arvore->raiz == NULL) {
        arvore->raiz = novoNo(v, false);
    } else if (arvore->raiz->esq == NULL && arvore->raiz->dir == NULL) {
        int cmp = strcmp(v.modelo, arvore->raiz->elemento.modelo);
        if (cmp < 0) {
            arvore->raiz->esq = novoNo(v, false);
        } else if (cmp > 0) {
            arvore->raiz->dir = novoNo(v, false);
        }
    } else if (arvore->raiz->esq == NULL) {
        int cmpRaiz = strcmp(v.modelo, arvore->raiz->elemento.modelo);
        int cmpDir = strcmp(v.modelo, arvore->raiz->dir->elemento.modelo);
        if (cmpRaiz == 0 || cmpDir == 0) {
            return;
        }
        if (cmpRaiz < 0) {
            arvore->raiz->esq = novoNo(v, false);
        } else if (cmpDir < 0) {
            arvore->raiz->esq = novoNo(arvore->raiz->elemento, false);
            arvore->raiz->elemento = v;
        } else {
            arvore->raiz->esq = novoNo(arvore->raiz->elemento, false);
            arvore->raiz->elemento = arvore->raiz->dir->elemento;
            arvore->raiz->dir->elemento = v;
        }
        arvore->raiz->esq->cor = arvore->raiz->dir->cor = false;
    } else if (arvore->raiz->dir == NULL) {
        int cmpRaiz = strcmp(v.modelo, arvore->raiz->elemento.modelo);
        int cmpEsq = strcmp(v.modelo, arvore->raiz->esq->elemento.modelo);
        if (cmpRaiz == 0 || cmpEsq == 0) {
            return;
        }
        if (cmpRaiz > 0) {
            arvore->raiz->dir = novoNo(v, false);
        } else if (cmpEsq > 0) {
            arvore->raiz->dir = novoNo(arvore->raiz->elemento, false);
            arvore->raiz->elemento = v;
        } else {
            arvore->raiz->dir = novoNo(arvore->raiz->elemento, false);
            arvore->raiz->elemento = arvore->raiz->esq->elemento;
            arvore->raiz->esq->elemento = v;
        }
        arvore->raiz->esq->cor = arvore->raiz->dir->cor = false;
    } else {
        inserirRec(arvore, v, NULL, NULL, NULL, arvore->raiz);
    }

    arvore->raiz->cor = false;
}

bool pesquisarRec(const char* modelo, No* i) {
    if (i == NULL) {
        printf(" NAO\n");
        return false;
    } else {
        int cmp = strcmp(modelo, i->elemento.modelo);
        if (cmp == 0) {
            printf(" SIM\n");
            return true;
        } else if (cmp < 0) {
            printf(" esq");
            return pesquisarRec(modelo, i->esq);
        } else {
            printf(" dir");
            return pesquisarRec(modelo, i->dir);
        }
    }
}

bool pesquisar(const char* modelo, ArvoreAlvinegra* arvore) {
    printf("raiz");
    return pesquisarRec(modelo, arvore->raiz);
}

void caminharCentral(No* i) {
    if (i != NULL) {
        char buffer[1024];
        caminharCentral(i->esq);
        formatVeiculo(i->elemento, buffer);
        printf("%s\n", buffer);
        caminharCentral(i->dir);
    }
}

void liberarArvore(No* i) {
    if (i != NULL) {
        liberarArvore(i->esq);
        liberarArvore(i->dir);
        free(i);
    }
}

int main(void) {
    int totalBase = 0;
    Veiculo* baseDados = lerCsv("/tmp/veiculos.csv", &totalBase);
    ArvoreAlvinegra arvore;
    char linha[256];

    if (!baseDados) {
        return 1;
    }

    arvore.raiz = NULL;

    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        trim(linha);
        if (strcmp(linha, "-1") == 0 || strcmp(linha, "FIM") == 0) {
            break;
        }
        if (strlen(linha) > 0) {
            int id = atoi(linha);
            int pos = pesquisaSequencial(baseDados, totalBase, id);
            if (pos != -1) {
                inserir(&arvore, baseDados[pos]);
            }
        }
    }

    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        trim(linha);
        if (strcmp(linha, "FIM") == 0 || strcmp(linha, "-1") == 0) {
            break;
        }
        if (strlen(linha) > 0) {
            pesquisar(linha, &arvore);
        }
    }

    caminharCentral(arvore.raiz);

    liberarArvore(arvore.raiz);
    free(baseDados);
    return 0;
}