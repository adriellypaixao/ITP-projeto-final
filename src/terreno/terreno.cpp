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
    this->matriz = new float*[linhas];
    for (int i = 0; i < linhas; i++) {
        matriz[i] = new float[colunas];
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

void Terreno::diamondSquare(int distancia, float rugosidade) {
    diamond(distancia, rugosidade);
    square(distancia, rugosidade);
}

float Terreno::retornaMediaDiamond(int i, int j, int distancia, float rugosidade) {
    distancia/=2;
    
    float p1 = matriz[i-distancia][j - distancia];
    float p2 = matriz[i+distancia][j - distancia];
    float p3 = matriz[i-distancia][j + distancia];
    float p4 = matriz[i+distancia][j + distancia];
    
    float media = (p1 + p2 + p3 + p4) / 4;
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
 
float Terreno::retornaMediaSquare(int i, int j, int metade, float rugosidade) {
    float p1 = ((i - metade) >= 0) ? matriz[i - metade][j] : 0; // ponto de cima 
    float p2 = ((j - metade) >= 0) ? matriz[i][j - metade] : 0; // ponto da esquerda
    float p3 = ((j + metade) < colunas) ? matriz[i][j + metade] : 0; // ponto da direita
    float p4 = ((i + metade) < linhas) ? matriz[i + metade][j] : 0; // ponto de baixo 
    
    float qtd_pontos = 4.0;
    
    // definir a média:
    if (i == 0 || i == (linhas - 1) || j == 0 || j == (colunas - 1) ) { //bordas, só vai ter 3 pontos pŕoximos
        qtd_pontos -= 1.0; 
    }
    
    float media = (p1 + p2 + p3 + p4) / qtd_pontos;
    media+= randomizarRugosidade(rugosidade);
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

float Terreno::maximoValor() const {
    float max = matriz[0][0];
    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            if (matriz[i][j] > max) {
                max = matriz[i][j];
            }
        }
    }
    return max;
}

float Terreno::minimoValor() const {
    float min = matriz[0][0];
    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            if (matriz[i][j] < min) {
                min = matriz[i][j];
            }
        }
    }
    return min;
}

Terreno::Terreno() {
    this->linhas = 0;
    this->colunas = 0;
    this->matriz = nullptr;
}

Terreno::Terreno(int n) {
    alocar(n); // 2 ^ n + 1

    // inicializar a matriz
    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            matriz[i][j] = -1.0;
        }
    }
}

Terreno::~Terreno() {
    liberar();
}

bool Terreno::gerarTerreno(int n, float rugosidade) {
    if (n <= 0 || rugosidade < 0.0) {
        return false;
    }
    if (pow(2, n) + 1 != linhas || pow(2, n) + 1 != colunas || matriz == nullptr) {
        liberar();
        alocar(n);
        for (int i = 0; i < linhas; i++) {
            for (int j = 0; j < colunas; j++) {
                matriz[i][j] = -1.0;
            }
        }
    }
    if(matriz[0][0] == -1 || matriz[0][colunas-1] == -1 || matriz[linhas-1][0] == -1 || matriz[linhas-1][colunas-1] == -1) {
        randomizarCantos();
    }
    for (int distancia = pow(2, n); distancia > 1; distancia /= 2, rugosidade*=0.5) {
        diamondSquare(distancia, rugosidade);
    }
    // APENAS PARA TESTE, LEMBRAR DE APAGAR DEPOIS
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) std::cout << matriz[i][j] << " ";
        std::cout << "\n";
    }
    return true;
}

float Terreno::obterAltitude(int linha, int coluna) const {
    return matriz[linha][coluna];
}

int Terreno::obterQtdColunas() const {
    return colunas;
}

int Terreno::obterQtdLinhas() const {
    return linhas;
}

void Terreno::definirAltitude(int linha, int coluna, float altitude) {
    matriz[linha][coluna] = altitude;
}

bool Terreno::salvarTerreno(const std::string& nomeArquivo) const {
    std::ofstream arquivo(nomeArquivo);

    if (!arquivo) {
        return false; // não conseguiu abrir o arquivo
    }
    //dimensoes da matriz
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

bool Terreno::lerTerreno(const std::string& nomeArquivo) {
    std::ifstream arquivo(nomeArquivo);

    int linhas, colunas, altitude;
    arquivo >> linhas >> colunas;

    if (!arquivo.is_open() || arquivo.fail()) return false;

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

    float max = maximoValor();
    float min = minimoValor();
    float quantidade = paleta.obterQuantidade();
    std::cout << "QUANTIDADE: " << quantidade << "\n";
    float range = (float)(max - min) / quantidade;
    if(range == 0) range = 1.0;
    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            float altitude = matriz[i][j];
            //std::cout << "altitude = " << altitude << "\n";
            int indexCor = (int)(altitude - min) / range;
            if (indexCor >= quantidade) {
                indexCor = quantidade - 1;
            }
            //if (j==0) std::cout << "indexCor = " << indexCor << "\n";
            Cor cor = paleta.obterCor(indexCor);
            //if (j==0) std::cout << (int)cor.r << " " << (int)cor.g << " " << (int)cor.b << "\n";
            Pixel pixel{cor.r, cor.g, cor.b};
            imagem.definePixel(j, i, pixel);
        }
    }
    if(sombra){
        sombrear(imagem);
    }
    return imagem;
}

void Terreno::sombrear(Imagem& imagem) const {
    for (int i=1; i<linhas; i++) {
        for (int j=1; j<colunas; j++) {
            float altitudeAtual = matriz[i][j];
            float altitudeVizinho = matriz[i-1][j-1];
            
            float diferenca = altitudeVizinho - altitudeAtual;

            if (diferenca>0) {
                Pixel pixel = imagem.obterPixel(i, j);
                float fator = 0.5;
                pixel.r *= fator;
                pixel.g *= fator;
                pixel.b *= fator;
                imagem.definePixel(i, j, pixel);
            }
        }
    }
}

