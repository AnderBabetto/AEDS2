import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.IOException;
import java.util.Locale;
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

    private static String formatConsumo(double val) {
        if (val == (long) val) {
            return String.valueOf((long) val);
        } else {
            return String.format(Locale.US, "%.2f", val);
        }
    }

    public String format() {
        StringBuilder combSb = new StringBuilder("[");
        if (combustivel != null) {
            for (int i = 0; i < combustivel.length; i++) {
                if (i > 0) combSb.append(",");
                combSb.append(combustivel[i]);
            }
        }
        combSb.append("]");

        return "[" + id + " ## " + marca + " ## " + modelo + " ## " + ano + " ## " +
               categoria + " ## " + combSb.toString() + " ## " + cilindros + " ## " +
               cilindrada + " ## " + transmissao + " ## " + tracao + " ## " +
               formatConsumo(consumoCidade) + " ## " + formatConsumo(consumoEstrada) + " ## " +
               co2 + " ## " + turbo + " ## " + (dataRegistro != null ? dataRegistro.format() : "") + "]";
    }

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
            String linha = br.readLine();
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

public class Q4_TP4 {

    private static int comparar(Veiculo a, Veiculo b) {
        int comp = Double.compare(a.getCo2(), b.getCo2());
        if (comp != 0) {
            return comp;
        }
        return a.getTransmissao().compareTo(b.getTransmissao());
    }

    private static void swap(Veiculo[] arr, int i, int j) {
        Veiculo temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    public static void heapsortParcial(Veiculo[] array, int n, int k) {
        if (k <= 0 || n <= 0) {
            return;
        }

        int limite = (n < k) ? n : k;
        Veiculo[] tmp = new Veiculo[limite + 1];

        for (int i = 0; i < limite; i++) {
            tmp[i + 1] = array[i];
        }

        for (int tamHeap = 2; tamHeap <= limite; tamHeap++) {
            subir(tmp, tamHeap);
        }

        for (int i = limite; i < n; i++) {
            if (comparar(array[i], tmp[1]) < 0) {
                tmp[1] = array[i];
                reconstruir(tmp, limite);
            }
        }

        int tamHeap = limite;
        while (tamHeap > 1) {
            swap(tmp, 1, tamHeap--);
            reconstruir(tmp, tamHeap);
        }

        for (int i = 0; i < limite; i++) {
            array[i] = tmp[i + 1];
        }
    }

    private static void subir(Veiculo[] arr, int tam) {
        int i = tam;
        while (i > 1 && comparar(arr[i], arr[i / 2]) > 0) {
            swap(arr, i, i / 2);
            i /= 2;
        }
    }

    private static void reconstruir(Veiculo[] arr, int tam) {
        int i = 1;
        while (i <= tam / 2) {
            int filho = 2 * i;
            if (filho < tam && comparar(arr[filho + 1], arr[filho]) > 0) {
                filho++;
            }
            if (comparar(arr[filho], arr[i]) > 0) {
                swap(arr, i, filho);
                i = filho;
            } else {
                break;
            }
        }
    }

    private static Veiculo buscarPorId(Veiculo[] veiculos, int id) {
        for (Veiculo v : veiculos) {
            if (v != null && v.getId() == id) {
                return v;
            }
        }
        return null;
    }

    public static void main(String[] args) {
        Veiculo[] baseDados = LeitorCsv.ler("/tmp/veiculos.csv");
        Scanner sc = new Scanner(System.in);
        Veiculo[] selecionados = new Veiculo[1000];
        int n = 0;
        int k = 10;

        while (sc.hasNextLine()) {
            String linha = sc.nextLine().trim();
            if (linha.equals("FIM") || linha.equals("-1")) {
                break;
            }
            if (linha.length() > 0) {
                int id = Integer.parseInt(linha);
                Veiculo v = buscarPorId(baseDados, id);
                if (v != null && n < selecionados.length) {
                    selecionados[n++] = v;
                }
            }
        }
        sc.close();

        int limite = (n < k) ? n : k;
        if (n > 0) {
            heapsortParcial(selecionados, n, k);
        }

        for (int i = 0; i < limite; i++) {
            System.out.println(selecionados[i].format());
        }
    }
}