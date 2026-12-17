#include <chrono>
#include <iostream>
#include <string>
#include <thread>
#include "Snake.hpp"

#include <terminal_ctrl.hpp>

using KeyCode = terminal_ctrl::KeyCode;

struct MovementKeys {
    KeyCode up {KeyCode::KEY_UP};
    KeyCode down {KeyCode::KEY_DOWN};
    KeyCode left {KeyCode::KEY_LEFT};
    KeyCode right {KeyCode::KEY_RIGHT};
};

std::string keyName(KeyCode key) {
    switch (key) {
        case KeyCode::KEY_UP: return "Fleche haut";
        case KeyCode::KEY_DOWN: return "Fleche bas";
        case KeyCode::KEY_LEFT: return "Fleche gauche";
        case KeyCode::KEY_RIGHT: return "Fleche droite";
        default: return std::string(1, terminal_ctrl::character_from_key(key));
    }
}

void drawMenu(MovementKeys const& movementKeys) {
    std::cout.flush();
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);
    std::cout << "Bienvenue dans Snake !\n";
    std::cout << "Appuyez sur Entree pour commencer\n";
    std::cout << "Appuyez sur Tab pour changer les touches\n";
    std::cout << "Appuyez sur Echap pour quitter\n\n";
    std::cout << "Haut : " << keyName(movementKeys.up) << "\n";
    std::cout << "Bas : " << keyName(movementKeys.down) << "\n";
    std::cout << "Gauche : " << keyName(movementKeys.left) << "\n";
    std::cout << "Droite : " << keyName(movementKeys.right) << "\n" << std::flush;
}

bool chooseBoardSize(int& width, int& height) {
    std::cout.flush();
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);
    std::cout << "Choisissez la taille du terrain\n";
    std::cout << "1 - Petit (25 x 10)\n";
    std::cout << "2 - Moyen (45 x 15)\n";
    std::cout << "3 - Grand (65 x 20)\n";
    std::cout << "\n";
    std::cout << "!!! Pensez à bien élargir votre terminal !!!\n";
    std::cout << "Echap - Retour au menu\n" << std::flush;

    while (true) {
        std::optional<KeyCode> const key {terminal_ctrl::get_key_non_blocking()};
        if (key == KeyCode::KEY_1) {
            width = 25;
            height = 10;
            return true;
        }
        if (key == KeyCode::KEY_2) {
            width = 45;
            height = 15;
            return true;
        }
        if (key == KeyCode::KEY_3) {
            width = 65;
            height = 20;
            return true;
        }
        if (key == KeyCode::KEY_ESCAPE) {
            return false;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

bool captureMovementKey(KeyCode& newKey, char const* direction, MovementKeys const& assignedKeys) {
    std::cout.flush();
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);
    std::cout << "Configuration des touches\n";
    std::cout << "Appuyez sur la touche pour aller vers le " << direction << ".\n";
    std::cout << "Echap annule la configuration.\n" << std::flush;

    while (true) {
        std::optional<KeyCode> const key {terminal_ctrl::get_key_non_blocking()};
        if (!key) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            continue;
        }
        if (*key == KeyCode::KEY_ESCAPE) {
            return false;
        }
        if (*key == KeyCode::KEY_ESCAPE || *key == KeyCode::KEY_ENTER || *key == KeyCode::KEY_TAB) {
            std::cout << "Touche déjà prise, essayez-en une autre\n" << std::flush;
            continue;
        }
        bool const isArrowKey =
            *key == KeyCode::KEY_UP ||
            *key == KeyCode::KEY_DOWN ||
            *key == KeyCode::KEY_LEFT ||
            *key == KeyCode::KEY_RIGHT;
        if (!isArrowKey && !terminal_ctrl::is_printable_character(*key)) {
            std::cout << "Choisissez une touche imprimable ou une fleche\n" << std::flush;
            continue;
        }
        if (*key == assignedKeys.up ||
            *key == assignedKeys.down ||
            *key == assignedKeys.left ||
            *key == assignedKeys.right) {
            std::cout << "Cette touche est deja attribuee :c\n" << std::flush;
            continue;
        }

        newKey = *key;
        return true;
    }
}

bool configureMovementKeys(MovementKeys& movementKeys) {
    MovementKeys newKeys {};
    newKeys.up = KeyCode::UNKNOWN;
    newKeys.down = KeyCode::UNKNOWN;
    newKeys.left = KeyCode::UNKNOWN;
    newKeys.right = KeyCode::UNKNOWN;

    if (!captureMovementKey(newKeys.up, "haut", newKeys) ||
        !captureMovementKey(newKeys.down, "bas", newKeys) ||
        !captureMovementKey(newKeys.left, "gauche", newKeys) ||
        !captureMovementKey(newKeys.right, "droite", newKeys)) {
        return false;
    }

    movementKeys = newKeys;
    return true;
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
            else if (snake.isSnakeAt(pos)) {
                if (pos == snake.body.front()) {
                    std::cout << "O";
                } else {
                    std::cout << "o";
                }
            } else if (snake.board.isFood(pos)) {
                std::cout << "@";
            } 
            else {
                std::cout << " ";
            }
        }
        std::cout << "\n";
    }
    terminal_ctrl::set_cursor_position(1, snake.board.height + 2);
    std::cout << "Score: " << snake.score << std::string(16, ' ');
    std::cout.flush();
}

void drawGameOver(int score) {
    std::cout.flush();
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);
    std::cout << "G A M E  O V E R\n";
    std::cout << "Score final : " << score << "\n\n";
    std::cout << "Appuyez sur Entree pour revenir au menu\n";
    std::cout << "Appuyez sur Echap pour quitter\n" << std::flush;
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
    MovementKeys movementKeys {};

    while (running) {

        drawMenu(movementKeys);

        bool gameOn {false};
        bool gameOver {false};
        while (running && !gameOn) {
            std::optional<terminal_ctrl::KeyCode> const key {terminal_ctrl::get_key_non_blocking()};
            if (key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running = false;
            } else if (key == terminal_ctrl::KeyCode::KEY_ENTER) {
                int boardWidth {};
                int boardHeight {};
                if (chooseBoardSize(boardWidth, boardHeight)) {
                    snake = newSnake(newBoard(boardWidth, boardHeight));
                    gameOn = true;
                } else {
                    drawMenu(movementKeys);
                }
            } else if (key == terminal_ctrl::KeyCode::KEY_TAB) {
                configureMovementKeys(movementKeys);
                drawMenu(movementKeys);
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        if (running && gameOn) {
            snake.spawnFood();
            drawBoard(snake);
        }

        while (running && gameOn) {
            int frameDelay {200 - (snake.score / 10) * 20};
            if (frameDelay < 50) {
                frameDelay = 50;
            }
            auto const nextFrame = std::chrono::steady_clock::now() + std::chrono::milliseconds(frameDelay);
            Directions nextDirection = snake.direction;

            while (running && gameOn && std::chrono::steady_clock::now() < nextFrame) {
                while (std::optional<terminal_ctrl::KeyCode> const key {terminal_ctrl::get_key_non_blocking()}) {
                    if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                        running = false;
                        gameOn = false;
                        break;
                    }

                    if (*key == movementKeys.up) {
                        nextDirection = HAUT;
                    } else if (*key == movementKeys.down) {
                        nextDirection = BAS;
                    } else if (*key == movementKeys.left) {
                        nextDirection = GAUCHE;
                    } else if (*key == movementKeys.right) {
                        nextDirection = DROITE;
                    }
                }

                if (running && gameOn) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(10));
                }
            }

            if (running && gameOn) {
                snake.turn(nextDirection);
                snake.move();
                if (snake.board.isFood(snake.body.front())) {
                    snake.grow(snake.body.front());
                    snake.spawnFood();
                    if (snake.score % 5 == 0) {
                        snake.spawnFood();
                    }
                }
                if (snake.isStuck()) {
                    gameOn = false;
                    gameOver = true;
                }
                drawBoard(snake);

            }
        }

        if (running && gameOver) {
            drawGameOver(snake.score);
            while (running) {
                std::optional<terminal_ctrl::KeyCode> const key {terminal_ctrl::get_key_non_blocking()};
                if (key == terminal_ctrl::KeyCode::KEY_ENTER) {
                    break;
                }
                if (key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                    running = false;
                }

                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
        }
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();
}