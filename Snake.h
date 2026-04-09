//
// Created by viniciuskl on 10/05/25.
//

#ifndef SNAKE_H
#define SNAKE_H
#include "Screen.h"

//A classe Snake será utilizada para representar a cobra (e terá funções para movê-la e desenhá-la em uma “tela”)
//A classe Snake armazenará a cobra do jogo utilizando uma lista encadeada (você deverá decidir entre duplamente ou simplesmente encadeada).


class Snake {
public:
    friend class Game;
    // Construtor: inicializa cobra com tamanho inicial na linha 0
    Snake(int initialSize);
    ~Snake();

    // Desenha a cobra na tela usando o valor 'state'
    void draw(Screen &s, int state);

    // Move a cobra na direção (dr, dc)
    // Se 'eating' for true, não remove a cauda
    void move(int dr, int dc, bool eating);

    // Retorna o tamanho da cobra
    int getLength() const;

private:
    // Nodo da lista encadeada que representa um segmento da cobra
    struct Node {
        int r, c;      // Posição (linha, coluna)
        Node* next;    // Próximo nodo
        Node* previous; // Nodo anterior
        Node(const int row, const int column) : r(row), c(column), next(nullptr), previous(nullptr) {}
    };
    Node* last; // Cabeça da cobra (dataLast)
    Node* first; // Cauda da cobra   (dataFirst)
    void destroy(Node * temp);
};


#endif //SNAKE_H
