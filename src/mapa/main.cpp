/**
 * Arquivo com a função principal do programa, que executa os testes das classes Paleta, Imagem e Terreno.
 */
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include "../paleta/paleta.h"
#include "../imagem/imagem.h"
#include "../terreno/terreno.h"
// integre aqui as demais classes para criar o seu programa, conforme especificado no enunciado da última etapa do projeto.
// pedir ao usuario: nomes dos arquivos e n.

int main() {
    // inicializa o gerador de números aleatórios uma única vez no programa.
    std::srand(time(nullptr));
    std::string nomePaleta, nomeImagem;
    int n;
    char relevo;

    std::cout << "Digite o nome do arquivo contendo a paleta de cores: ";
    std::cin >> nomePaleta;
    std::cout << "Digite n: ";
    std::cin >> n;
    std::cout << "Digite o nome do arquivo que quer salvar a imagem PPM: ";
    std::cin >> nomeImagem;
    std::cout << "Quer a imagem com relevo? Digite 'S' para sim e 'N' para não: ";
    std::cin >> relevo;

    bool temSombra = (relevo=='s' || relevo=='S') ? true : false;

    // caminhos
    const std::string DIR_PALETAS = "dados/paletas/" + nomePaleta;
    const std::string DIR_SAIDA   = "saida/" + nomeImagem;

    Paleta paleta(DIR_PALETAS);
    Terreno terreno;
    terreno.gerarTerreno(n, 0.5);
    terreno.gerarImagem(paleta, temSombra).salvarPPM(DIR_SAIDA);

    return 0;
}