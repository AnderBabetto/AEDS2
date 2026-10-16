import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.IOException;
import java.util.ArrayList;
import java.util.List;
import java.util.Scanner;

class Data {
    private int ano;
    private int mes;
    private int dia;

    public Data() {
        this.ano = 0;
        this.mes = 0;
        this.dia = 0;
    }

    public Data(int ano, int mes, int dia) {
        this.ano = ano;
        this.mes = mes;
        this.dia = dia;
    }

    public int getAno() { return ano; }
    public void setAno(int ano) { this.ano = ano; }

    public int getMes() { return mes; }
    public void setMes(int mes) { this.mes = mes; }

    public int getDia() { return dia; }
    public void setDia(int dia) { this.dia = dia; }

    public static Data parseData(String s) {
        if (s == null || s.trim().isEmpty()) return new Data();
        String[] partes = s.trim().split("-");
        int ano = Integer.parseInt(partes[0]);
        int mes = Integer.parseInt(partes[1]);
        int dia = Integer.parseInt(partes[2]);
        return new Data(ano, mes, dia);
    }

    public String format() {
        return String.format("%02d/%02d/%04d", dia, mes, ano);
    }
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

    public static Veiculo parseVeiculo(String s) {
        Veiculo v = new Veiculo();
        String[] campos = s.split(",", -1);
        for (int i = 0; i < campos.length; i++) {
            campos[i] = campos[i].trim();
        }

        v.setId(Integer.parseInt(campos[0]));
        v.setMarca(campos[1]);
        v.setModelo(campos[2]);
        v.setAno(Integer.parseInt(campos[3]));
        v.setCategoria(campos[4]);

        String[] comb = campos[5].split(";");
        for (int i = 0; i < comb.length; i++) {
            comb[i] = comb[i].trim();
        }
        v.setCombustivel(comb);

        v.setCilindros(Integer.parseInt(campos[6]));
        v.setCilindrada(Double.parseDouble(campos[7]));
        v.setTransmissao(campos[8]);
        v.setTracao(campos[9]);
        v.setConsumoCidade(Double.parseDouble(campos[10]));
        v.setConsumoEstrada(Double.parseDouble(campos[11]));
        v.setCo2(Double.parseDouble(campos[12]));

        String t = campos[13].toLowerCase();
        v.setTurbo(t.equals("true") || t.equals("1"));

        v.setDataRegistro(Data.parseData(campos[14]));

        return v;
    }

    private static String formatDouble(double val) {
        if (val == (long) val) {
            return String.valueOf((long) val);
        } else {
            return String.valueOf(val);
        }
    }

    public String format() {
        StringBuilder combStr = new StringBuilder("[");
        if (combustivel != null) {
            for (int i = 0; i < combustivel.length; i++) {
                combStr.append(combustivel[i]);
                if (i < combustivel.length - 1) {
                    combStr.append(", ");
                }
            }
        }
        combStr.append("]");

        return String.format("[%d ## %s ## %s ## %d ## %s ## %s ## %d ## %s ## %s ## %s ## %s ## %s ## %s ## %b ## %s]",
                id, marca, modelo, ano, categoria, combStr.toString(),
                cilindros, formatDouble(cilindrada), transmissao, tracao,
                formatDouble(consumoCidade), formatDouble(consumoEstrada), formatDouble(co2),
                turbo, dataRegistro.format());
    }
}

class LeitorCsv {
    public static Veiculo[] ler(String caminhoArquivo) {
        List<Veiculo> lista = new ArrayList<>();
        try (BufferedReader br = new BufferedReader(new FileReader(caminhoArquivo))) {
            String linha = br.readLine(); // Descarta o cabeçalho
            while ((linha = br.readLine()) != null) {
                linha = linha.trim();
                if (!linha.isEmpty()) {
                    lista.add(Veiculo.parseVeiculo(linha));
                }
            }
        } catch (IOException e) {
            // Em caso de exceção na leitura
        }
        return lista.toArray(new Veiculo[0]);
    }
}

public class Q7_TP2 {

    public static void insercao(List<Veiculo> balde) {
        for (int i = 1; i < balde.size(); i++) {
            Veiculo tmp = balde.get(i);
            int j = i - 1;

            while (j >= 0) {
                int comp = Double.compare(balde.get(j).getCilindrada(), tmp.getCilindrada());
                if (comp > 0 || (comp == 0 && balde.get(j).getId() > tmp.getId())) {
                    balde.set(j + 1, balde.get(j));
                    j--;
                } else {
                    break;
                }
            }
            balde.set(j + 1, tmp);
        }
    }

    /**
     * Algoritmo Bucketsort usando 10 baldes e normalização da cilindrada por 8.1.
     */
    public static void bucketSort(Veiculo[] array, int n) {
        int numBaldes = 10;
        List<List<Veiculo>> baldes = new ArrayList<>(numBaldes);

        for (int i = 0; i < numBaldes; i++) {
            baldes.add(new ArrayList<>());
        }

        // Distribuição dos elementos pelos baldes com base na cilindrada normalizada por 8.1
        for (int i = 0; i < n; i++) {
            double normalizada = array[i].getCilindrada() / 8.1;
            int index = (int) (normalizada * numBaldes);

            if (index >= numBaldes) {
                index = numBaldes - 1;
            }
            if (index < 0) {
                index = 0;
            }

            baldes.get(index).add(array[i]);
        }

        // Ordenação interna de cada balde com Insertion Sort
        for (int i = 0; i < numBaldes; i++) {
            insercao(baldes.get(i));
        }

        // Reconstituição do arranjo original a partir dos baldes ordenados
        int idx = 0;
        for (int i = 0; i < numBaldes; i++) {
            for (Veiculo veiculo : baldes.get(i)) {
                array[idx++] = veiculo;
            }
        }
    }

    public static int pesquisaSequencial(Veiculo[] veiculos, int id) {
        for (int i = 0; i < veiculos.length; i++) {
            if (veiculos[i].getId() == id) {
                return i;
            }
        }
        return -1;
    }

    public static void main(String[] args) {
        String caminho = "/tmp/veiculos.csv";
        File f = new File(caminho);
        if (!f.exists()) {
            caminho = "veiculos.csv";
        }

        Veiculo[] todosVeiculos = LeitorCsv.ler(caminho);

        Scanner scanner = new Scanner(System.in);
        Veiculo[] selecionados = new Veiculo[1000];
        int numSelecionados = 0;

        while (scanner.hasNextInt()) {
            int id = scanner.nextInt();
            if (id == -1) break;

            int pos = pesquisaSequencial(todosVeiculos, id);
            if (pos != -1) {
                selecionados[numSelecionados++] = todosVeiculos[pos];
            }
        }
        scanner.close();

        // Ordenação por Bucketsort
        bucketSort(selecionados, numSelecionados);

        // Impressão dos registos ordenados
        for (int i = 0; i < numSelecionados; i++) {
            System.out.println(selecionados[i].format());
        }
    }
}