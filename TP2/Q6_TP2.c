#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    int ano;
    int mes;
    int dia;
} Data;

Data parseData(char* s) {
    Data d = {0, 0, 0};
    if (s == NULL || strlen(s) == 0) return d;
    sscanf(s, "%d-%d-%d", &d.ano, &d.mes, &d.dia);
    return d;
}

void formatData(Data d, char* buffer) {
    sprintf(buffer, "%02d/%02d/%04d", d.dia, d.mes, d.ano);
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
    char transmissao[50];
    char tracao[50];
    double consumoCidade;
    double consumoEstrada;
    double co2;
    bool turbo;
    Data dataRegistro;
} Veiculo;

void trim(char *s) {
    int len = strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\n' || s[len - 1] == '\r' || s[len - 1] == '\t')) {
        s[--len] = '\0';
    }
    char *start = s;
    while (*start == ' ' || *start == '\t') start++;
    if (start != s) {
        memmove(s, start, strlen(start) + 1);
    }
}

void formatDouble(double val, char* buffer) {
    if (val == (long long)val) {
        sprintf(buffer, "%lld", (long long)val);
    } else {
        sprintf(buffer, "%.1f", val);
    }
}

Veiculo parseVeiculo(char* s) {
    Veiculo v;
    memset(&v, 0, sizeof(Veiculo));
    
    char copy[1000];
    strcpy(copy, s);
    
    char* fields[15];
    int fieldCount = 0;
    
    char* ptr = copy;
    fields[fieldCount++] = ptr;
    while (*ptr != '\0') {
        if (*ptr == ',') {
            *ptr = '\0';
            fields[fieldCount++] = ptr + 1;
        }
        ptr++;
    }
    
    for (int i = 0; i < fieldCount; i++) {
        trim(fields[i]);
    }
    
    v.id = atoi(fields[0]);
    strcpy(v.marca, fields[1]);
    strcpy(v.modelo, fields[2]);
    v.ano = atoi(fields[3]);
    strcpy(v.categoria, fields[4]);
    
    char combCopy[200];
    strcpy(combCopy, fields[5]);
    v.numCombustiveis = 0;
    char* token = strtok(combCopy, ";");
    while (token != NULL) {
        trim(token);
        strcpy(v.combustivel[v.numCombustiveis++], token);
        token = strtok(NULL, ";");
    }
    
    v.cilindros = atoi(fields[6]);
    v.cilindrada = atof(fields[7]);
    strcpy(v.transmissao, fields[8]);
    strcpy(v.tracao, fields[9]);
    v.consumoCidade = atof(fields[10]);
    v.consumoEstrada = atof(fields[11]);
    v.co2 = atof(fields[12]);
    
    if (strcmp(fields[13], "TRUE") == 0 || strcmp(fields[13], "true") == 0 || strcmp(fields[13], "1") == 0) {
        v.turbo = true;
    } else {
        v.turbo = false;
    }
    
    v.dataRegistro = parseData(fields[14]);
    
    return v;
}

void formatVeiculo(Veiculo v, char* buffer) {
    char dataBuf[30];
    formatData(v.dataRegistro, dataBuf);
    
    char combBuf[300] = "[";
    for (int i = 0; i < v.numCombustiveis; i++) {
        strcat(combBuf, v.combustivel[i]);
        if (i < v.numCombustiveis - 1) {
            strcat(combBuf, ", ");
        }
    }
    strcat(combBuf, "]");
    
    char cilBuf[30], ccBuf[30], ceBuf[30], co2Buf[30];
    formatDouble(v.cilindrada, cilBuf);
    formatDouble(v.consumoCidade, ccBuf);
    formatDouble(v.consumoEstrada, ceBuf);
    formatDouble(v.co2, co2Buf);
    
    sprintf(buffer, "[%d ## %s ## %s ## %d ## %s ## %s ## %d ## %s ## %s ## %s ## %s ## %s ## %s ## %s ## %s]",
            v.id, v.marca, v.modelo, v.ano, v.categoria, combBuf,
            v.cilindros, cilBuf, v.transmissao, v.tracao,
            ccBuf, ceBuf, co2Buf,
            v.turbo ? "true" : "false", dataBuf);
}

Veiculo* lerCsv(char* caminhoArquivo, int* n) {
    FILE* f = fopen(caminhoArquivo, "r");
    if (!f) return NULL;
    
    Veiculo* veiculos = malloc(10000 * sizeof(Veiculo));
    *n = 0;
    
    char linha[1000];
    if (fgets(linha, sizeof(linha), f) == NULL) {
        fclose(f);
        return veiculos;
    }
    
    while (fgets(linha, sizeof(linha), f) != NULL) {
        trim(linha);
        if (strlen(linha) > 0) {
            veiculos[*n] = parseVeiculo(linha);
            (*n)++;
        }
    }
    
    fclose(f);
    return veiculos;
}

void countingSortPorDigito(Veiculo* array, int n, int exp) {
    Veiculo* output = (Veiculo*) malloc(n * sizeof(Veiculo));
    int count[10] = {0};

    // Contar frequências do dígito atual
    for (int i = 0; i < n; i++) {
        int digito = (array[i].ano / exp) % 10;
        count[digito]++;
    }

    // Soma acumulada 
    for (int i = 1; i < 10; i++) {
        count[i] += count[i - 1];
    }

    // Preenchimento de trás para frente para manter a estabilidade do algoritmo
    for (int i = n - 1; i >= 0; i--) {
        int digito = (array[i].ano / exp) % 10;
        output[count[digito] - 1] = array[i];
        count[digito]--;
    }

    // Copiar elementos ordenados pelo dígito de volta ao array principal
    for (int i = 0; i < n; i++) {
        array[i] = output[i];
    }

    free(output);
}

void radixsort(Veiculo* array, int n) {
    if (n <= 1) return;

    // Encontrar o maior ano para determinar o número de dígitos
    int max = array[0].ano;
    for (int i = 1; i < n; i++) {
        if (array[i].ano > max) {
            max = array[i].ano;
        }
    }

    // Executar o Counting Sort para cada dígito
    for (int exp = 1; max / exp > 0; exp *= 10) {
        countingSortPorDigito(array, n, exp);
    }
}

int main() {
    int totalVeiculos = 0;
    
    char caminho[] = "/tmp/veiculos.csv";
    FILE* test = fopen(caminho, "r");
    if (!test) {
        strcpy(caminho, "veiculos.csv");
    } else {
        fclose(test);
    }
    
    Veiculo* todos = lerCsv(caminho, &totalVeiculos);
    
    Veiculo selecionados[1000];
    int numSelecionados = 0;
    
    int idBusca;
    while (scanf("%d", &idBusca) == 1 && idBusca != -1) {
        for (int i = 0; i < totalVeiculos; i++) {
            if (todos[i].id == idBusca) {
                selecionados[numSelecionados++] = todos[i];
                break;
            }
        }
    }
    
    // Aplicação do algoritmo Radixsort usando a chave 'ano'
    radixsort(selecionados, numSelecionados);
    
    // Impressão dos veículos ordenados
    char buffer[1500];
    for (int i = 0; i < numSelecionados; i++) {
        formatVeiculo(selecionados[i], buffer);
        printf("%s\n", buffer);
    }
    
    free(todos);
    return 0;
}