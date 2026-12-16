#include "game.hpp"

#include <bits/stdc++.h>
#include <dirent.h>

#include <cmath>
#include <filesystem>
#include <iomanip>

#include "iostream"
#include "secret.hpp"

using namespace std;

Game::Game() : text_gameover(font_roboto), text_gamewin(font_roboto), text_generic(font_roboto), fireworks_spr(fireworks_tex) {
    bool fullscreen = true;
    if (std::getenv("DARIU_FULLSCREEN")) {
        fullscreen = (std::string)std::getenv("DARIU_FULLSCREEN") == "1";
    }

    if (fullscreen) {
        window.create(sf::VideoMode::getDesktopMode(), "Dariu", sf::State::Fullscreen);
    } else {
        window.create(sf::VideoMode({1280, 736}), "Dariu", sf::Style::Titlebar | sf::Style::Close);
    }
    // window.UseVerticalSync(false);
    window.setVerticalSyncEnabled(true);  // Don't allow more FPS than your monitor support.
    window.setFramerateLimit(60);         // There is a relation between framerate and setVerticalSyncEnabled.

    window.setPosition({0, 0});

    view = sf::View(sf::FloatRect({0.f, 0.f}, {1280.f, 736.f}));
    gameover_loaded = false;

    (void)font_roboto.openFromFile("./src/asset/fonts/RobotoFlex-Regular.ttf");
    (void)font_greatvibes.openFromFile("./src/asset/fonts/GreatVibes-Regular.ttf");
    (void)font_irishgrooverregular.openFromFile("./src/asset/fonts/irish/IrishGrover-Regular.ttf");
    std::vector<Catraca> catracas;
    std::vector<Zarik> zariks;

    (void)fireworks_tex.loadFromFile("./src/asset/image/fireworks.png");
    fireworks_spr.setTexture(fireworks_tex);
    fireworks_i = 0;
    fireworks_j = 0;
    window.setMouseCursorVisible(false);
    if (std::getenv("DARIU_EDITING")) {
        editing = (std::string)std::getenv("DARIU_EDITING") == "1";
        window.setMouseCursorVisible(editing);
    }
    if (std::getenv("DARIU_VOLUME_MUSIC")) {
        const int vol_music = std::stoi(std::getenv("DARIU_VOLUME_MUSIC"));
        sounds.volume_music = vol_music;
    }
    if (std::getenv("DARIU_VOLUME_EFFECT")) {
        const int vol_effect = std::stoi(std::getenv("DARIU_VOLUME_EFFECT"));
        sounds.volume_effect = vol_effect;
    }
    sounds.applyVolume();
}

std::string Game::menuopc[menuopc_size] = {"Jogar",
                                           "Volume ambiente",
                                           "Volume de efeitos",
                                           "Iniciar do zero (y)",
                                           "Sair"};
enum menuopcs { Play,
                Env_volumn,
                Effects_volumn,
                Reset,
                Exit };

void Game::play() {
    if (!this->game_loaded) {
        load();
        if (phase_current == 0) {
            phase_current = (int)profile.completed_phases + 1;
        }

        if (this->profile.completed_phases >= this->phase_total) {
            page = pages::GAME_WIN;
            return;
        }

        load_phase();
    }

    this->profile.curr_miliseconds_playtime++;

    std::stringstream ss;

    if (this->editing) {
        if ((editing_framecount % 60) == 0) {
            this->tilemap.load_from_file(this->phase_current);
        }
        editing_framecount++;
    }

    this->dariu.update(&tilemap, &sounds);
    this->tilemap.update();

    for (auto& catraca : catracas) {
        catraca->update(&tilemap, &sounds);
    }
    for (auto& zarik : zariks) {
        zarik->update(&tilemap, &sounds);
    }
    for (auto& box1 : box1s) {
        box1->update(&tilemap, &sounds);
    }
    bool isMovingBox1 = false;
    for (auto& box1 : box1s) {
        if (box1->isMoving) {
            isMovingBox1 = true;
            break;
        }
    }
    if (isMovingBox1 && sounds.carry_sound.getStatus() == sf::SoundSource::Status::Stopped) {
        sounds.carry_sound.play();
    } else if (!isMovingBox1 && sounds.carry_sound.getStatus() != sf::SoundSource::Status::Stopped) {
        sounds.carry_sound.stop();
    }
    for (auto& sova : sovas) {
        sova->update(&tilemap, &sounds);
    }

    int i1 = 0;
    for (auto& cannon : cannons) {
        cannon->update(&tilemap, &sounds);
        bulletcs[i1]->update(&tilemap, &sounds);
        bulletcs[i1]->start_pos.position.x = cannons[i1]->pos.position.x;
        bulletcs[i1]->start_pos.position.y = cannons[i1]->pos.position.y;
        if (cannons[i1]->pos.position.x == bulletcs[i1]->pos.position.x) {
            if (dariu.pos.position.x > cannons[i1]->pos.position.x)
                bulletcs[i1]->direction_x = 1;
            else
                bulletcs[i1]->direction_x = -1;
        }

        i1++;
    }

    check_collisions_enimies();

    if (dariu.pos.position.x > 2496) {
        view = sf::View(sf::FloatRect({2496.f, 0.f}, {1280, 736.f}));
        dariu.text_score.setPosition({2496.f + 7, 7});
    } else if (dariu.pos.position.x > 1248) {
        dariu.text_score.setPosition({1248.f + 7, 7});
        view = sf::View(sf::FloatRect({1248.f, 0.f}, {1280, 736.f}));
    } else {
        dariu.text_score.setPosition({0.f + 7, 7});
        view = sf::View(sf::FloatRect({0.f, 0.f}, {1280, 736.f}));
    }

    if (dariu.win) {
        this->profile.completed_phases++;
        if (phase_current < phase_total) {
            phase_current++;
            dariu.reset_position();
            load_phase();
        } else {
            page = pages::GAME_WIN;
            this->profile.win_code = dariu_code::generateFinalCode();
            if (this->profile.curr_miliseconds_playtime < this->profile.best_miliseconds_playtime || !this->profile.best_miliseconds_playtime) {
                this->profile.best_miliseconds_playtime = this->profile.curr_miliseconds_playtime;
            }
        }
        this->save_profile();
    } else if (dariu.over) {
        page = pages::GAME_OVER;
        this->save_profile();
    }

    window.setView(this->view);

    window.clear(sf::Color(62, 49, 60, 255));
    this->tilemap.draw(&window);
    this->dariu.draw(&window, phase_current, phase_total, profile.curr_miliseconds_playtime);
    // this->dariu.pos.draw(&window);

    for (auto& catraca : catracas) {
        catraca->draw(&window);
    }
    for (auto& zarik : zariks) {
        zarik->draw(&window, &tilemap);
    }
    for (auto& box1 : box1s) {
        box1->draw(&window);
    }
    for (auto& sova : sovas) {
        sova->draw(&window);
    }
    for (auto& bulletc : bulletcs) {
        bulletc->draw(&window);
    }
    for (auto& cannon : cannons) {
        cannon->draw(&window);
    }

    // window.setMouseCursorVisible(false);

    // auto mouse = sf::Mouse::getPosition(window);
    // const float i = dariu.pos.position.y / 32;
    // const float j = dariu.pos.position.x / 32;
    // ss << "Mouse (" << position.x << "," << position.y << ") Dariu (" << dariu.pos.position.y << "," << dariu.pos.position.x << ") i/32,j/32 (" << i << " , " << j << ") Bloco da esquerda: " << (int)Tools::floor_special(j + 1, 0.71) << " Bloco da direita: " << (int)Tools::ceil_special(j, 0.39);
    // ss << "Mouse (" << mouse.x << "," << mouse.y << ") " << mouse.x / 32 << tilemap.map[mouse.y / 32][mouse.x / 32];
    // window.setTitle(ss.str());
    // sf::RectangleShape rectangle;
    // rectangle.setSize(sf::Vector2f(1, 1));
    // rectangle.setOutlineColor(sf::Color::Red);
    // // rectangle.setOutlineThickness(5);
    // rectangle.setPosition({mouse.x, mouse.y});
    // window.draw(rectangle);

    window.display();
}

void Game::resume() {
    sounds.music.play();
    gamepause_loaded = false;
    page = pages::GAME_PLAY;
};
void Game::reset() {
    this->profile.lifes = 10;
    this->profile.completed_phases = 0;
    this->profile.curr_miliseconds_playtime = 0;
    this->profile.locker = 0;
    this->profile.password = "";
    this->profile.win_code = "";
    this->phase_current = 0;
    this->game_loaded = false;

    this->dariu.score.darius = this->profile.lifes;

    this->save_profile();
};
void Game::close() {
    window.close();
};
void Game::win() {
    if (!gamewin_loaded) {
        view = sf::View(sf::FloatRect({0.f, 0.f}, {1280, 736.f}));
        window.setView(view);
        sounds.music.stop();
        sounds.music_gamewin.play();

        gamewin_loaded = true;
    }
    window.clear(sf::Color(62, 49, 60, 255));
    text_gamewin.setFont(font_greatvibes);
    text_gamewin.setCharacterSize(60);
    text_gamewin.setFillColor(sf::Color::White);
    text_gamewin.setString(L"Parabéns, você ganhou!!!");
    text_gamewin.setPosition({600 - text_gamewin.getGlobalBounds().size.x / 2, window.getSize().y / 2.f - text_gamewin.getGlobalBounds().size.y / 2});
    window.draw(text_gamewin);

    text_gamewin.setFont(font_roboto);
    text_gamewin.setCharacterSize(16);
    text_gamewin.setFillColor(sf::Color::White);
    text_gamewin.setString(L"V - Voltar ao menu");
    text_gamewin.setPosition({600 - text_gamewin.getGlobalBounds().size.x / 2, window.getSize().y / 2.f - text_gamewin.getGlobalBounds().size.y / 2 + 120});
    window.draw(text_gamewin);

    if (!profile.win_code.empty()) {
        sf::String winnerCodeLabel = L"Código do vencedor: ";
        winnerCodeLabel += profile.win_code;
        text_gamewin.setCharacterSize(20);
        text_gamewin.setFillColor(sf::Color::Yellow);
        text_gamewin.setString(winnerCodeLabel);
        text_gamewin.setPosition({600 - text_gamewin.getGlobalBounds().size.x / 2,
                                  window.getSize().y / 2.f - text_gamewin.getGlobalBounds().size.y / 2 + 160});
        window.draw(text_gamewin);
    }

    // Show fireworks

    fireworks_spr.setPosition({500, 100});
    fireworks_spr.setTextureRect(sf::IntRect({(int)fireworks_j * 256, (int)fireworks_i * 256}, {256, 256}));
    fireworks_j += 0.3;
    if ((int)fireworks_j > 5) {
        fireworks_j = 0;
        fireworks_i += 1;
    }
    if ((int)fireworks_i > 10) {
        fireworks_j = 0;
        fireworks_i = 0;
    }

    window.draw(fireworks_spr);

    window.display();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::V)) {
        gamewin_loaded = false;
        sounds.music_gamewin.stop();
        game_loaded = false;
        menumain_loaded = false;
        phase_current = 0;
        this->dariu.score.darius = 10;
        this->dariu.score.bananas = 0;
        this->dariu.score.liquor = 0;
        this->dariu.score.thophy = 0;
        this->dariu.over = false;
        this->dariu.win = false;
        this->dariu.jetPackFuel = 0;
        page = pages::MENU_MAIN;
    }
};
void Game::over() {
    if (!gameover_loaded) {
        view = sf::View(sf::FloatRect({0.f, 0.f}, {1280, 736.f}));
        window.setView(view);
        sounds.music.stop();
        sounds.music_gameover.play();
        gameover_loaded = true;
    }
    window.clear(sf::Color(62, 49, 60, 255));
    text_gameover.setFont(font_roboto);
    text_gameover.setCharacterSize(60);
    text_gameover.setFillColor(sf::Color::White);
    text_gameover.setString(L"VOCÊ PERDEU!");
    text_gameover.setPosition({600 - text_gameover.getGlobalBounds().size.x / 2, window.getSize().y / 2.f - text_gameover.getGlobalBounds().size.y / 2});
    window.draw(text_gameover);

    text_gameover.setFont(font_roboto);
    text_gameover.setCharacterSize(16);
    text_gameover.setFillColor(sf::Color::White);
    text_gameover.setString(L"V - Voltar ao menu");
    text_gameover.setPosition({600 - text_gameover.getGlobalBounds().size.x / 2, window.getSize().y / 2.f - text_gameover.getGlobalBounds().size.y / 2 + 120});
    window.draw(text_gameover);

    window.display();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::V)) {
        gameover_loaded = false;
        sounds.music_gameover.stop();
        game_loaded = false;
        menumain_loaded = false;
        phase_current = 0;
        this->dariu.score.darius = 10;
        this->dariu.score.bananas = 0;
        this->dariu.score.liquor = 0;
        this->dariu.score.thophy = 0;
        this->dariu.over = false;
        this->dariu.win = false;
        this->dariu.jetPackFuel = 0;
        page = pages::MENU_MAIN;
        this->save_profile();
    }
};
void Game::load() {
    game_loaded = true;

    // Read total phases in the game

    phase_total = 0;
    DIR* dir;
    struct dirent* ent;
    if ((dir = opendir("./src/resource")) != nullptr) {
        while ((ent = readdir(dir)) != nullptr) {
            if (std::string(ent->d_name).find("map_") != std::string::npos) {
                phase_total++;
            }
        }
        closedir(dir);
    } else {
        std::cerr << "Could not open directory" << std::endl;
    }
}
bool Game::is_fullscreen() {
    return window.getSize().x == sf::VideoMode::getDesktopMode().size.x;
}

void Game::load_phase() {
    tilemap.clear();
    tilemap.load_from_file(phase_current);
    tilemap.load_plataforms();

    load_enimies();

    // dariu.score.bananas = 0;
    dariu.score.liquor = 0;
    dariu.win = false;
    dariu.score.thophy = 0;
    dariu.jetPack = false;
    dariu.jetPackFuel = 0;
    dariu.hasGun = false;
    dariu.munitions = 0;

    // Read quantity of bananas from tilemap.
    dariu.score.bananas_total = 0;
    for (int i{}; i < tilemap.H; ++i) {
        for (int j{}; j < tilemap.W; j++) {
            if (tilemap.getTileChar(i, j) == '.') {
                dariu.score.bananas_total += 1;
            }
        }
    }
    // Read quantity of thophys from tilemap.
    dariu.score.thophy_total = 0;
    for (int i{}; i < tilemap.H; ++i) {
        for (int j{}; j < tilemap.W; j++) {
            if (tilemap.getTileChar(i, j) == 'T') {
                dariu.score.thophy_total += 1;
            }
        }
    }
    // Search for start position of Dariu
    for (int i{}; i < tilemap.H; ++i) {
        for (int j{}; j < tilemap.W; j++) {
            if (tilemap.getTileChar(i, j) == '@') {
                dariu.set_position(j * 32, i * 32);
                break;
            }
        }
    }
}
void Game::load_enimies() {
    int id = 0;

    catracas.clear();
    for (int i{}; i < tilemap.H; ++i) {
        for (int j{}; j < tilemap.W; j++) {
            if (tilemap.getTileChar(i, j) == 'Z') {
                Catraca* catraca = new Catraca();
                catraca->set_position(j * 32, i * 32);
                catraca->id = (++id) * 30;
                catracas.push_back(catraca);
            }
        }
    }
    zariks.clear();
    id = 0;
    for (int i{}; i < tilemap.H; ++i) {
        for (int j{}; j < tilemap.W; j++) {
            if (tilemap.getTileChar(i, j) == '#') {
                Zarik* zarik = new Zarik();
                zarik->set_position(j * 32, i * 32);
                zarik->id = (++id) * 30;
                zariks.push_back(zarik);
            }
        }
    }
    box1s.clear();
    id = 0;
    for (int i{}; i < tilemap.H; ++i) {
        for (int j{}; j < tilemap.W; j++) {
            if (tilemap.getTileChar(i, j) == 'O') {
                Box1* box1 = new Box1();
                box1->set_position(j * 32, i * 32);
                box1->id = ++id;
                box1s.push_back(box1);
            }
        }
    }
    sovas.clear();
    id = 0;
    for (int i{}; i < tilemap.H; ++i) {
        for (int j{}; j < tilemap.W; j++) {
            if (tilemap.getTileChar(i, j) == 'Y') {
                Sova* sova = new Sova();
                sova->set_position(j * 32, i * 32);
                sova->id = ++id;
                sova->jetPack = false;
                sova->jetPackFuel = 0;
                sovas.push_back(sova);
            }
        }
    }
    cannons.clear();
    for (int i{}; i < tilemap.H; ++i) {
        for (int j{}; j < tilemap.W; j++) {
            if (tilemap.getTileChar(i, j) == 'H') {
                Cannon* cannon = new Cannon();
                cannon->set_position(j * 32, i * 32);
                cannons.push_back(cannon);
            }
        }
    }
    bulletcs.clear();
    for (int i{}; i < tilemap.H; ++i) {
        for (int j{}; j < tilemap.W; j++) {
            if (tilemap.getTileChar(i, j) == 'H') {
                Bulletc* bulletc = new Bulletc();
                bulletc->set_position(j * 32, i * 32);
                bulletcs.push_back(bulletc);
            }
        }
    }
};

void Game::check_collisions_enimies() {
    if (dariu.is_alive()) {
        bool dariuJump = false;

        for (auto& zarik : zariks) {
            if (zarik->is_alive()) {
                if (zarik->pos.findIntersection(dariu.pos).has_value()) {
                    if (dariu.score.liquor > 0) {
                        const int liquorsBefore = dariu.score.liquor;
                        dariu.score.liquor = zarik->drinkLiquor(dariu.score.liquor);
                        if (liquorsBefore != dariu.score.liquor) this->sounds.enemy_will_eat_salad_sound.play();
                    } else if (zarik->specialAction == Zarik::SpecialAction::Nothing) {
                        dariu.die(&tilemap, &sounds);
                    }
                }
                for (auto& bullet : dariu.bulletguns) {
                    if (bullet->pos.findIntersection(zarik->pos).has_value()) {
                        zarik->direction_x = zarik->direction_x * -1;  // Turn Zarik direction
                        bullet->collided = true;
                        zarik->sayProtest(&this->sounds);
                    }
                }
            }
        }

        for (auto& box1 : box1s) {
            if (box1->is_alive()) {
                const ActorCollisionResult collision = collide_pushable_actor(dariu, *box1);
                if (collision.where == "t") continue;
            }
        }

        for (auto& catraca : catracas) {
            if (catraca->is_alive()) {
                if (catraca->pos.findIntersection(dariu.pos).has_value()) {
                    if (dariu.velocity.y > 0) {
                        dariuJump = true;
                        catraca->die(&tilemap, &sounds);
                    } else {
                        if (!this->editing) dariu.die(&tilemap, &sounds);
                    }
                }
                for (auto& box1 : box1s) {
                    if (box1->is_alive()) {
                        collide_pushable_actor(*catraca, *box1);
                    }
                }
                for (auto& bullet : dariu.bulletguns) {
                    if (bullet->pos.findIntersection(catraca->pos).has_value()) {
                        bullet->collided = true;
                        catraca->die(&tilemap, &sounds);
                    }
                }
            }
        }

        for (auto& sova : sovas) {
            if (sova->is_alive()) {
                if (sova->pos.findIntersection(dariu.pos).has_value()) {
                    if (dariu.velocity.y > 0) {
                        dariuJump = true;
                        sova->die(&tilemap, &sounds);
                    } else {
                        if (!this->editing) dariu.die(&tilemap, &sounds);
                    }
                }
                for (auto& box1 : box1s) {
                    if (box1->is_alive()) {
                        collide_pushable_actor(*sova, *box1);
                    }
                }
                for (auto& bullet : sova->bulletguns) {
                    if (bullet->pos.findIntersection(dariu.pos).has_value()) {
                        if (!this->editing) dariu.die(&tilemap, &sounds);
                    }
                }
                for (auto& bullet : dariu.bulletguns) {
                    if (bullet->pos.findIntersection(sova->pos).has_value()) {
                        bullet->collided = true;
                        sova->die(&tilemap, &sounds);
                    }
                }
            }
        }
        for (auto& bulletc : bulletcs) {
            if (bulletc->is_alive()) {
                if (bulletc->pos.findIntersection(dariu.pos).has_value()) {
                    if (dariu.velocity.y > 0) {
                        dariuJump = true;
                        // bulletc->die(&tilemap, &sounds);
                        bulletc->pos.position.y += 4;
                        bulletc->direction_x = dariu.direction_x;
                        // } else {
                        //     if (!this->editing) dariu.die(&tilemap, &sounds);
                    }
                }
                for (auto& bullet : dariu.bulletguns) {
                    if (bullet->pos.findIntersection(bulletc->pos).has_value()) {
                        bullet->collided = true;
                        bulletc->die(&tilemap, &sounds);
                    }
                }
            }
        }

        if (dariuJump) dariu.jump(&tilemap);
    }

    for (size_t pass = 0; pass < box1s.size(); pass++) {
        for (size_t i = 0; i < box1s.size(); i++) {
            for (size_t j = i + 1; j < box1s.size(); j++) {
                Box1* box1 = box1s[i];
                Box1* otherBox1 = box1s[j];
                if (!box1->is_alive() || !otherBox1->is_alive()) continue;

                if (box1->velocity.x != 0.f || box1->velocity.y != 0.f) {
                    const ActorCollisionResult collision = collide_pushable_actor(*box1, *otherBox1);
                    if (!collision.where.empty()) {
                        box1->touchOtherBox(&sounds);
                        otherBox1->touchOtherBox(&sounds);
                    }
                }
                if (otherBox1->velocity.x != 0.f || otherBox1->velocity.y != 0.f) {
                    const ActorCollisionResult collision = collide_pushable_actor(*otherBox1, *box1);
                    if (!collision.where.empty()) {
                        box1->touchOtherBox(&sounds);
                        otherBox1->touchOtherBox(&sounds);
                    }
                }
            }
        }
    }
}
void Game::pause() {};

void Game::load_profile() {
    int i;
    string line;
    ifstream file("./src/resource/profile.dat");
    i = 0;
    while (getline(file, line)) {
        if (line.find("completed_phases") != std::string::npos) {
            profile.completed_phases = stoi(line.substr(line.find(":") + 1, 80));
        } else if (line.find("lifes") != std::string::npos) {
            profile.lifes = stoi(line.substr(line.find(":") + 1, 80));
        } else if (line.find("curr_miliseconds_playtime") != std::string::npos) {
            profile.curr_miliseconds_playtime = stoi(line.substr(line.find(":") + 1, 80));
        } else if (line.find("best_miliseconds_playtime") != std::string::npos) {
            profile.best_miliseconds_playtime = stoi(line.substr(line.find(":") + 1, 80));
        } else if (line.find("locker:") == 0) {
            this->profile.locker = std::stoul(line.substr(line.find(":") + 1, 80));
        } else if (line.find("password:") == 0) {
            this->profile.password = std::string(line.substr(line.find(":") + 1, 80));
        } else if (line.find("win_code:") == 0) {
            this->profile.win_code = line.substr(line.find(":") + 1, 50);
        }
        i++;
    }
    file.close();
}
void Game::save_profile() {
    std::string concatedValues = to_string(this->profile.completed_phases);
    concatedValues += to_string(dariu.score.darius);
    concatedValues += to_string(profile.curr_miliseconds_playtime);
    concatedValues += to_string(profile.best_miliseconds_playtime);

    this->profile.locker = Tools::crc32(concatedValues);

    ofstream MyFile("./src/resource/profile.dat");
    MyFile << "completed_phases:" + to_string(this->profile.completed_phases) << endl;
    MyFile << "lifes:" + to_string(dariu.score.darius) << endl;
    MyFile << "curr_miliseconds_playtime:" + to_string(profile.curr_miliseconds_playtime) << endl;
    MyFile << "best_miliseconds_playtime:" + to_string(profile.best_miliseconds_playtime) << endl;
    MyFile << "locker:" + to_string(profile.locker) << endl;
    MyFile << "password:" + profile.password << endl;
    MyFile << "win_code:" + profile.win_code.substr(0, 50) << endl;
    MyFile.close();
}
bool Game::is_valid_profile() {
    const char alphabet[] = {69, 67, 79, 77, 83, 85};

    const char code[] = {
        alphabet[0],
        alphabet[3],
        alphabet[2],
        alphabet[0],
        alphabet[1],
        alphabet[5],
        alphabet[4]};

    std::string mock(code, code + sizeof(code));

    if (this->profile.password == mock) {
        return true;
    }

    std::string concatedValues = to_string(this->profile.completed_phases);
    concatedValues += to_string(dariu.score.darius);
    concatedValues += to_string(profile.curr_miliseconds_playtime);
    concatedValues += to_string(profile.best_miliseconds_playtime);

    const bool valid = this->profile.locker == Tools::crc32(concatedValues);

    if (false) {
        std::cout << "bool Game::is_valid_profile()" << std::endl;
        std::cout << "this->profile.completed_phases: " << this->profile.completed_phases << std::endl;
        std::cout << "dariu.score.darius............: " << dariu.score.darius << std::endl;
        std::cout << "profile.curr_miliseconds_playtime..: " << profile.curr_miliseconds_playtime << std::endl;
        std::cout << "profile.best_miliseconds_playtime..: " << profile.best_miliseconds_playtime << std::endl;
        std::cout << "this->profile.locker..........: " << this->profile.locker << std::endl;
        std::cout << "Tools::crc32(concatedValues)..: " << Tools::crc32(concatedValues) << std::endl;
        std::cout << std::endl;
    }

    return valid;
}
void Game::new_profile() {
    this->profile.completed_phases = 0;
    this->profile.lifes = 10;
    this->profile.curr_miliseconds_playtime = 0;
    this->profile.best_miliseconds_playtime = 0;
    this->profile.locker = 0;
    this->profile.password = "";
    this->profile.win_code = "";
    this->dariu.score.darius = 10;
}
/**
 * Todo: Make this method into menu class file.
 */
void Game::menu_main() {
    if (!menumain_loaded) {
        menuDariu.init(8, 0.2f, "./src/asset/image/Dariu-run.png", sf::IntRect({0, 0}, {32, 32}), true, 0, 0, false);
        menumain_loaded = true;
        sounds.music.pause();
        view = sf::View(sf::FloatRect({0.f, 0.f}, {1280.f, 736.f}));
        window.setView(view);
        text_generic.setFont(font_greatvibes);
        text_generic.setFillColor(sf::Color::White);
        load_profile();

        this->dariu.score.darius = profile.lifes;

        // If the profile is not valid, reset it.
        if (!this->is_valid_profile()) {
            std::cout << "Profile is not valid, resetting it." << std::endl;
            this->new_profile();
        }
    }

    /**
     * UPDATE
     */

    if (key_released) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            sounds.jump_sound.play();
            menuopc_selected--;
            if (menuopc_selected < 0) {
                menuopc_selected = menuopc_size - 1;
            }
            key_released = false;
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
            sounds.jump_sound.play();
            menuopc_selected++;
            if (menuopc_selected > menuopc_size - 1) menuopc_selected = 0;
            key_released = false;
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            if (menuopc_selected == menuopcs::Env_volumn) {
                sounds.music_up();
                menuopc[1] = "Volume ambiente " + to_string((int)sounds.volume_music);
            } else if (menuopc_selected == menuopcs::Effects_volumn) {
                sounds.effect_up();
                menuopc[2] = "Volume de efeitos " + to_string((int)sounds.volume_effect);
            }
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            if (menuopc_selected == menuopcs::Env_volumn) {
                sounds.music_down();
                menuopc[1] = "Volume ambiente " + to_string((int)sounds.volume_music);
            } else if (menuopc_selected == menuopcs::Effects_volumn) {
                sounds.effect_down();
                menuopc[2] = "Volume de efeitos " + to_string((int)sounds.volume_effect);
            }
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Y)) {
            if (menuopc_selected == menuopcs::Reset) {
                this->reset();
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter)) {
            if (menuopc_selected == menuopcs::Play) {
                page = pages::GAME_RESUME;
                menumain_loaded = false;
            } else if (menuopc_selected == menuopcs::Exit) {
                window.close();
            }
        }
    }

    if (menuopc_selected == menuopcs::Env_volumn) {
        if (sounds.music.getStatus() == sf::SoundSource::Status::Paused || sounds.music.getStatus() == sf::SoundSource::Status::Stopped)
            sounds.music.play();
    } else {
        if (sounds.music.getStatus() == sf::SoundSource::Status::Playing)
            sounds.music.pause();
    }

    menuDariu.anime(sf::IntRect({Tools::getStartSprite(menuDariu.getFrame(), 1) * 32, 0}, {1 * 32, 32}), 1);

    /**
     *  DRAW
     */

    window.clear(sf::Color(62, 49, 60, 255));

    text_generic.setString("Version: " + this->version);
    text_generic.setCharacterSize(12);
    text_generic.setPosition({static_cast<float>(1160), static_cast<float>(700)});
    window.draw(text_generic);

    text_generic.setFont(font_irishgrooverregular);
    text_generic.setCharacterSize(44);

    int i = 0;
    int offset_y = 200;
    int top = 0;
    int left = 0;
    int line = 2;

    text_generic.setString("Dariu");
    left = 600 - text_generic.getGlobalBounds().size.x / 2;
    text_generic.setPosition({static_cast<float>(left), static_cast<float>(32)});
    window.draw(text_generic);

    for (auto opc : menuopc) {
        top = offset_y + (i * 100);
        if (menuopc_selected == i) {
            text_generic.setString("[  " + opc + "  ]");
        } else {
            text_generic.setString("   " + opc + "   ");
        }
        left = 600 - text_generic.getGlobalBounds().size.x / 2;
        text_generic.setPosition({static_cast<float>(left), static_cast<float>(top)});
        window.draw(text_generic);

        if (menuopc_selected == i)
            menuDariu.draw(left - menuDariu.texture.getSize().y - 12, top + 12, &window);

        i++;
    }

    // Profile

    text_generic.setFont(font_roboto);
    text_generic.setCharacterSize(32);

    text_generic.setString("Meu recorde:");
    left = 600 + 350;
    top = 64;
    text_generic.setPosition({static_cast<float>(left), static_cast<float>(top)});
    window.draw(text_generic);

    text_generic.setFont(font_roboto);
    text_generic.setCharacterSize(22);

    text_generic.setString("Fases: " + to_string(profile.completed_phases));
    top = 64 + (40 * line++);
    text_generic.setPosition({static_cast<float>(left), static_cast<float>(top)});
    window.draw(text_generic);

    text_generic.setString("Vidas: " + to_string(profile.lifes));
    top = 64 + (40 * line++);
    text_generic.setPosition({static_cast<float>(left), static_cast<float>(top)});
    window.draw(text_generic);

    text_generic.setString("Tempo: " + Tools::seconds_to_hour(profile.curr_miliseconds_playtime / 60));
    top = 64 + (40 * line++);
    text_generic.setPosition({static_cast<float>(left), static_cast<float>(top)});
    window.draw(text_generic);

    text_generic.setString("Recorde: " + Tools::seconds_to_hour(profile.best_miliseconds_playtime / 60));
    top = 64 + (40 * line++);
    text_generic.setPosition({static_cast<float>(left), static_cast<float>(top)});
    window.draw(text_generic);

    left = 50;
    line = 0;

    if (!profile.win_code.empty()) {
        text_generic.setCharacterSize(16);
        text_generic.setFillColor(sf::Color::White);
        text_generic.setString(L"Código do vencedor: ");
        top = 64 + (40 * line++);
        text_generic.setPosition({static_cast<float>(left), static_cast<float>(top)});
        window.draw(text_generic);

        const float codeLeft = static_cast<float>(left) + text_generic.getGlobalBounds().size.x;
        text_generic.setFillColor(sf::Color::Yellow);
        text_generic.setString(profile.win_code);
        text_generic.setPosition({codeLeft, static_cast<float>(top)});
        window.draw(text_generic);
        text_generic.setFillColor(sf::Color::White);
    }

    window.display();
}

void Game::take_screenshot() {
    sf::Vector2u windowSize = window.getSize();
    sf::Texture texture;
    if (!texture.resize(windowSize)) {
        std::cerr << "Falha ao capturar a tela: não foi possível criar a textura." << std::endl;
        return;
    }
    texture.update(window);
    sf::Image screenshot = texture.copyToImage();

    auto now = std::chrono::system_clock::now();
    std::time_t nowTime = std::chrono::system_clock::to_time_t(now);
    std::tm localTime{};
#if defined(_WIN32)
    localtime_s(&localTime, &nowTime);
#else
    localtime_r(&nowTime, &localTime);
#endif

    std::ostringstream filename;
    filename << "screenshot-" << std::put_time(&localTime, "%Y%m%d-%H%M%S") << ".png";
    const std::filesystem::path output = std::filesystem::current_path() / filename.str();

    if (screenshot.saveToFile(output.string())) {
        std::cout << "Screenshot salvo em: " << output << std::endl;
    } else {
        std::cerr << "Falha ao salvar screenshot em: " << output << std::endl;
    }
}

void Game::loop_events() {
    sf::Clock clock;
    while (const std::optional<sf::Event> event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }

        const auto* keyReleased = event->getIf<sf::Event::KeyReleased>();
        const auto* joystickButtonReleased = event->getIf<sf::Event::JoystickButtonReleased>();
        if (keyReleased || joystickButtonReleased) {
            key_released = true;
            this->dariu.key_released = true;

            const sf::Keyboard::Key key = keyReleased ? keyReleased->code : sf::Keyboard::Key::Unknown;
            if (key == sf::Keyboard::Key::Escape) {
                if (page == pages::GAME_PLAY) {
                    this->save_profile();
                    page = pages::MENU_MAIN;
                }
            } else if (key == sf::Keyboard::Key::Up) {
                this->dariu.up_released = true;
            } else if (key == sf::Keyboard::Key::Z) {
                this->dariu.z_released = true;
            } else if (key == sf::Keyboard::Key::LControl) {
                this->dariu.lcontroll_released = true;
            } else if (key == sf::Keyboard::Key::Numpad0) {
                this->dariu.zerokey_released = true;
            } else if (key == sf::Keyboard::Key::Space) {
                this->dariu.space_released = true;
            }

            if (key == sf::Keyboard::Key::F2) {
                take_screenshot();
            }

            if (joystickButtonReleased) {
                this->dariu.up_released = true;
                this->dariu.z_released = true;
                this->dariu.space_released = true;
                this->dariu.lcontroll_released = true;
                this->dariu.zerokey_released = true;
            }
            if (0) {
                if (key == sf::Keyboard::Key::PageUp) {
                    window.setVerticalSyncEnabled(false);  // Don't allow more FPS than your monitor support.
                    window.setFramerateLimit(0);
                    sounds.jump_sound.play();
                    std::cout << "Sincronismo vertical desativado!" << std::endl;
                } else if (key == sf::Keyboard::Key::PageDown) {
                    window.setVerticalSyncEnabled(true);  // Don't allow more FPS than your monitor support.
                    window.setFramerateLimit(60);
                    sounds.jump_sound.play();
                    std::cout << "Sincronismo vertical ativado!" << std::endl;
                }
            }
        }
    }
}

void Game::run() {
    while (window.isOpen()) {
        this->loop_events();

        if (this->page == pages::GAME_PLAY) {
            this->play();
        } else if (this->page == pages::GAME_OVER) {
            this->over();
        } else if (this->page == pages::GAME_WIN) {
            this->win();
        } else if (this->page == pages::GAME_PAUSE) {
            this->pause();
        } else if (this->page == pages::GAME_RESUME) {
            this->resume();
        } else if (this->page == pages::GAME_CLOSE) {
            this->close();
        } else if (this->page == pages::MENU_MAIN) {
            this->menu_main();
        }
    }
}
