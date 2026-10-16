import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.IOException;
import java.util.Scanner;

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

class Lista {
    private Veiculo[] array;
    private int n;

    public Lista() {
        this(1000);
    }

    public Lista(int tamanho) {
        array = new Veiculo[tamanho];
        n = 0;
    }

    public void inserirInicio(Veiculo veiculo) {
        if (n >= array.length) return;
        for (int i = n; i > 0; i--) {
            array[i] = array[i - 1];
        }
        array[0] = veiculo;
        n++;
    }

    public void inserir(Veiculo veiculo, int posicao) {
        if (n >= array.length || posicao < 0 || posicao > n) return;
        for (int i = n; i > posicao; i--) {
            array[i] = array[i - 1];
        }
        array[posicao] = veiculo;
        n++;
    }

    public void inserirFim(Veiculo veiculo) {
        if (n >= array.length) return;
        array[n] = veiculo;
        n++;
    }

    public Veiculo removerInicio() {
        if (n == 0) return null;
        Veiculo resp = array[0];
        for (int i = 0; i < n - 1; i++) {
            array[i] = array[i + 1];
        }
        n--;
        return resp;
    }

    public Veiculo remover(int posicao) {
        if (n == 0 || posicao < 0 || posicao >= n) return null;
        Veiculo resp = array[posicao];
        for (int i = posicao; i < n - 1; i++) {
            array[i] = array[i + 1];
        }
        n--;
        return resp;
    }

    public Veiculo removerFim() {
        if (n == 0) return null;
        return array[--n];
    }

    public void mostrar() {
        for (int i = 0; i < n; i++) {
            System.out.println(array[i].format());
        }
    }
}

public class Q9_TP2 {

    private static Veiculo pesquisarPorId(Veiculo[] todos, int id) {
        for (Veiculo v : todos) {
            if (v.getId() == id) {
                return v;
            }
        }
        return null;
    }

    public static void main(String[] args) {
        Veiculo[] todosVeiculos = LeitorCsv.ler("/tmp/veiculos.csv");
        Lista lista = new Lista(2000);
        Scanner scanner = new Scanner(System.in);

        // Parte 1: Inserções iniciais
        while (scanner.hasNextLine()) {
            String linha = scanner.nextLine().trim();
            if (linha.equals("FIM") || linha.equals("-1")) {
                break;
            }
            if (linha.length() > 0) {
                int id = Integer.parseInt(linha);
                Veiculo v = pesquisarPorId(todosVeiculos, id);
                if (v != null) {
                    lista.inserirFim(v);
                }
            }
        }

        // Parte 2: Comandos de inserção e remoção
        if (scanner.hasNextInt()) {
            int q = scanner.nextInt();
            scanner.nextLine(); // Consome a quebra de linha

            for (int i = 0; i < q; i++) {
                if (!scanner.hasNextLine()) break;
                String linha = scanner.nextLine().trim();
                if (linha.length() == 0) continue;

                String[] tokens = linha.split("\\s+");
                String comando = tokens[0];

                if (comando.equals("II")) {
                    int id = Integer.parseInt(tokens[1]);
                    lista.inserirInicio(pesquisarPorId(todosVeiculos, id));
                } else if (comando.equals("IF")) {
                    int id = Integer.parseInt(tokens[1]);
                    lista.inserirFim(pesquisarPorId(todosVeiculos, id));
                } else if (comando.equals("I")) {
                    int pos = Integer.parseInt(tokens[1]);
                    int id = Integer.parseInt(tokens[2]);
                    lista.inserir(pesquisarPorId(todosVeiculos, id), pos);
                } else if (comando.equals("RI")) {
                    Veiculo r = lista.removerInicio();
                    if (r != null) {
                        System.out.println("(R) " + r.getMarca() + " " + r.getModelo());
                    }
                } else if (comando.equals("RF")) {
                    Veiculo r = lista.removerFim();
                    if (r != null) {
                        System.out.println("(R) " + r.getMarca() + " " + r.getModelo());
                    }
                } else if (comando.equals("R")) {
                    int pos = Integer.parseInt(tokens[1]);
                    Veiculo r = lista.remover(pos);
                    if (r != null) {
                        System.out.println("(R) " + r.getMarca() + " " + r.getModelo());
                    }
                }
            }
        }

        // Exibe os elementos remanescentes na lista
        lista.mostrar();
        scanner.close();
    }
}