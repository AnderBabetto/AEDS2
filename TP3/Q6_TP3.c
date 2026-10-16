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
    len = strlen(str);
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
    len = strlen(copia);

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
    while (token != NULL) {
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

Veiculo* lerCsv(char* caminhoArquivo, int* n) {
    FILE* file = fopen(caminhoArquivo, "r");
    Veiculo* veiculos;
    char linha[1024];
    int count = 0;

    if (!file) {
        file = fopen("veiculos.csv", "r");
    }

    if (!file) {
        *n = 0;
        return NULL;
    }

    veiculos = (Veiculo*) malloc(5000 * sizeof(Veiculo));

    if (fgets(linha, sizeof(linha), file) == NULL) {
        fclose(file);
        *n = 0;
        return veiculos;
    }

    while (fgets(linha, sizeof(linha), file) != NULL) {
        trim(linha);
        if (strlen(linha) > 0) {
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

int comparar(Veiculo a, Veiculo b) {
    if (a.consumoEstrada < b.consumoEstrada) return -1;
    if (a.consumoEstrada > b.consumoEstrada) return 1;

    int compMarca = strcmp(a.marca, b.marca);
    if (compMarca != 0) return compMarca;

    return a.id - b.id;
}

Veiculo pivoMedianaTres(Veiculo* array, int esq, int dir) {
    int meio = (esq + dir) / 2;
    Veiculo a = array[esq];
    Veiculo b = array[meio];
    Veiculo c = array[dir];

    if ((comparar(a, b) <= 0 && comparar(b, c) <= 0) || (comparar(c, b) <= 0 && comparar(b, a) <= 0)) {
        return b;
    }
    if ((comparar(b, a) <= 0 && comparar(a, c) <= 0) || (comparar(c, a) <= 0 && comparar(a, b) <= 0)) {
        return a;
    }
    return c;
}

void quicksort(Veiculo* array, int esq, int dir) {
    int i = esq, j = dir;
    Veiculo pivo = pivoMedianaTres(array, esq, dir);

    while (i <= j) {
        while (comparar(array[i], pivo) < 0) i++;
        while (comparar(array[j], pivo) > 0) j--;

        if (i <= j) {
            Veiculo temp = array[i];
            array[i] = array[j];
            array[j] = temp;
            i++;
            j--;
        }
    }

    if (esq < j) quicksort(array, esq, j);
    if (i < dir) quicksort(array, i, dir);
}

int main(void) {
    int totalBase = 0;
    Veiculo* baseDados = lerCsv("/tmp/veiculos.csv", &totalBase);
    Veiculo selecionados[1000];
    int nSelecionados = 0;
    char linha[200];
    int id;
    int i;
    char buffer[1024];

    if (!baseDados) {
        return 1;
    }

    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        trim(linha);
        if (strcmp(linha, "FIM") == 0 || strcmp(linha, "-1") == 0) {
            break;
        }
        if (strlen(linha) > 0) {
            id = atoi(linha);
            int pos = pesquisaSequencial(baseDados, totalBase, id);
            if (pos != -1) {
                selecionados[nSelecionados++] = baseDados[pos];
            }
        }
    }

    if (nSelecionados > 0) {
        quicksort(selecionados, 0, nSelecionados - 1);
    }

    for (i = 0; i < nSelecionados; i++) {
        formatVeiculo(selecionados[i], buffer);
        printf("%s\n", buffer);
    }

    free(baseDados);
    return 0;
}