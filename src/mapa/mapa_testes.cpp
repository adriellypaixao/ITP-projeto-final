#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "../doctest.h"
#include "../paleta/paleta.h"
#include "../imagem/imagem.h"
#include "../terreno/terreno.h"

// caminhos.h
const std::string DIR_MAPAS   = "dados/mapas/";
const std::string DIR_PALETAS = "dados/paletas/";
const std::string DIR_SAIDA   = "saida/";

TEST_CASE("Gerando imagem 9x9 com paleta simplificada") {
    Paleta paleta(DIR_PALETAS + "cores_simplificadas.hex");
    Terreno terreno;
    CHECK(terreno.lerTerreno(DIR_MAPAS + "mapa_teste.txt", 3) == true);
    terreno.gerarImagem(paleta, false).salvarPPM( DIR_SAIDA + "imagem9x9.ppm");
}

TEST_CASE("Gerando imagem 9x9 com paleta simplificada COM sombreamento") {
    Paleta paleta(DIR_PALETAS + "cores_simplificadas.hex");
    Terreno terreno;
    CHECK(terreno.lerTerreno(DIR_MAPAS + "mapa_teste.txt", 3) == true);
    terreno.gerarImagem(paleta, true).salvarPPM(DIR_SAIDA + "imagem9x9_sombreamento.ppm");
}

TEST_CASE("Gerando a imagem do FLuminense") {
    Paleta paleta(DIR_PALETAS + "cores_simplificadas.hex");
    Terreno terreno;
    CHECK(terreno.lerTerreno(DIR_MAPAS + "mapa_fluminense.txt", 6) == true);
    terreno.gerarImagem(paleta, false).salvarPPM(DIR_SAIDA + "imagem_fluminense.ppm");
}