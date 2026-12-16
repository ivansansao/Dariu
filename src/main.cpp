#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>

#include "model/game.hpp"
#include "model/secret.hpp"

int main(int argc, char* argv[]) {
    if (argc == 2 && std::strcmp(argv[1], "generate") == 0) {
        std::cout << dariu_code::generateFinalCode() << '\n';
        return EXIT_SUCCESS;
    }

    if (argc >= 2 && std::strcmp(argv[1], "validate") == 0) {
        std::string codigo;
        if (argc == 3) {
            codigo = argv[2];
            const auto result = dariu_code::validateFinalCode(codigo);
            std::cout << (result.valid ? "CORRECT!" : "not valid") << '\n';
            return EXIT_SUCCESS;
        } else {
            std::cerr << "Invalid params\n";
            return EXIT_FAILURE;
        }
    }

    std::cout << "Dariu (by github.com/ivansansao) " << std::endl;
    std::cout << "c++ version: " << __cplusplus << std::endl;
    std::cout << std::endl;
    Game* game = new Game();
    game->run();
    delete game;
    game = nullptr;

    return EXIT_SUCCESS;
}