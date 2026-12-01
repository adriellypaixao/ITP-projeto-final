#include "terreno.h"
#include "../imagem/imagem.h"
#include "../paleta/paleta.h"
#include <fstream>
#include <cmath>
#include <cstdlib>
#include <iostream>

void Terreno::alocar(int n){
    this->linhas = (pow(2, n) + 1);
    this->colunas = (pow(2, n) + 1);
    this->matriz = new int*[linhas];
    for (int i = 0; i < linhas; i++) {
        matriz[i] = new int[colunas];
    }
}
void Terreno::inicializar() {
    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            matriz[i][j] = -1;
        }
    }
}

void Terreno::liberar(){
    for (int i = 0; i < linhas; i++) {
        delete[] matriz[i];
    }
    delete[] matriz;
}

void Terreno::randomizarCantos() {
    matriz[0][0] = (std::rand() % 1001); // Gera um número aleatório entre 0 e 1000
    matriz[0][colunas-1] = (std::rand() % 1001);
    matriz[linhas-1][0] = (std::rand() % 1001);
    matriz[linhas-1][colunas-1] = (std::rand() % 1001);
}

float Terreno::randomizarRugosidade(float rugosidade) {
    return (std::rand() % 2001 - 1000) * rugosidade; // Gera um número entre -1000 e 1000 e multiplica pela rugosidade
}

int Terreno::retornaMediaDiamond(int i, int j, int distancia, float rugosidade) {
    distancia/=2;
    
    int p1 = matriz[i-distancia][j - distancia];
    int p2 = matriz[i+distancia][j - distancia];
    int p3 = matriz[i-distancia][j + distancia];
    int p4 = matriz[i+distancia][j + distancia];
    
    int media = (p1 + p2 + p3 + p4) / 4;
    media+= randomizarRugosidade(rugosidade);
    return media;
}

void Terreno::diamond(int distancia, float rugosidade) {
    int linha_atual = distancia/2;
    int coluna_atual = distancia/2;
    
    for (int i = linha_atual; i < linhas; i += distancia) {
        for (int j = coluna_atual; j < colunas; j += distancia) {
            matriz[i][j] = retornaMediaDiamond(i, j, distancia, rugosidade);
        }
    }
}

int Terreno::retornaMediaSquare(int i, int j, int metade, float rugosidade) {
    int p1 = ((i - metade) >= 0) ? matriz[i - metade][j] : 0; // ponto de cima 
    int p2 = ((j - metade) >= 0) ? matriz[i][j - metade] : 0; // ponto da esquerda
    int p3 = ((j + metade) < colunas) ? matriz[i][j + metade] : 0; // ponto da direita
    int p4 = ((i + metade) < linhas) ? matriz[i + metade][j] : 0; // ponto de baixo 
    
    int qtd_pontos = 4;
    
    if (i == 0 || i == (linhas - 1) || j == 0 || j == (colunas - 1) ) { //bordas: só vai ter 3 pontos pŕoximos
        qtd_pontos -= 1; 
    }
    int media = (p1 + p2 + p3 + p4) / qtd_pontos;
    media += randomizarRugosidade(rugosidade);
    return media;
}

void Terreno::square(int distancia, float rugosidade) {
    int metade = distancia/2;
    
    bool comecaDeslocado = true;
    for (int i = 0; i < linhas; i += metade) {
        if (comecaDeslocado) {
            for (int j = metade; j < colunas; j+=distancia) {
                matriz[i][j] = retornaMediaSquare(i, j, metade, rugosidade);
            }
        }
        else { // começar a preencher pela coluna 0
            for (int j = 0; j < colunas; j+=distancia) {
                matriz[i][j] = retornaMediaSquare(i, j, metade, rugosidade);
            }
        }
        comecaDeslocado = (comecaDeslocado == true) ? false : true; // inverter valores: se tá true, troca pra false e vice-versa
    }
}

int Terreno::maximoValor() const {
    int max = matriz[0][0];
    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            if (matriz[i][j] > max) {
                max = matriz[i][j];
            }
        }
    }
    return max;
}

int Terreno::minimoValor() const {
    int min = matriz[0][0];
    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            if (matriz[i][j] < min) {
                min = matriz[i][j];
            }
        }
    }
    return min;
}

void Terreno::sombrear(Imagem& imagem) const {
    for (int i=1; i<linhas; i++) {
        for (int j=1; j<colunas; j++) {
            int altitudeAtual = matriz[i][j];
            int altitudeVizinho = matriz[i-1][j-1];
            int diferenca = altitudeVizinho - altitudeAtual;
            
            if (diferenca>0) {
                Pixel pixel = imagem.obterPixel(i, j);
                float fator = 0.8;
                pixel.r *= fator;
                pixel.g *= fator;
                pixel.b *= fator;
                imagem.definePixel(i, j, pixel);
            }
        }
    }
}
// MÉTODOS PÚBLICOS: ----------------------------------------------------------------
Terreno::Terreno() {
    this->linhas = 0;
    this->colunas = 0;
    this->matriz = nullptr;
}

Terreno::Terreno(int n) {
    alocar(n); // 2 ^ n + 1
    inicializar();
}

Terreno::~Terreno() {
    liberar();
}


int Terreno::obterAltitude(int linha, int coluna) const {
    return matriz[linha][coluna];
}

int Terreno::obterQtdColunas() const {
    return colunas;
}

int Terreno::obterQtdLinhas() const {
    return linhas;
}

void Terreno::definirAltitude(int linha, int coluna, int altitude) {
    matriz[linha][coluna] = altitude;
}

bool Terreno::gerarTerreno(int n, float rugosidade) {
    if (n <= 0 || rugosidade < 0.0) {
        return false;
    }
    
    int dimensao = pow(2, n) + 1;
    if (dimensao != linhas || dimensao != colunas || matriz == nullptr) {
        liberar();
        alocar(n);
        inicializar();
    }

    if (matriz[0][0] == -1 || matriz[0][colunas-1] == -1 || matriz[linhas-1][0] == -1 || matriz[linhas-1][colunas-1] == -1) {
        randomizarCantos();
    }

    for (int distancia = pow(2, n); distancia > 1; distancia /= 2, rugosidade*=0.5) {
        diamond(distancia, rugosidade);
        square(distancia, rugosidade);
    }
    return true;
}

bool Terreno::salvarTerreno(const std::string& nomeArquivo) const {
    std::ofstream arquivo(nomeArquivo);

    if (!arquivo) {
        return false; // não conseguiu abrir o arquivo
    }
    arquivo << linhas << " " << colunas << "\n"; 
    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            arquivo << matriz[i][j] << " ";
        }
        arquivo << "\n";
    }
    arquivo.close();
    return true;
}

bool Terreno::lerTerreno(const std::string& nomeArquivo, int n) {
    std::ifstream arquivo(nomeArquivo);

    if (!arquivo.is_open() || arquivo.fail()) return false;

    int linhas, colunas, altitude;
    arquivo >> linhas >> colunas;

    liberar();
    alocar(n);

    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            arquivo >> altitude;
            matriz[i][j] = altitude;
        }
    }
    arquivo.close();
    return true;
}

Imagem Terreno::gerarImagem(const Paleta& paleta, bool sombra) const {
    Imagem imagem(colunas, linhas);

    int max = maximoValor();
    int min = minimoValor();
    int quantidade = paleta.obterQuantidade();
    int range = (float)((max - min) / quantidade);
    if(range == 0) range = 1.0;

    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            int altitude = matriz[i][j];
            int indexCor = (int)((altitude - min) / range);

            if (indexCor >= quantidade) {
                indexCor = quantidade - 1;
            }
            Cor cor = paleta.obterCor(indexCor);
            Pixel pixel{cor.r, cor.g, cor.b};
            imagem.definePixel(i, j, pixel);
        }
    }
    if (sombra) sombrear(imagem);
    return imagem;
}