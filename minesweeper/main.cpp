#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

class MinesGame {
private:
    int width;
    int height;
    int totalMines;
    vector<vector<bool>> minesGrid;
    vector<vector<bool>> revealedGrid;
    bool gameOver;

    void placeMines() {
        int placedMines = 0;
        while (placedMines < totalMines) {
            int x = rand() % width;
            int y = rand() % height;
            if (!minesGrid[y][x]) {
                minesGrid[y][x] = true;
                placedMines++;
            }
        }
    }

public:
    MinesGame(int w, int h, int mines) : width(w), height(h), totalMines(mines), gameOver(false) {
        srand(time(nullptr));
        minesGrid.resize(height, vector<bool>(width, false));
        revealedGrid.resize(height, vector<bool>(width, false));
        placeMines();
    }

    bool revealTile(int x, int y) {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            cout << "Invalid coordinates." << endl;
            return true;
        }
        if (revealedGrid[y][x]) {
            cout << "Tile already revealed." << endl;
            return true;
        }
        revealedGrid[y][x] = true;
        if (minesGrid[y][x]) {
            gameOver = true;
            return false;
        }
        return true;
    }

    void displayGrid() {
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                if (revealedGrid[y][x]) {
                    cout << (minesGrid[y][x] ? "*" : "O") << " ";
                } else {
                    cout << ". ";
                }
            }
            cout << endl;
        }
    }

    bool isGameOver() {
        return gameOver;
    }
};

int main() {
    MinesGame game(10, 10, 10); // 10x10 grid with 10 mines
    int x, y;
    while (!game.isGameOver()) {
        game.displayGrid();
        cout << "Enter coordinates to reveal (x y): ";
        cin >> x >> y;
        if (!game.revealTile(x, y)) {
            cout << "Boom! You hit a mine." << endl;
            break;
        }
    }
    game.displayGrid();
    cout << "Game over!" << endl;
    return 0;
}
