#pragma once
#include <SFML/Graphics.hpp>

class Game
{
public:
    Game(int);
    void run();
private:
    void Draw();
    void Events();
    void LimitFrames();
    void Processing();
    void drawPossible();
    void drawBoard();
    void drawPositions();
    void drawCompletes();
    void flipTurn(int, int);
    void check3InRow(int);
    void checkWin();
    void DisplayWinner();
    bool gameRunning;
    bool xTurn;
    bool pressed;
    int screenWidth;
    int screenHeight;
    int forcedBoard;
    int hoveredBoard;
    int frameLimit;
    long long int firstFrame;
    int fps;
    char board[9][9];
    char winner;
    std::map<int, char> completedBoards;
    sf::RenderWindow window;
    sf::Event event;
    sf::Font arial;
};