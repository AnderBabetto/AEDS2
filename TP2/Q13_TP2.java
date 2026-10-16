import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.IOException;
import java.io.InputStreamReader;

class Data {
    private int ano;
    private int mes;
    private int dia;

    public Data() {}

    public Data(int dia, int mes, int ano) {
        this.dia = dia;
        this.mes = mes;
        this.ano = ano;
    }

    public static Data parseData(String s) {
        String[] partes = s.trim().split("-");
        int ano = Integer.parseInt(partes[0].trim());
        int mes = Integer.parseInt(partes[1].trim());
        int dia = Integer.parseInt(partes[2].trim());
        return new Data(dia, mes, ano);
    }

    public String format() {
        return String.format("%02d/%02d/%04d", dia, mes, ano);
    }

    public int getAno() { return ano; }
    public void setAno(int ano) { this.ano = ano; }
    public int getMes() { return mes; }
    public void setMes(int mes) { this.mes = mes; }
    public int getDia() { return dia; }
    public void setDia(int dia) { this.dia = dia; }
}

class Veiculo {
    private int id;
    private String marca;
    private String modelo;
    private int ano;
    private String categoria;
    private String[] combustivel;
    private int cilindros;
    private double cilindrada;
    private String transmissao;
    private String tracao;
    private double consumoCidade;
    private double consumoEstrada;
    private double co2;
    private boolean turbo;
    private Data dataRegistro;

    public Veiculo() {}

    public static Veiculo parseVeiculo(String linha) {
        String[] campos = linha.split(",", -1);
        Veiculo v = new Veiculo();

        v.setId(Integer.parseInt(campos[0].trim()));
        v.setMarca(campos[1].trim());
        v.setModelo(campos[2].trim());
        v.setAno(Integer.parseInt(campos[3].trim()));
        v.setCategoria(campos[4].trim());

        String rawComb = campos[5].trim();
        if (rawComb.length() > 0) {
            String[] c = rawComb.split(";");
            for (int i = 0; i < c.length; i++) {
                c[i] = c[i].trim();
            }
            v.setCombustivel(c);
        } else {
            v.setCombustivel(new String[0]);
        }

        v.setCilindros(Integer.parseInt(campos[6].trim()));
        v.setCilindrada(Double.parseDouble(campos[7].trim()));
        v.setTransmissao(campos[8].trim());
        v.setTracao(campos[9].trim());
        v.setConsumoCidade(Double.parseDouble(campos[10].trim()));
        v.setConsumoEstrada(Double.parseDouble(campos[11].trim()));
        v.setCo2(Double.parseDouble(campos[12].trim()));

        String turboStr = campos[13].trim();
        v.setTurbo(turboStr.equalsIgnoreCase("true") || turboStr.equals("1"));

        if (campos.length > 14 && campos[14].trim().length() >= 10) {
            v.setDataRegistro(Data.parseData(campos[14].trim()));
        } else {
            v.setDataRegistro(new Data(0, 0, 0));
        }

        return v;
    }

    public String format() {
        StringBuilder combSb = new StringBuilder("[");
        if (combustivel != null) {
            for (int i = 0; i < combustivel.length; i++) {
                if (i > 0) combSb.append(", ");
                combSb.append(combustivel[i]);
            }
        }
        combSb.append("]");

        return "[" + id + " ## " + marca + " ## " + modelo + " ## " + ano + " ## " +
               categoria + " ## " + combSb.toString() + " ## " + cilindros + " ## " +
               cilindrada + " ## " + transmissao + " ## " + tracao + " ## " +
               consumoCidade + " ## " + consumoEstrada + " ## " + co2 + " ## " +
               turbo + " ## " + (dataRegistro != null ? dataRegistro.format() : "") + "]";
    }

    // Getters e Setters
    public int getId() { return id; }
    public void setId(int id) { this.id = id; }
    public String getMarca() { return marca; }
    public void setMarca(String marca) { this.marca = marca; }
    public String getModelo() { return modelo; }
    public void setModelo(String modelo) { this.modelo = modelo; }
    public int getAno() { return ano; }
    public void setAno(int ano) { this.ano = ano; }
    public String getCategoria() { return categoria; }
    public void setCategoria(String categoria) { this.categoria = categoria; }
    public String[] getCombustivel() { return combustivel; }
    public void setCombustivel(String[] combustivel) { this.combustivel = combustivel; }
    public int getCilindros() { return cilindros; }
    public void setCilindros(int cilindros) { this.cilindros = cilindros; }
    public double getCilindrada() { return cilindrada; }
    public void setCilindrada(double cilindrada) { this.cilindrada = cilindrada; }
    public String getTransmissao() { return transmissao; }
    public void setTransmissao(String transmissao) { this.transmissao = transmissao; }
    public String getTracao() { return tracao; }
    public void setTracao(String tracao) { this.tracao = tracao; }
    public double getConsumoCidade() { return consumoCidade; }
    public void setConsumoCidade(double consumoCidade) { this.consumoCidade = consumoCidade; }
    public double getConsumoEstrada() { return consumoEstrada; }
    public void setConsumoEstrada(double consumoEstrada) { this.consumoEstrada = consumoEstrada; }
    public double getCo2() { return co2; }
    public void setCo2(double co2) { this.co2 = co2; }
    public boolean isTurbo() { return turbo; }
    public void setTurbo(boolean turbo) { this.turbo = turbo; }
    public Data getDataRegistro() { return dataRegistro; }
    public void setDataRegistro(Data dataRegistro) { this.dataRegistro = dataRegistro; }
}

class LeitorCsv {
    public static Veiculo[] ler(String caminhoArquivo) {
        Veiculo[] veiculos = new Veiculo[5000];
        int count = 0;

        File file = new File(caminhoArquivo);
        if (!file.exists()) {
            file = new File("veiculos.csv");
        }

        try {
            BufferedReader br = new BufferedReader(new FileReader(file));
            String linha = br.readLine(); // Pula cabeçalho
            while ((linha = br.readLine()) != null) {
                linha = linha.trim();
                if (linha.length() > 0) {
                    veiculos[count++] = Veiculo.parseVeiculo(linha);
                }
            }
            br.close();
        } catch (IOException e) {
            e.printStackTrace();
        }

        Veiculo[] resultado = new Veiculo[count];
        for (int i = 0; i < count; i++) {
            resultado[i] = veiculos[i];
        }
        return resultado;
    }
}

class CelulaDupla {
    public Veiculo elemento;
    public CelulaDupla ant;
    public CelulaDupla prox;

    public CelulaDupla() {
        this(null);
    }

    public CelulaDupla(Veiculo elemento) {
        this.elemento = elemento;
        this.ant = null;
        this.prox = null;
    }
}

class ListaDupla {
    private CelulaDupla primeiro;
    private CelulaDupla ultimo;

    public ListaDupla() {
        primeiro = new CelulaDupla();
        ultimo = primeiro;
    }

    public void inserirInicio(Veiculo x) {
        CelulaDupla tmp = new CelulaDupla(x);
        tmp.ant = primeiro;
        tmp.prox = primeiro.prox;
        primeiro.prox = tmp;

        if (primeiro == ultimo) {
            ultimo = tmp;
        } else {
            tmp.prox.ant = tmp;
        }
        tmp = null;
    }

    public void inserirFim(Veiculo x) {
        ultimo.prox = new CelulaDupla(x);
        ultimo.prox.ant = ultimo;
        ultimo = ultimo.prox;
    }

    public void inserir(Veiculo x, int pos) throws Exception {
        int tamanho = tamanho();
        if (pos < 0 || pos > tamanho) {
            throw new Exception("Erro ao inserir: posição inválida!");
        } else if (pos == 0) {
            inserirInicio(x);
        } else if (pos == tamanho) {
            inserirFim(x);
        } else {
            CelulaDupla i = primeiro;
            for (int j = 0; j < pos; j++, i = i.prox);

            CelulaDupla tmp = new CelulaDupla(x);
            tmp.ant = i;
            tmp.prox = i.prox;
            tmp.ant.prox = tmp;
            tmp.prox.ant = tmp;
            tmp = i = null;
        }
    }

    public Veiculo removerInicio() throws Exception {
        if (primeiro == ultimo) {
            throw new Exception("Erro ao remover: Lista vazia!");
        }
        CelulaDupla tmp = primeiro.prox;
        Veiculo resp = tmp.elemento;
        primeiro.prox = tmp.prox;

        if (primeiro.prox != null) {
            primeiro.prox.ant = primeiro;
        } else {
            ultimo = primeiro;
        }

        tmp.prox = tmp.ant = null;
        tmp = null;
        return resp;
    }

    public Veiculo removerFim() throws Exception {
        if (primeiro == ultimo) {
            throw new Exception("Erro ao remover: Lista vazia!");
        }
        Veiculo resp = ultimo.elemento;
        ultimo = ultimo.ant;
        ultimo.prox.ant = null;
        ultimo.prox = null;
        return resp;
    }

    public Veiculo remover(int pos) throws Exception {
        int tamanho = tamanho();
        if (primeiro == ultimo || pos < 0 || pos >= tamanho) {
            throw new Exception("Erro ao remover: posição inválida!");
        } else if (pos == 0) {
            return removerInicio();
        } else if (pos == tamanho - 1) {
            return removerFim();
        } else {
            CelulaDupla i = primeiro.prox;
            for (int j = 0; j < pos; j++, i = i.prox);

            Veiculo resp = i.elemento;
            i.ant.prox = i.prox;
            i.prox.ant = i.ant;
            i.prox = i.ant = null;
            i = null;
            return resp;
        }
    }

    public int tamanho() {
        int tam = 0;
        for (CelulaDupla i = primeiro.prox; i != null; i = i.prox, tam++);
        return tam;
    }

    public void mostrar() {
        int j = 0;
        for (CelulaDupla i = primeiro.prox; i != null; i = i.prox) {
            System.out.println("[" + j + "] " + i.elemento.format());
            j++;
        }
    }
}

public class Q13_TP2 {

    private static Veiculo buscarPorId(Veiculo[] dataset, int id) {
        for (int i = 0; i < dataset.length; i++) {
            if (dataset[i] != null && dataset[i].getId() == id) {
                return dataset[i];
            }
        }
        return null;
    }

    public static void main(String[] args) {
        Veiculo[] dataset = LeitorCsv.ler("/tmp/veiculos.csv");
        ListaDupla lista = new ListaDupla();

        try {
            BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
            String linha = br.readLine();

            // Parte 1: Inserção inicial dos veículos na lista até encontrar -1
            while (linha != null) {
                linha = linha.trim();
                if (linha.equals("-1")) {
                    break;
                }
                if (linha.length() > 0) {
                    int id = Integer.parseInt(linha);
                    Veiculo v = buscarPorId(dataset, id);
                    if (v != null) {
                        lista.inserirFim(v);
                    }
                }
                linha = br.readLine();
            }

            // Parte 2: Leitura dos comandos de alteração da Lista
            linha = br.readLine();
            if (linha != null && linha.trim().length() > 0) {
                int n = Integer.parseInt(linha.trim());

                for (int i = 0; i < n; i++) {
                    linha = br.readLine();
                    if (linha == null) break;
                    linha = linha.trim();

                    if (linha.startsWith("II")) { // Inserir Inicio: "II <id>"
                        int id = Integer.parseInt(linha.substring(2).trim());
                        Veiculo v = buscarPorId(dataset, id);
                        if (v != null) lista.inserirInicio(v);

                    } else if (linha.startsWith("IF")) { // Inserir Fim: "IF <id>"
                        int id = Integer.parseInt(linha.substring(2).trim());
                        Veiculo v = buscarPorId(dataset, id);
                        if (v != null) lista.inserirFim(v);

                    } else if (linha.startsWith("I ")) { // Inserir Posição: "I <pos> <id>"
                        String[] partes = linha.split("\\s+");
                        int pos = Integer.parseInt(partes[1].trim());
                        int id = Integer.parseInt(partes[2].trim());
                        Veiculo v = buscarPorId(dataset, id);
                        if (v != null) lista.inserir(v, pos);

                    } else if (linha.startsWith("RI")) { // Remover Inicio: "RI"
                        Veiculo removido = lista.removerInicio();
                        System.out.println("(R) " + removido.getMarca() + " " + removido.getModelo());

                    } else if (linha.startsWith("RF")) { // Remover Fim: "RF"
                        Veiculo removido = lista.removerFim();
                        System.out.println("(R) " + removido.getMarca() + " " + removido.getModelo());

                    } else if (linha.startsWith("R ")) { // Remover Posição: "R <pos>"
                        String[] partes = linha.split("\\s+");
                        int pos = Integer.parseInt(partes[1].trim());
                        Veiculo removido = lista.remover(pos);
                        System.out.println("(R) " + removido.getMarca() + " " + removido.getModelo());
                    }
                }
            }

            // Exibição dos veículos da lista do primeiro ao último
            lista.mostrar();

            br.close();
        } catch (Exception e) {
            e.printStackTrace();
        }
    }
}