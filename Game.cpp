//
// Created by viniciuskl on 12/05/25.
//

#include "Game.h"
#include <iostream>

// Construtor: inicializa tela, cobra e movimento inicial (para a direita)
Game::Game(const int h, const int w, const int snakeSize): screen(h, w), snake(snakeSize), numFood(0), oldR(0), oldC(1) {}

// Retorna a tela atual desenhada com a cobra e as comidas
const Screen& Game::getScreen(){
    // Limpa a tela sempre que uma nova chamada de getScreen ocorrer
    for (int r = 0; r < screen.getHeight(); ++r) {
        for (int c = 0; c < screen.getWidth(); ++c) {
            screen.set(r, c, Screen::EMPTY);
        }
    }
    // Desenha a cobra
    snake.draw(screen, Screen::SNAKE);
    // Desenha as frutas
    for (int i = 0; i < numFood; i++) {
        screen.set(food[i].r, food[i].c, Screen::FOOD);
    }
    return screen;
}

// Avança uma iteração do jogo
bool Game::step(const int dr, const int dc) {
    // Atualiza os TTLs
    for (int i = 0; i < numFood; i++) {
        food[i].ttl--;
        //se algum deles for < 0, removo
        if (food[i].ttl < 0) {
            int posR = food[i].r;
            int posC = food[i].c;
            if (numFood == 10 && i == numFood-1) {
                numFood--;
            }
            else {
                for (int j = i; j < numFood-1; j++) {
                    food[j] = food[j+1];
                }
                numFood--;
                screen.set(posR, posC, Screen::EMPTY);
            }
            i--;
        }
    }

    // Pega a posição atual da cabeça
    int headR = snake.last->r;
    int headC = snake.last->c;

    // Trata o caso de posições inválidas
    int ndR = dr, ndC = dc;
    if (ndR == -oldR && ndC == -oldC) {
        ndR = oldR;
        ndC = oldC;
    }

    // Nova posição que será efetivamente usada
    int newR = headR + ndR;
    int newC = headC + ndC;

    // Verifica se a cobra encostou em uma parede
    if (screen.get(newR, newC) == Screen::WALL) return false;

    // Verifica se a cobra encostou nela mesma
    bool foundSnake = false;
    for (Snake::Node* cur = snake.first; cur != nullptr; cur = cur->next) {
        if (cur->r == newR && cur->c == newC) {
            foundSnake = true;
            break;
        }
    }
    if (foundSnake) return false;

    // Verifica se a cobra passou por alguma comida
    bool grow = false; // Variável que controla se a cobra comeu ou não
    if (screen.get(newR, newC) == Screen::FOOD) {
        grow = true;
        //retira a comida da lista
        for (int i = 0; i < numFood; i++) {
            if (food[i].r == newR && food[i].c == newC) {
                if (numFood == 10 && i == numFood-1) {
                    numFood--;
                    break;
                }
                else {
                    for (int j = i; j < numFood-1; j++) {
                        food[j] = food[j+1];
                    }
                    numFood--;
                    break;
                }
            }
        }
    }

    snake.move(ndR, ndC, grow);
    // Atualiza a antiga iteração
    oldR = ndR;
    oldC = ndC;
    return  true;
}

// Adiciona comida se a posição estiver vazia e tiver espaço
void Game::addFood(const int r, const int c, const int ttl) {
    if (numFood == 10) return;

    // Verifica se a cobra está na posição
    for (Snake::Node* cur = snake.first; cur != nullptr; cur = cur->next) {
        if (cur->r == r && cur->c == c) {
            return;
        }
    }

    // Verifica se a posição está dentro dos limites da tela
    if (r < 0 || r >= screen.getHeight() || c < 0 || c >= screen.getWidth()) {
        return;
    }

    // Verifica se já existe comida nessa posição
    for (int i = 0; i < numFood; i++) {
        if (food[i].r == r && food[i].c == c) {
            return;
        }
    }

    food[numFood].r = r;
    food[numFood].c = c;
    food[numFood].ttl = ttl;

    numFood++;
}

int Game::getNumFood() const {
    return numFood;
}
