#pragma once
#include <string>
#include "../imagem/imagem.h"
#include "../paleta/paleta.h"

class Terreno {
    private:
        int** matriz;
        int linhas;
        int colunas;

        void alocar(int n);
        void inicializar();
        void liberar();
        void randomizarCantos();
        float randomizarRugosidade(float rugosidade);
        int retornaMediaDiamond(int i, int j, int distancia, float rugosidade);
        void diamond(int distancia, float rugosidade);
        int retornaMediaSquare(int i, int j, int distancia, float rugosidade);
        void square(int distancia, float rugosidade);
        int maximoValor() const;
        int minimoValor() const;
        void sombrear(Imagem& imagem) const;

    public:
        Terreno();
        Terreno(int n);
        ~Terreno();
        int obterAltitude(int linha, int coluna) const;
        int obterQtdColunas() const;
        int obterQtdLinhas() const; 
        void definirAltitude(int linha, int coluna, int altitude);
        bool gerarTerreno(int n, float rugosidade);
        bool salvarTerreno(const std::string& nomeArquivo) const;
        bool lerTerreno(const std::string& nomeArquivo, int n);
        Imagem gerarImagem(const Paleta& paleta, bool sombra) const;

};