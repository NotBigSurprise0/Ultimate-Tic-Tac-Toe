#include <iostream>
#include <map>
#include <chrono>
#include <string.h>
#include <thread>
#include "game.hpp"


Game::Game(int x) {
    gameRunning = 1;
    xTurn = 1;
    pressed = 0;
    forcedBoard = 9;
    fps = 60;
    frameLimit = 60;
    winner = '-';
    screenWidth = (int)sf::VideoMode::getDesktopMode().width;
    screenHeight = (int)sf::VideoMode::getDesktopMode().width * 2 / 3;
    sf::VideoMode mode(screenWidth, screenHeight);
    window.create(mode, "Ultimate Tic Tac Toe");
    arial.loadFromFile("src/fonts/arial.ttf");
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            board[i][j] = '-';
        }
        completedBoards[i] = '-';
    }
    completedBoards[9] = '-';
}

void Game::run() {
    while (gameRunning) {
        if (winner == '-') {
            firstFrame = std::chrono::system_clock::now().time_since_epoch().count() / 1000;
            Processing();
            Draw();
            Events();
            LimitFrames();
        } else {
            DisplayWinner();
            Events();
        }
    }
}

void Game::Draw() {
    drawPossible();
    drawPositions();
    drawBoard();
    window.display();
    window.clear(sf::Color(170, 170, 170));
}

void Game::Events() {
    while (window.pollEvent(event)) {
        switch (event.type) {
            case sf::Event::Closed:
                window.close();
                gameRunning = 0;
                break;
            case sf::Event::MouseButtonPressed:
                pressed = 1;
            case sf::Event::KeyPressed:
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
                    
                }
            default: break;
        }
    }
}

void Game::Processing() {
    if (pressed) {
        sf::Vector2i pos = sf::Mouse::getPosition(window);
        sf::Vector2u windD = window.getSize();
        int bigBoard = (pos.x / (windD.x / 3) + 1) + ((pos.y / (windD.y / 3)) * 3) - 1;
        int smallBoard = ((pos.x % (windD.x / 3)) / (windD.x / 9) + 1) + ((pos.y % (windD.y / 3)) / (windD.y / 9)) * 3 - 1;
        if (bigBoard == forcedBoard || forcedBoard == 9 && completedBoards[bigBoard] == '-') {
            if (xTurn) {
                if (board[bigBoard][smallBoard] == '-') {
                    board[bigBoard][smallBoard] = 'X';
                    check3InRow(bigBoard);
                    checkWin();
                    flipTurn(bigBoard, smallBoard);
                }
            } else {
                if (board[bigBoard][smallBoard] == '-') {
                    board[bigBoard][smallBoard] = 'O';
                    check3InRow(bigBoard);
                    checkWin();
                    flipTurn(bigBoard, smallBoard);
                }
            }
        }
        pressed = 0;
    }
    std::string turn;
    if (xTurn) turn = ", Turn: X";
    else turn = ", Turn: O";
    if (xTurn) window.setTitle("Ultimate Tic Tac Toe, FPS: " + std::to_string(fps) + turn);
    else window.setTitle("Ultimate Tic Tac Toe, FPS: " + std::to_string(fps) + turn);
}

void Game::LimitFrames() {
    std::this_thread::sleep_for(std::chrono::microseconds((1000000 / frameLimit) - (std::chrono::system_clock::now().time_since_epoch().count() / 1000 - firstFrame)));
    fps = 1000000.0 / (std::chrono::system_clock::now().time_since_epoch().count() / 1000 - firstFrame);
}


void Game::drawPossible() {
    sf::Vector2i pos = sf::Mouse::getPosition(window);
    sf::Vector2u windD = window.getSize();
    if (pos.x > windD.x || pos.x < 0 || pos.y > windD.y || pos.y < 0) hoveredBoard = 9;
    else hoveredBoard = (pos.x / (windD.x / 3) + 1) + ((pos.y / (windD.y / 3)) * 3) - 1;
    for (int i = 0; i < 9; i++) {
        if (i == forcedBoard || forcedBoard == 9 && completedBoards[i] == '-') {
            sf::RectangleShape shape(sf::Vector2f(screenWidth / 3, screenHeight / 3));
            shape.setFillColor(sf::Color(100, 150, 100));
            shape.setPosition((i % 3) * (screenWidth / 3), (i / 3) * (screenHeight / 3));
            window.draw(shape);
        }
    }
    // if (hoveredBoard != forcedBoard && forcedBoard != 9 && hoveredBoard != 9 || completedBoards[hoveredBoard] != '-') {
    //     sf::RectangleShape shape(sf::Vector2f(screenWidth / 3, screenHeight / 3));
    //     shape.setFillColor(sf::Color(255, 100, 100));
    //     shape.setPosition((hoveredBoard % 3) * (screenWidth / 3), (hoveredBoard / 3) * (screenHeight / 3));
    //     window.draw(shape);
    // }
}

void Game::drawBoard() {
    //! Small boards
    int thickness = 10;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 4; j++) {
            sf::RectangleShape line;
            line.setFillColor(sf::Color::Black);
            if (j < 2) {
                line.setSize(sf::Vector2f(thickness, screenHeight / 3));
                line.setOrigin(line.getGlobalBounds().width / 2, 0);
                line.setPosition((screenWidth / 3 * (j + 1)) / 3 + (screenWidth / 3) * (i % 3), (screenHeight / 3) * (i / 3));
            } else {
                line.setSize(sf::Vector2f(screenWidth / 3, thickness));
                line.setOrigin(0, line.getGlobalBounds().height / 2);
                line.setPosition((screenWidth / 3) * (i / 3), (screenHeight / 3 * (j - 1)) / 3 + (screenHeight / 3) * (i % 3));
            }
            window.draw(line);
        }
    }
    drawCompletes();
    //! Big board
    thickness = 20;
    for (int i = 0; i < 4; i++) {
        sf::RectangleShape line;
        line.setFillColor(sf::Color::Blue);
        if (i < 2) {
            line.setSize(sf::Vector2f(thickness, screenHeight));
            line.setOrigin(line.getGlobalBounds().width / 2, 0);
            line.setPosition(screenWidth / 3 * (i + 1), 0);
        } else {
            line.setSize(sf::Vector2f(screenWidth, thickness));
            line.setOrigin(0, line.getGlobalBounds().height / 2);
            line.setPosition(0, screenHeight / 3 * (i - 1));
        }
        window.draw(line);
    }
}

void Game::drawPositions() {
    for (int i = 0; i < 81; i++) {
        if (board[((i % 9) / 3) + ((i / 27) * 3)][((i % 3) + ((i / 9) * 3)) % 9] == 'X') {
            sf::Text t("X", arial);
            t.setFillColor(sf::Color::Black);
            t.setCharacterSize(screenHeight / 9);
            t.setOrigin(t.getGlobalBounds().width / 2, t.getGlobalBounds().height * 7 / 8);
            t.setPosition((i % 9) * (screenWidth / 9) + screenWidth / 18, (i / 9) * (screenHeight / 9) + screenHeight / 18);
            window.draw(t);
        } else if (board[((i % 9) / 3) + ((i / 27) * 3)][((i % 3) + ((i / 9) * 3)) % 9] == 'O') {
            sf::Text t("O", arial);
            t.setFillColor(sf::Color::Black);
            t.setCharacterSize(screenHeight / 9);
            t.setOrigin(t.getGlobalBounds().width / 2, t.getGlobalBounds().height * 7 / 8);
            t.setPosition((i % 9) * (screenWidth / 9) + screenWidth / 18, (i / 9) * (screenHeight / 9) + screenHeight / 18);
            window.draw(t);
        }
    }
}

void Game::drawCompletes() {
    for (int i = 0; i < 9; i++) {
        if (completedBoards[i] == 'X') {
            sf::RectangleShape screen(sf::Vector2f(screenWidth / 3, screenHeight / 3));
            screen.setFillColor(sf::Color(0, 0, 0));
            screen.setPosition((i % 3) * (screenWidth / 3), (i / 3) * (screenHeight / 3));
            sf::Text t("X", arial);
            t.setFillColor(sf::Color::Red);
            t.setCharacterSize(screenHeight / 3);
            t.setOrigin(t.getGlobalBounds().width / 2, t.getGlobalBounds().height * 7 / 8);
            t.setPosition((i % 3) * (screenWidth / 3) + (screenWidth / 6), (i / 3) * (screenHeight / 3) + (screenHeight / 6));
            window.draw(screen);
            window.draw(t);
        } else if (completedBoards[i] == 'O') {
            sf::RectangleShape screen(sf::Vector2f(screenWidth / 3, screenHeight / 3));
            screen.setFillColor(sf::Color(0, 0, 0));
            screen.setPosition((i % 3) * (screenWidth / 3), (i / 3) * (screenHeight / 3));
            sf::Text t("O", arial);
            t.setFillColor(sf::Color::Red);
            t.setCharacterSize(screenHeight / 3);
            t.setOrigin(t.getGlobalBounds().width / 2, t.getGlobalBounds().height * 7 / 8);
            t.setPosition((i % 3) * (screenWidth / 3) + (screenWidth / 6), (i / 3) * (screenHeight / 3) + (screenHeight / 6));
            window.draw(screen);
            window.draw(t);
        } else if (completedBoards[i] == '=') {
            sf::RectangleShape screen(sf::Vector2f(screenWidth / 3, screenHeight / 3));
            screen.setFillColor(sf::Color(0, 0, 0));
            screen.setPosition((i % 3) * (screenWidth / 3), (i / 3) * (screenHeight / 3));
            window.draw(screen);
        }
    }
}

void Game::flipTurn(int b, int s) {
    if (xTurn) xTurn = 0;
    else xTurn = 1;
    
    bool foundEmpty = 0;
    for (int i = 0; i < 9; i++) {
        if (board[b][i] == '-') foundEmpty = 1;
    }
    if (!foundEmpty) completedBoards[b] = '=';
    if (completedBoards[s] != '-') forcedBoard = 9;
    else forcedBoard = s;
}

void Game::check3InRow(int b) {
    char foundRow = '-';
    for (int i = 0; i < 3; i++) {
        if (board[b][0 + 3 * i] == board[b][1 + 3 * i] && board[b][1 + 3 * i] == board[b][2 + 3 * i] && board[b][0 + 3 * i] != '-') {
            foundRow = board[b][0 + 3 * i];
            break;
        } else if (board[b][0 + i] == board[b][3 + i] && board[b][3 + i] == board[b][6 + i] && board[b][0 + i] != '-') {
            foundRow = board[b][0 + i];
            break;
        }
    }
    if (foundRow == '-') {
        for (int i = 0; i < 2; i++) {
            if (board[b][0 + 2 * i] == board[b][4] && board[b][4] == board[b][8 - 2 * i] && board[b][0 + 2 * i] != '-') {
                foundRow = board[b][0 + 2 * i];
                break;
            }
        }
    }
    completedBoards[b] = foundRow;
}

void Game::checkWin() {
    char foundRow = '-';
    for (int i = 0; i < 3; i++) {
        if (completedBoards[0 + 3 * i] == completedBoards[1 + 3 * i] && completedBoards[1 + 3 * i] == completedBoards[2 + 3 * i] && completedBoards[0 + 3 * i] != '-') {
            foundRow = completedBoards[0 + 3 * i];
            break;
        } else if (completedBoards[0 + i] == completedBoards[3 + i] && completedBoards[3 + i] == completedBoards[6 + i] && completedBoards[0 + i] != '-') {
            foundRow = completedBoards[0 + i];
            break;
        }
    }
    if (foundRow == '-') {
        for (int i = 0; i < 2; i++) {
            if (completedBoards[0 + 2 * i] == completedBoards[4] && completedBoards[4] == completedBoards[8 - 2 * i] && completedBoards[0 + 2 * i] != '-') {
                foundRow = completedBoards[0 + 2 * i];
                break;
            }
        }
    }
    if (foundRow != '-') {
        winner = foundRow;
    }
}

void Game::DisplayWinner() {
    std::string p1 = "Ultimate Tic Tac Toe, ";
    std::string p2 = " WINS!";
    window.setTitle(p1 + winner + p2);
}