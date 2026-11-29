#pragma once
#include <string>
#include "../imagem/imagem.h"
#include "../paleta/paleta.h"
class Terreno {
    private:
        float** matriz;
        int linhas;
        int colunas;

        void alocar(int n);
        void liberar();
        void randomizarCantos();
        float randomizarRugosidade(float rugosidade);
        void diamondSquare(int distancia, float rugosidade);
        float retornaMediaDiamond(int i, int j, int distancia, float rugosidade);
        void diamond(int distancia, float rugosidade);
        float retornaMediaSquare(int i, int j, int distancia, float rugosidade);
        void square(int distancia, float rugosidade);
        float maximoValor() const;
        float minimoValor() const;
        void sombrear(Imagem& imagem) const;

    public:
        Terreno();
        Terreno(int n);
        ~Terreno();
        bool gerarTerreno(int n, float rugosidade);
        float obterAltitude(int linha, int coluna) const;
        int obterQtdColunas() const;
        int obterQtdLinhas() const; 
        void definirAltitude(int linha, int coluna, float altitude);
        bool salvarTerreno(const std::string& nomeArquivo) const;
        bool lerTerreno(const std::string& nomeArquivo);
        Imagem gerarImagem(const Paleta& paleta, bool sombra) const;

};