//
// Created by viniciuskl on 10/05/25.
//

#include "Screen.h"

// Aloca arrays para colunas e inicializa
Screen::Screen(const int height_, const int width_) : width(width_), height(height_) {
    data = new int*[width];
    dataHeight = new int[width];
    for (int c = 0; c < width; c++) {
        data[c] = nullptr;
        dataHeight[c] = 0;
    }
}

// Libera memória de cada coluna e dos arrays principais
Screen::~Screen() {
    for (int c = 0; c < width; c++) {
        delete[] data[c];
    }
    delete[] data;
    delete[] dataHeight;
}

int Screen::getHeight() const {
    return height;
}

int Screen::getWidth() const{
    return width;
}

// Retorna o valor de data[c][r], ou WALL se fora dos limites
int Screen::get(const int r, const int c) const {
    if (r < 0 || r >= height || c < 0 || c >= width) return WALL;
    else {
        // Se o valor estiver dentro dos limites do dataHeight é SNAKE ou FOOD
        if (r < dataHeight[c]) return data[c][r];
        else return EMPTY;
    }
}


// Define valor em (r, c), redimensionando a coluna se necessário
void Screen::set(const int r, const int c, const int value) {
    if (c < 0 || c >= width || r < 0 || r >= height) return;
    // Aloca coluna se ainda for nullptr
    else if (data[c] == nullptr) {
            data[c] = new int[r+1];
            for (int i = 0; i < r+1; i++) {
                data[c][i] = EMPTY;
            }
            dataHeight[c] = r+1;
            data[c][r] = value;
        }
    // Se precisa aumentar a altura da coluna
    else if (value != EMPTY && value != WALL && r >= dataHeight[c]) {
            int *newCol = new int[r + 1];
            for (int i = 0; i < r+1; i++) {
                newCol[i] = EMPTY;
            }
            if (data[c]) {
                for (int i = 0; i < dataHeight[c]; i++) {
                    newCol[i] = data[c][i];
                }
                delete[] data[c];
            }
            data[c] = newCol;
            dataHeight[c] = r + 1;
            data[c][r] = value;
        }
    // Se posição está dentro da altura atual da coluna
    else if (r < dataHeight[c]) {
            data[c][r] = value;
            // Se o valor estiver vazio no topo da coluna, reduz altura
            if (data[c][dataHeight[c] - 1] == EMPTY) {
                while (dataHeight[c] > 0 && data[c][dataHeight[c] - 1] == EMPTY) {
                    dataHeight[c]--;
                }
            }
        }
    return;
}
