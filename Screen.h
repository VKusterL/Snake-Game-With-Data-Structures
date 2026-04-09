//
// Created by viniciuskl on 10/05/25.
//

#ifndef SCREEN_H
#define SCREEN_H

//A classe Screen representará a tela do jogo (e terá funções para acessar cada “pixel” dessa tela)

//Essa classe representará o estado da tela do jogo (iremos ler os dados de um objeto do tipo screen para desenhar o jogo na tela).
//É basicamente uma matriz dinâmica representando a tela. Cada objeto da tela é representado por um código (inteiro) inteiro distinto.

class Screen {
public:
    // Constantes que representam os tipos de elementos na tela
    static const int FOOD = 1;   // Representa comida
    static const int SNAKE = 2;  // Representa a cobra
    static const int EMPTY = 0;  // Representa espaço vazio
    static const int WALL = -1;  // Representa uma parede ou fora da tela

    // Cria uma tela de altura heigth_ e comprimento width_
    Screen(int height_, int width_);
    ~Screen();

    // Retorna a largura da tela
    int getWidth() const;

    // Retorna a altura da tela
    int getHeight() const;

    // Retorna o valor de um pixel na posição (r, c)
    // Retorna WALL se a posição estiver fora da tela
    int get(int r, int c) const;

    // Define o valor de um pixel na posição (r, c)
    void set(int r, int c, int value);

private:
    int width, height; // Largura e altura da tela
    int **data;        // Matriz compacta de pixels (por colunas)
    int *dataHeight;   // Altura de cada coluna (em pixels)

};


#endif //SCREEN_H
