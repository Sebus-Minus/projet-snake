#include <chrono>
#include <iostream>
#include <thread>
#include "Snake.hpp"

#include <terminal_ctrl.hpp>

bool isSnakeAt(Snake const& snake, Position pos) {
    for (Position segment : snake.body) {
        if (segment.x == pos.x && segment.y == pos.y) {
            return true;
        }
    }
    return false;
}

void drawBoard(Snake snake) {
    std::cout.flush();
    terminal_ctrl::set_cursor_position(1, 1);
    for (int y {0}; y < snake.board.height; ++y) {
        for (int x {0}; x < snake.board.width; ++x) {
            Position pos = newPos(x, y);
            if (snake.board.isWall(pos)) {
                std::cout << "#";
            } 
            else if (isSnakeAt(snake, pos)) {
                if (pos == snake.body.front()) {
                    std::cout << "O";
                } else {
                    std::cout << "o";
                }
            
            } 
            else {
                std::cout << " ";
            }
        }
        std::cout << "\n";
    }
    std::cout.flush();
}

int main() {
    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    bool running {true};
    Snake snake {};

    while (running) {

        std::cout.flush();
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        std::cout << "Bienvenue dans Snake !\n";
        std::cout << "Appuyez sur Entree pour commencer\n";
        std::cout << "Appuyez sur Echap pour quitter\n" << std::flush;

        bool gameOn {false};
        while (running && !gameOn) {
            std::optional<terminal_ctrl::KeyCode> const key {terminal_ctrl::get_key_non_blocking()};
            if (key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running = false;
            } else if (key == terminal_ctrl::KeyCode::KEY_ENTER) {
                snake = newSnake();
                gameOn = true;
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        if (running && gameOn) {
            drawBoard(snake);
        }

        while (running && gameOn) {
            auto const nextFrame = std::chrono::steady_clock::now() + std::chrono::milliseconds(200);
            Directions nextDirection = snake.direction;

            while (running && gameOn && std::chrono::steady_clock::now() < nextFrame) {
                while (std::optional<terminal_ctrl::KeyCode> const key {terminal_ctrl::get_key_non_blocking()}) {
                    if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                        running = false;
                        gameOn = false;
                        break;
                    }

                    switch (*key) {
                        case terminal_ctrl::KeyCode::KEY_UP:
                            nextDirection = HAUT;
                            break;
                        case terminal_ctrl::KeyCode::KEY_DOWN:
                            nextDirection = BAS;
                            break;
                        case terminal_ctrl::KeyCode::KEY_LEFT:
                            nextDirection = GAUCHE;
                            break;
                        case terminal_ctrl::KeyCode::KEY_RIGHT:
                            nextDirection = DROITE;
                            break;
                        default:
                            break;
                    }
                }

                if (running && gameOn) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(10));
                }
            }

            if (running && gameOn) {
                snake.turn(nextDirection);
                snake.move();
                if (snake.isStuck()) {
                    gameOn = false;
                } else {
                    drawBoard(snake);
                }
            }
        }
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
}