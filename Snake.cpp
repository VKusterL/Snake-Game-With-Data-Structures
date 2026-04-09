//
// Created by viniciuskl on 12/05/25.
//

#include "Snake.h"

// Construtor: cria uma cobra horizontal de tamanho inicial
Snake::Snake(const int initialSize) {
    first = last = nullptr;

    for (int i = 0; i < initialSize; i++) {
        Node* node = new Node(0, i);
        if (!first) {
            first = last = node;
        } else {
            last->next = node;
            node->previous = last;
            last = node;
        }
    }
}

// destroy será usado dentro do destrutor para que a estrutura possa ser deletada recursivamente
void Snake::destroy(Node * temp) {
    if (!temp) return;
    destroy(temp->next);
    delete temp;
}

// Destrutor: libera todos os nós da cobra, usei o método recursivo
Snake::~Snake() {
    destroy(first);
}

// Retorna o comprimento atual da cobra
int Snake::getLength() const {
    Node* ptr = first;
    int cont = 0;
    while (ptr) {
        cont++;
        ptr = ptr->next;
    }
    return cont;
}

// Desenha a cobra na tela chamando set() para cada nodo que compõe a cobra
void Snake::draw(Screen &s, const int state){
    for (Node* cur = first; cur != nullptr; cur = cur->next) {
        s.set(cur->r, cur->c, state);
    }
}

void Snake::move(const int dr, const int dc, const bool eating) {
    // no movimento, sempre cria um novo nodo para cabeça, mesmo se comeu ou não
    Node* newHead = new Node(last->r + dr, last->c + dc);
    last->next = newHead;
    newHead->previous = last;
    last = newHead;

    // Se não comeu, remove a cauda
    if (!eating) {
        Node* oldFirst = first;
        first = first->next;
        if (first) first->previous = nullptr;
        delete oldFirst;
    }
}


