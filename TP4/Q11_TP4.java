import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.Locale;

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
            String linha = br.readLine(); // Pula cabeçalho
            while ((linha = br.readLine()) != null) {
                linha = linha.trim();
                if (linha.length() > 0) {
                    if (count == veiculos.length) {
                        Veiculo[] novo = new Veiculo[veiculos.length * 2];
                        for (int i = 0; i < count; i++) {
                            novo[i] = veiculos[i];
                        }
                        veiculos = novo;
                    }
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

class Celula {
    public Veiculo elemento;
    public Celula prox;

    public Celula(Veiculo elemento) {
        this.elemento = elemento;
        this.prox = null;
    }
}

class Lista {
    private Celula primeiro;
    private Celula ultimo;

    public Lista() {
        this.primeiro = null;
        this.ultimo = null;
    }

    public void inserirFim(Veiculo elemento) {
        Celula nova = new Celula(elemento);
        if (primeiro == null) {
            primeiro = nova;
            ultimo = nova;
        } else {
            ultimo.prox = nova;
            ultimo = nova;
        }
    }

    public Veiculo pesquisar(String modelo) {
        Celula atual = primeiro;
        while (atual != null) {
            if (atual.elemento.getModelo().equals(modelo)) {
                return atual.elemento;
            }
            atual = atual.prox;
        }
        return null;
    }
}

class HashIndireta {
    private Lista[] tabela;
    private int tamTab;

    public HashIndireta() {
        this(31);
    }

    public HashIndireta(int tamTab) {
        this.tamTab = tamTab;
        this.tabela = new Lista[tamTab];
        for (int i = 0; i < tamTab; i++) {
            this.tabela[i] = new Lista();
        }
    }

    private int h(String modelo) {
        int soma = 0;
        for (int i = 0; i < modelo.length(); i++) {
            soma += (int) modelo.charAt(i);
        }
        return soma % tamTab;
    }

    public void inserir(Veiculo elemento) {
        if (elemento != null) {
            int pos = h(elemento.getModelo());
            tabela[pos].inserirFim(elemento);
        }
    }

    public int pesquisar(String modelo) {
        int pos = h(modelo);
        Veiculo encontrado = tabela[pos].pesquisar(modelo);

        if (encontrado != null) {
            System.out.println(pos + " " + encontrado.format());
            return pos;
        } else {
            System.out.println(-1);
            return -1;
        }
    }
}

public class Q11_TP4 {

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
        HashIndireta hash = new HashIndireta(31);

        try {
            BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
            String linha;

            while ((linha = br.readLine()) != null) {
                linha = linha.trim();
                if (linha.equals("-1") || linha.equals("FIM")) {
                    break;
                }
                if (linha.length() > 0) {
                    int id = Integer.parseInt(linha);
                    Veiculo v = buscarPorId(baseDados, id);
                    if (v != null) {
                        hash.inserir(v);
                    }
                }
            }

            while ((linha = br.readLine()) != null) {
                linha = linha.trim();
                if (linha.equals("FIM") || linha.equals("-1")) {
                    break;
                }
                if (linha.length() > 0) {
                    hash.pesquisar(linha);
                }
            }

            br.close();
        } catch (Exception e) {
            e.printStackTrace();
        }
    }
}