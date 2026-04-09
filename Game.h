//
// Created by viniciuskl on 10/05/25.
//

#ifndef GAME_H
#define GAME_H
#include "Screen.h"
#include "Snake.h"


//A clase Game, por sua vez, representará a lógica do jogo (tendo funções para mover a cobra, adicionar comida ao jogo, etc)
//Essa classe representará a lógica do jogo, e armazenará objetos das outras duas classes.

class Game {
public:
    Game(int h, int w, int snakeSize);

    const Screen& getScreen();

    // Realiza uma iteração do jogo; move a cobra e processa colisões/comidas
    bool step(int dr, int dc);

    // Adiciona uma comida na posição (r,c) com tempo de vida ttl
    void addFood(int r, int c, int ttl);

    // Retorna a quantidade de comidas
    int getNumFood() const;
private:
    // Estrutura que representa uma comida
    struct Food {
        int r, c, ttl;  // posição (linha, coluna) e tempo de vida restante
    };

    Food food[10];         // Vetor com no máximo 10 comidas
    int numFood;         // Número atual de comidas

    int oldR, oldC;    // Direção do último movimento

    Snake snake;
    Screen screen;
};


#endif //GAME_H
