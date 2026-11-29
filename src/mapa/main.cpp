/**
 * Arquivo com a função principal do programa, que executa os testes das classes Paleta, Imagem e Terreno.
 */
#include <cstdlib>
#include <ctime>
#include <iostream>
#include "../paleta/paleta.h"
#include "../imagem/imagem.h"
#include "../terreno/terreno.h"
// integre aqui as demais classes para criar o seu programa, conforme especificado no enunciado da última etapa do projeto.
// pedir ao usuario: nomes dos arquivos e n.

int main() {
    // inicializa o gerador de números aleatórios uma única vez no programa.
    std::srand(time(nullptr));
    Paleta paleta("cores.hex");
    Terreno terreno;
    terreno.gerarTerreno(10, 0.5);
    terreno.gerarImagem(paleta, true).salvarPPM("terreno.ppm");

    return 0;
}