# ITP – Projeto Final: Geração de Terreno

Projeto final da disciplina de Introdução às Técnicas de Programação (ITP) do B.T.I - UFRN, desenvolvido em C++ por **[Adrielly Paixão](https://github.com/adriellypaixao)** e **[Carlos V. Gomes](https://github.com/CarViis)** no semestre 2026.2.

Este projeto gera terrenos de forma procedural e os transforma em imagens. A partir de um mapa de altitudes (ou de cantos definidos aleatoriamente), o programa preenche o terreno com o algoritmo diamond-square (deslocamento do ponto médio), que calcula as altitudes intermediárias com um pequeno fator de aleatoriedade. Em seguida, cada altitude é associada a uma cor de uma paleta em formato .hex, e o resultado é salvo como uma imagem PPM. Opcionalmente, a imagem pode ser gerada com sombreamento, que realça o relevo do terreno.

## Estrutura de diretórios
```
ITP-projeto-final/
├── build/        //Arquivos compilados (executáveis)
├── dados/
│   ├── mapas/    //Mapas de altitude de entrada (.txt)
│   └── paletas/  //Paletas de cores (.hex)
├── descricao/    //Enunciado do projeto (etapas em .md) e imagens explicativas
├── saida/        //Imagens geradas pelo programa (.ppm)
├── src/
│   ├── imagem/   //Código de representação e gravação de imagens (PPM)
│   ├── mapa/     Programa principal (main.cpp) e testes do mapa
│   ├── paleta/   Classe Paleta: leitura e consulta das cores
│   ├── terreno/  Classe Terreno: leitura do mapa, geração e imagem
│   └── doctest.h Biblioteca de testes unitários (doctest)
├── .gitignore
└── README.md
```

## Requisitos
 
- Linux
- Compilador `g++` com suporte a C++11 ou superior
## Como compilar e executar (Linux)
 
Todos os comandos devem ser executados **a partir da raiz do projeto**, pois os caminhos dos arquivos de dados são relativos a ela.
 
### Programa principal

```bash
g++ src/mapa/main.cpp src/paleta/paleta.cpp src/imagem/imagem.cpp src/terreno/terreno.cpp -o build/programa
./build/programa
```

### Testes

##### Classe paleta
```bash
g++ src/paleta/paleta_testes.cpp src/paleta/paleta.cpp -o build/paleta
./build/paleta
```
##### Classe Imagem
```bash
g++ src/imagem/imagem_testes.cpp src/imagem/imagem.cpp -o build/imagem
./build/imagem
```

##### Classe Terreno
```bash
g++ src/terreno/terreno_testes.cpp src/terreno/terreno.cpp src/paleta/paleta.cpp src/imagem/imagem.cpp -o build/terreno
./build/terreno
```

##### Teste de geração de imagem a partir de mapas fixos
```bash
g++ src/mapa/mapa_testes.cpp src/paleta/paleta.cpp src/imagem/imagem.cpp src/terreno/terreno.cpp -o build/teste
./build/teste
```
## Como ver a imagem gerada
 
As imagens são salvas em formato **PPM** na pasta `saida/`. Para abrir no Linux:
 
```bash
xdg-open saida/terreno.ppm
```
 
Se o seu sistema não abrir arquivos PPM, converta para PNG com `convert saida/terreno.ppm saida/terreno.png` ou use uma extensão de visualização de PPM no VS Code.
 
## Autores
 
- Adrielly Mirella Paixão
- Carlos Vinícius Gomes da Cunha