#include "enimies.hpp"

#include <iostream>

using namespace std;

/**
 * Base class for enimies
 */

Enimy::Enimy() {
    direction_y = -1;
};

void Enimy::update(Tilemap* tilemap, Sounds* sounds) {
    if (this->jetPack) {
        this->updateFly(tilemap, sounds);
    } else {
        this->updateWalk(tilemap, sounds);
    }
}
void Enimy::updateWalk(Tilemap* tilemap, Sounds* sounds) {
    switch (state) {
        case (States::Normal): {
            add_gravity();
            add_water_resistence_vertical(tilemap);
            collision_y(tilemap, sounds);

            if (direction_x == 1) velocity.x = 0.5;
            if (direction_x == -1) velocity.x = -0.5;

            add_water_resistence_horizontal(tilemap);

            pos.position.x += velocity.x;

            collision_x(tilemap, sounds);
            break;
        }
        case (States::DieStart): {
            state = States::Dieing;
            jump(true);
            break;
        }
        case (States::Dieing): {
            add_gravity();
            add_water_resistence_vertical(tilemap);
            if (pos.position.y > (tilemap->H * 32) + 32) state = States::Died;
            break;
        }
        case (States::Died): {
            break;
        }
        case (States::ReviveStart): {
            break;
        }
        case (States::Reviving): {
            break;
        }
        case (States::Revived): {
            break;
        }
    }
    collision_other(tilemap, sounds);
    collision_portal(tilemap, sounds);
}

void Enimy::updateFly(Tilemap* tilemap, Sounds* sounds) {
    if (this->jetPackFuel > 0) {
        this->jetPackFuel -= this->jetPackConsume;
    }
    if (this->jetPackFuel <= 0) {
        this->jetPack = false;
        this->jetPackFuel = 0;
    }
    switch (state) {
        case (States::Normal): {
            velocity.y = 0;

            if (direction_y == 1) velocity.y = 0.5;
            if (direction_y == -1) velocity.y = -0.5;

            add_water_resistence_horizontal(tilemap);
            // const int ver = pos.position.y + 32;
            // const int hor = pos.position.x + 16;
            // const int x = ver / 32;
            // const int y = hor / 32;
            // const int previous = 1;

            // const char frontRightBlock = tilemap->getTileChar(x, y + previous);
            // const char frontLeftBlock = tilemap->getTileChar(x, y - previous);

            // const char upRightBlock = tilemap->getTileChar(x - 1, y + previous);
            // const char upLeftBlock = tilemap->getTileChar(x - 1, y - previous);

            // if (direction_x == 1 && frontRightBlock != ' ')
            //     velocity.y = -5;
            // else if (direction_x == -1 && frontLeftBlock != ' ')
            //     velocity.y = -5;

            pos.position.y += velocity.y;

            collision_y(tilemap, sounds);

            if (direction_x == 1) velocity.x = 1;
            if (direction_x == -1) velocity.x = -1;

            add_water_resistence_horizontal(tilemap);

            pos.position.x += velocity.x;

            collision_x(tilemap, sounds);
            break;
        }
        case (States::DieStart): {
            state = States::Dieing;
            jump(true);
            break;
        }
        case (States::Dieing): {
            add_gravity();
            add_water_resistence_vertical(tilemap);
            if (pos.position.y > (tilemap->H * 32) + 32) state = States::Died;
            break;
        }
        case (States::Died): {
            break;
        }
        case (States::ReviveStart): {
            break;
        }
        case (States::Reviving): {
            break;
        }
        case (States::Revived): {
            break;
        }
    }
    collision_other(tilemap, sounds);
    collision_portal(tilemap, sounds);
}

void Enimy::draw(sf::RenderWindow* w) {
    actor_spr.setPosition({pos.position.x, pos.position.y});

    if (velocity.x == 0) {
        actor_spr.setTexture(actor_tex_idle);
        actor_spr.setTextureRect(sf::IntRect({Tools::getStartSprite((int)i_idle_sprite % 11, direction_x) * 32, 0}, {direction_x * 32, 32}));
        i_idle_sprite += 0.2;
    } else {
        actor_spr.setTexture(actor_tex);
        actor_spr.setTextureRect(sf::IntRect({Tools::getStartSprite((int)pos.position.x % 12, direction_x) * 32, 0}, {direction_x * 32, 32}));
    }
    w->draw(actor_spr);
}

void Enimy::on_collide(std::string where, int i, int j, Tilemap* tilemap, Sounds* sounds) {
    if (where == "left") {
        direction_x = 1;
        if (this->updates % 2 == 0) {
            this->jetPack = false;
        }
    };
    if (where == "right") {
        direction_x = -1;
        if (this->updates % 2 == 0) {
            this->jetPack = false;
        }
    };
}
void Enimy::on_collide_other(int i, int j, Tilemap* tilemap, Sounds* sounds) {
    Actor::on_collide_other(i, j, tilemap, sounds);
}
void Enimy::die(Tilemap* tilemap, Sounds* sounds) {
    if (state == States::Normal) {
        state = States::DieStart;
        if (sounds->enimydie_sound.getStatus() == sf::SoundSource::Status::Stopped) sounds->enimydie_sound.play();

        int selected = Tools::getRandInt(0, 5);

        if (selected == 1 && sounds->enimydieinfernu_sound.getStatus() == sf::SoundSource::Status::Stopped) sounds->enimydieinfernu_sound.play();
        if (selected == 2 && sounds->enimydiedemoin_sound.getStatus() == sf::SoundSource::Status::Stopped) sounds->enimydiedemoin_sound.play();
        if (selected == 3 && sounds->enimydiein321_sound.getStatus() == sf::SoundSource::Status::Stopped) sounds->enimydiein321_sound.play();
        if (selected == 4 && sounds->enimydieraul_sound.getStatus() == sf::SoundSource::Status::Stopped) sounds->enimydieraul_sound.play();
        if (selected == 5 && sounds->enimydievendoluz_sound.getStatus() == sf::SoundSource::Status::Stopped) sounds->enimydievendoluz_sound.play();
    }
}

/**
 * Zarik is enimy Char #
 */

Zarik::Zarik() {
    animeEatingSalad.init(4, 0.1f, "./src/asset/image/Zarik/Zarik-eating-salad.png", sf::IntRect({0, 0}, {32, 32}), true, 0, 0, false);
    animeSwim.init(4, 0.2f, "./src/asset/image/Zarik/Zarik-swim.png", sf::IntRect({0, 0}, {32, 32}), true, 0, 0, false);
    (void)actor_tex_fall.loadFromFile("./src/asset/image/Zarik/Zarik-run.png");
    (void)actor_tex_jump.loadFromFile("./src/asset/image/Zarik/Zarik-run.png");
    (void)actor_tex.loadFromFile("./src/asset/image/Zarik/Zarik-run.png");
    (void)actor_tex_idle.loadFromFile("./src/asset/image/Zarik/Zarik-run.png");
};

void Zarik::update(Tilemap* tilemap, Sounds* sounds) {
    Enimy::update(tilemap, sounds);
    this->updates++;

    if (this->updates % 2000 == 0) {
        this->gravityOn = !this->gravityOn;
    }
    if (gravityOn == false && !this->completelyInWater(tilemap)) {
        gravityOn = true;
    }

    if (this->liquors > 0) {
        if (this->specialAction != SpecialAction::EatingSalad) {
            this->specialAction = SpecialAction::EatingSalad;
        }
        this->liquors -= 0.01;
    } else {
        if (this->specialAction == SpecialAction::EatingSalad) {
            this->specialAction = SpecialAction::Nothing;
        }
    }

    if (this->updates > 9999) this->updates = 0;
}
void Zarik::updateWalk(Tilemap* tilemap, Sounds* sounds) {
    switch (state) {
        case (States::Normal): {
            if (this->updates % this->id == 0) {
                if (this->state == States::Normal) {
                    if (this->on_ground) {
                        i_jump_sprite = 0;
                        i_fall_sprite = 0;
                        // Enimy::jump(tilemap);
                    }
                }
            }
            // if ((this->updates + (this->id * 10)) % 4000 == 0) {
            //     if (this->state == States::Normal) {
            //         direction_x = -direction_x;
            //     }
            // }
            if (gravityOn) {
                add_gravity();
            } else {
                if (this->submersedInWater(tilemap)) {
                    pos.position.y += -0.2;
                }
            }
            add_water_resistence_vertical(tilemap);
            collision_y(tilemap, sounds);

            if (this->specialAction == SpecialAction::Nothing) {
                if (direction_x == 1) velocity.x = 0.5;
                if (direction_x == -1) velocity.x = -0.5;
                add_water_resistence_horizontal(tilemap);
                pos.position.x += velocity.x;
            }

            collision_x(tilemap, sounds);
            break;
        }
        case (States::DieStart): {
            state = States::Dieing;
            jump(true);
            break;
        }
        case (States::Dieing): {
            add_gravity();
            add_water_resistence_vertical(tilemap);
            if (pos.position.y > (tilemap->H * 32) + 32) state = States::Died;
            break;
        }
        case (States::Died): {
            break;
        }
        case (States::ReviveStart): {
            break;
        }
        case (States::Reviving): {
            break;
        }
        case (States::Revived): {
            break;
        }
    }
    collision_other(tilemap, sounds);
    collision_portal(tilemap, sounds);
}
void Zarik::draw(sf::RenderWindow* w, Tilemap* tilemap) {
    actor_spr.setPosition({pos.position.x, pos.position.y});

    if (this->inWater(tilemap)) {
        const int spriteWidth = static_cast<int>(pos.size.x);
        const int spriteHeight = static_cast<int>(pos.size.y);
        animeSwim.anime(sf::IntRect({Tools::getStartSprite(animeSwim.getFrame(), direction_x) * spriteWidth, 0}, {direction_x * spriteWidth, spriteHeight}), direction_x);
        animeSwim.draw(pos.position.x, pos.position.y, w);

    } else if (on_ground) {
        if (velocity.x == 0) {
            actor_spr.setTexture(actor_tex_idle);
            actor_spr.setTextureRect(sf::IntRect({Tools::getStartSprite((int)i_idle_sprite % 3, direction_x) * 32, 0}, {direction_x * 32, 32}));
            i_idle_sprite += 0.1;
            w->draw(actor_spr);
        } else {
            if (this->specialAction == SpecialAction::Nothing) {
                actor_spr.setTexture(actor_tex);
                actor_spr.setTextureRect(sf::IntRect({Tools::getStartSprite((int)(pos.position.x / 2) % 4, direction_x) * 32, 0}, {direction_x * 32, 32}));
                w->draw(actor_spr);
            } else {  // For now it is eating salad

                animeEatingSalad.animeAuto();
                animeEatingSalad.draw(pos.position.x, pos.position.y, w);
                drawDowntimeSalad(w);
            }
        }
    } else {
        actor_spr.setTexture(actor_tex_jump);
        actor_spr.setTextureRect(sf::IntRect({Tools::getStartSprite((int)i_jump_sprite % 4, -direction_x) * 32, 0}, {-direction_x * 32, 32}));
        i_jump_sprite += 0.25;
        w->draw(actor_spr);
    }
}
void Zarik::on_collide(std::string where, int i, int j, Tilemap* tilemap, Sounds* sounds) {
    Enimy::on_collide(where, i, j, tilemap, sounds);
}
void Zarik::on_collide_other(int i, int j, Tilemap* tilemap, Sounds* sounds) {
    Enimy::on_collide_other(i, j, tilemap, sounds);
}
void Zarik::die(Tilemap* tilemap, Sounds* sounds) {
    Enimy::die(tilemap, sounds);
}
double Zarik::drinkLiquor(int liquors) {
    if (this->specialAction == SpecialAction::EatingSalad) {
        return liquors;
    }

    if (liquors > 0) {
        this->liquors += liquors <= 10 ? liquors : 10;
        if (this->liquors > this->maxLiquors) {
            this->maxLiquors = this->liquors;
        }
    }

    return liquors >= 10 ? liquors - 10 : 0;
}
void Zarik::drawDowntimeSalad(sf::RenderWindow* w) {
    float xLeft = pos.position.x + pos.size.x;
    float width = this->maxLiquors;
    float x = this->liquors;
    const float barWidth = 10.f;

    sf::RectangleShape border(sf::Vector2f(pos.position.x, pos.position.y));
    border.setFillColor(sf::Color(255, 0, 0, 255));
    border.setPosition({xLeft, pos.position.y + width});
    border.setSize(sf::Vector2f(barWidth, 3));
    w->draw(border);

    sf::RectangleShape rectangle(sf::Vector2f(pos.position.x, pos.position.y));
    rectangle.setFillColor(sf::Color(255, 255, 255, 255));
    rectangle.setPosition({xLeft, pos.position.y + width});
    float scaledWidth = 0.f;
    if (width > 0.f) {
        scaledWidth = (x / width) * barWidth;
        if (scaledWidth > barWidth) scaledWidth = barWidth;
        if (scaledWidth < 0.f) scaledWidth = 0.f;
    }
    rectangle.setSize(sf::Vector2f(scaledWidth, 3));
    w->draw(rectangle);
}

void Zarik::sayProtest(Sounds* sounds) {
    if (this->protestType == 0) {
        if (sounds->enimy_what_i_did_sound.getStatus() == sf::SoundSource::Status::Stopped) {
            sounds->enimy_are_you_crazy_sound.play();
            this->protestType = 1;
        }
    } else {
        if (sounds->enimy_are_you_crazy_sound.getStatus() == sf::SoundSource::Status::Stopped) {
            sounds->enimy_what_i_did_sound.play();
            this->protestType = 0;
        }
    }
}

/**
 * Box1 is enimy Char O
 */

Box1::Box1() {
    actorIdle.init(1, 0.f, "./src/asset/image/Box1/Box1-iddle.png", sf::IntRect({0, 0}, {32, 32}), true, 0, 0, false);
    actorRun.init(6, 0.2f, "./src/asset/image/Box1/Box1-run.png", sf::IntRect({0, 0}, {32, 32}), true, 0, 0, false);
    velocity.x = 0;
    velocity.y = 0;
}

void Box1::update(Tilemap* tilemap, Sounds* sounds) {
    wasTouchingOtherBox = isTouchingOtherBox;
    isTouchingOtherBox = false;

    Enimy::update(tilemap, sounds);
    this->updates++;
    if (this->updates > 9999) this->updates = 0;
}

void Box1::updateWalk(Tilemap* tilemap, Sounds* sounds) {
    isMoving = false;

    switch (state) {
        case (States::Normal): {
            const bool wasOnGround = on_ground;
            const bool wasFalling = velocity.y > 0.f;
            add_gravity();
            add_water_resistence_vertical(tilemap);
            collision_y(tilemap, sounds);
            if (!wasOnGround && wasFalling && on_ground && sounds->drop_sound.getStatus() == sf::SoundSource::Status::Stopped) {
                sounds->drop_sound.play();
            }
            isMoving = velocity.x != 0.f;
            pos.position.x += velocity.x;
            collision_x(tilemap, sounds);
            velocity.x = 0;
            break;
        }
        case (States::DieStart): {
            state = States::Dieing;
            jump(true);
            break;
        }
        case (States::Dieing): {
            add_gravity();
            add_water_resistence_vertical(tilemap);
            if (pos.position.y > (tilemap->H * 32) + 32) state = States::Died;
            break;
        }
        case (States::Died): {
            break;
        }
        case (States::ReviveStart): {
            break;
        }
        case (States::Reviving): {
            break;
        }
        case (States::Revived): {
            break;
        }
    }
    collision_other(tilemap, sounds);
    collision_portal(tilemap, sounds);
}

void Box1::touchOtherBox(Sounds* sounds) {
    if (!wasTouchingOtherBox && !isTouchingOtherBox && sounds->drop_sound.getStatus() == sf::SoundSource::Status::Stopped) {
        sounds->drop_sound.play();
    }
    isTouchingOtherBox = true;
}

void Box1::draw(sf::RenderWindow* w) {
    if (isMoving) {
        actorRun.animeAuto();
        actorRun.draw(pos.position.x, pos.position.y, w);
    } else {
        actorIdle.animeAuto();
        actorIdle.draw(pos.position.x, pos.position.y, w);
    }
}

/**
 * Catraca is enimy
 */

Catraca::Catraca() {
    (void)actor_tex_fall.loadFromFile("./src/asset/image/catraca_fall.png");
    (void)actor_tex_jump.loadFromFile("./src/asset/image/catraca_jump.png");
    (void)actor_tex.loadFromFile("./src/asset/image/catraca.png");
    (void)actor_tex_idle.loadFromFile("./src/asset/image/catraca_idle.png");
};

void Catraca::update(Tilemap* tilemap, Sounds* sounds) {
    Enimy::update(tilemap, sounds);
    this->updates++;
    if (this->updates > 9999) this->updates = 0;
}
void Catraca::updateWalk(Tilemap* tilemap, Sounds* sounds) {
    switch (state) {
        case (States::Normal): {
            if (this->updates % this->id == 0) {
                if (this->state == States::Normal) {
                    if (this->on_ground) {
                        i_jump_sprite = 0;
                        i_fall_sprite = 0;
                        Enimy::jump(tilemap);
                    }
                }
            }
            // if ((this->updates + (this->id * 10)) % 4000 == 0) {
            //     if (this->state == States::Normal) {
            //         direction_x = -direction_x;
            //     }
            // }
            add_gravity();
            add_water_resistence_vertical(tilemap);
            collision_y(tilemap, sounds);

            if (direction_x == 1) velocity.x = 0.5;
            if (direction_x == -1) velocity.x = -0.5;

            add_water_resistence_horizontal(tilemap);

            pos.position.x += velocity.x;

            collision_x(tilemap, sounds);
            break;
        }
        case (States::DieStart): {
            state = States::Dieing;
            jump(true);
            break;
        }
        case (States::Dieing): {
            add_gravity();
            add_water_resistence_vertical(tilemap);
            if (pos.position.y > (tilemap->H * 32) + 32) state = States::Died;
            break;
        }
        case (States::Died): {
            break;
        }
        case (States::ReviveStart): {
            break;
        }
        case (States::Reviving): {
            break;
        }
        case (States::Revived): {
            break;
        }
    }
    collision_other(tilemap, sounds);
    collision_portal(tilemap, sounds);
}
void Catraca::draw(sf::RenderWindow* w) {
    actor_spr.setPosition({pos.position.x, pos.position.y});

    if (on_ground) {
        if (velocity.x == 0) {
            actor_spr.setTexture(actor_tex_idle);
            actor_spr.setTextureRect(sf::IntRect({Tools::getStartSprite((int)i_idle_sprite % 7, direction_x) * 32, 0}, {direction_x * 32, 32}));
            i_idle_sprite += 0.2;
        } else {
            actor_spr.setTexture(actor_tex);
            actor_spr.setTextureRect(sf::IntRect({Tools::getStartSprite((int)pos.position.x % 8, direction_x) * 32, 0}, {direction_x * 32, 32}));
        }
    } else {
        // if (velocity.y > 0) {
        //     actor_spr.setTexture(actor_tex_fall);
        //     actor_spr.setTextureRect(sf::IntRect({Tools::getStartSprite((int)i_fall_sprite % 1, direction_x) * 32, 0}, {direction_x * 32, 32}));
        //     i_fall_sprite += 0.4;
        // } else {
        actor_spr.setTexture(actor_tex_jump);
        actor_spr.setTextureRect(sf::IntRect({Tools::getStartSprite((int)i_jump_sprite % 8, -direction_x) * 32, 0}, {-direction_x * 32, 32}));
        i_jump_sprite += 0.25;
        // }
    }
    w->draw(actor_spr);
}
void Catraca::on_collide(std::string where, int i, int j, Tilemap* tilemap, Sounds* sounds) {
    Enimy::on_collide(where, i, j, tilemap, sounds);
}
void Catraca::on_collide_other(int i, int j, Tilemap* tilemap, Sounds* sounds) {
    Enimy::on_collide_other(i, j, tilemap, sounds);
}
void Catraca::die(Tilemap* tilemap, Sounds* sounds) {
    Enimy::die(tilemap, sounds);
}
/**
 * Sova is enimy
 */

Sova::Sova() {
    (void)actor_tex_fall.loadFromFile("./src/asset/image/sova.png");
    (void)actor_tex.loadFromFile("./src/asset/image/sova.png");
    (void)actor_tex_idle.loadFromFile("./src/asset/image/sova.png");
    (void)actor_tex_jump.loadFromFile("./src/asset/image/Sova-jump.png");
    (void)actor_tex_fall.loadFromFile("./src/asset/image/Sova-fall.png");
    actorJetpack.init(3, 0.5f, "./src/asset/image/Sova-jetpack.png", sf::IntRect({0, 0}, {32, 32}), true, 0, 0, false);
};

void Sova::update(Tilemap* tilemap, Sounds* sounds) {
    Enimy::update(tilemap, sounds);
    if ((this->updates + (this->id * 10)) % 300 == 0) {
        if (this->state == States::Normal) {
            Enimy::jump(tilemap);
        }
    }

    if (this->updates > 0) {
        if (this->updates % 150 == 0) {
            Enimy::shot(sounds);
        }
        if (this->updates % 50 == 0) {
            if (this->on_ground) {
                if (this->jetPackFuel <= 0)
                    this->jetPackFuel = 100;
            } else {
                if (!this->inWater(tilemap)) {
                    this->jetPack = true;
                }
            }
        }
    }

    Enimy::update_bullets(tilemap, sounds);
    this->updates++;
    if (this->updates > 9999) this->updates = 0;
}
void Sova::draw(sf::RenderWindow* w) {
    actor_spr.setPosition({pos.position.x, pos.position.y});
    const int spriteWidth = static_cast<int>(pos.size.x);
    const int spriteHeight = static_cast<int>(pos.size.y);

    if (this->jetPack) {
        actorJetpack.anime(sf::IntRect({Tools::getStartSprite(actorJetpack.getFrame(), direction_x) * spriteWidth, 0}, {direction_x * spriteWidth, spriteHeight}), direction_x);
        actorJetpack.draw(pos.position.x, pos.position.y, w);
        this->drawJetpackTime(w);
    } else {
        if (on_ground) {
            actor_spr.setTexture(actor_tex);
            actor_spr.setTextureRect(sf::IntRect({Tools::getStartSprite((int)pos.position.x % 6, direction_x * -1) * 32, 0}, {(direction_x * -1) * 32, 32}));
        } else {
            if (velocity.y > 0) {  // Fall
                actor_spr.setTexture(actor_tex_fall);
                actor_spr.setTextureRect(sf::IntRect({Tools::getStartSprite((int)pos.position.x % 1, direction_x * -1) * 32, 0}, {(direction_x * -1) * 32, 32}));
            } else {
                actor_spr.setTexture(actor_tex_jump);
                actor_spr.setTextureRect(sf::IntRect({Tools::getStartSprite((int)pos.position.x % 1, direction_x * -1) * 32, 0}, {(direction_x * -1) * 32, 32}));
            }
        }
        w->draw(actor_spr);
    }
    Enimy::draw_bullets(w);
}
void Sova::on_collide(std::string where, int i, int j, Tilemap* tilemap, Sounds* sounds) {
    Enimy::on_collide(where, i, j, tilemap, sounds);

    if (where == "top") {
        direction_y = this->updates % 2;
    } else if (where == "ground") {
        direction_y = -1;
    };
}
void Sova::on_collide_other(int i, int j, Tilemap* tilemap, Sounds* sounds) {
    Enimy::on_collide_other(i, j, tilemap, sounds);
}
void Sova::die(Tilemap* tilemap, Sounds* sounds) {
    Enimy::die(tilemap, sounds);
}
/**
 * Cannon is enimy
 */

Cannon::Cannon() {
    (void)actor_tex_fall.loadFromFile("./src/asset/image/nest.png");
    (void)actor_tex.loadFromFile("./src/asset/image/nest.png");
    (void)actor_tex_idle.loadFromFile("./src/asset/image/nest.png");
};

void Cannon::update(Tilemap* tilemap, Sounds* sounds) {
    switch (state) {
        case (States::Normal): {
            add_gravity();
            add_water_resistence_vertical(tilemap);
            collision_y(tilemap, sounds);

            if (direction_x == 1) velocity.x = 0.5;
            if (direction_x == -1) velocity.x = -0.5;

            break;
        }
        case (States::DieStart): {
            state = States::Dieing;
            jump(true);
            break;
        }
        case (States::Dieing): {
            add_gravity();
            add_water_resistence_vertical(tilemap);
            if (pos.position.y > (tilemap->H * 32) + 32) state = States::Died;
            break;
        }
        case (States::Died): {
            break;
        }
        case (States::ReviveStart): {
            break;
        }
        case (States::Reviving): {
            break;
        }
        case (States::Revived): {
            break;
        }
    }
}
void Cannon::draw(sf::RenderWindow* w) {
    actor_spr.setPosition({pos.position.x, pos.position.y});
    if (on_ground) {
        actor_spr.setTexture(actor_tex);
        actor_spr.setTextureRect(sf::IntRect({0, 0}, {32, 32}));
    }
    w->draw(actor_spr);
}
void Cannon::on_collide(std::string where, int i, int j, Tilemap* tilemap, Sounds* sounds) {
    Enimy::on_collide(where, i, j, tilemap, sounds);
}
void Cannon::on_collide_other(int i, int j, Tilemap* tilemap, Sounds* sounds) {
    Enimy::on_collide_other(i, j, tilemap, sounds);
}
void Cannon::die(Tilemap* tilemap, Sounds* sounds) {
    Enimy::die(tilemap, sounds);
}
/**
 * Bulletc is enimy
 */

Bulletc::Bulletc() {
    actorRun.init(9, 0.2f, "./src/asset/image/arara.png", sf::IntRect({0, 0}, {32, 32}), true, 0, 0, false);
    (void)actor_tex_fall.loadFromFile("./src/asset/image/arara.png");
    (void)actor_tex.loadFromFile("./src/asset/image/arara.png");
    (void)actor_tex_idle.loadFromFile("./src/asset/image/arara.png");
    on_ground = true;
    direction_x = -1;
};

void Bulletc::update(Tilemap* tilemap, Sounds* sounds) {
    switch (state) {
        case (States::Normal): {
            if (direction_x == 1) velocity.x = 0.9;
            if (direction_x == -1) velocity.x = -0.9;

            pos.position.x += velocity.x;

            if (pos.position.x < 0) {
                reset_position();
            } else {
                if (pos.position.x + pos.size.x > tilemap->W * 32) {
                    reset_position();
                }
            }

            break;
        }
        case (States::DieStart): {
            state = States::Dieing;
            jump(true);
            break;
        }
        case (States::Dieing): {
            add_gravity();
            add_water_resistence_vertical(tilemap);
            if (pos.position.y > (tilemap->H * 32) + 32) state = States::Died;
            break;
        }
        case (States::Died): {
            state = States::Normal;
            reset_position();
            break;
        }
        case (States::ReviveStart): {
            break;
        }
        case (States::Reviving): {
            break;
        }
        case (States::Revived): {
            break;
        }
    }
}
void Bulletc::draw(sf::RenderWindow* w) {
    const int spriteWidth = static_cast<int>(pos.size.x);
    const int spriteHeight = static_cast<int>(pos.size.y);
    actorRun.anime(sf::IntRect({Tools::getStartSprite(actorRun.getFrame(), direction_x) * spriteWidth, 0}, {direction_x * spriteWidth, spriteHeight}), direction_x);
    actorRun.draw(pos.position.x, pos.position.y, w);

    // actor_spr.setPosition({pos.position.x, pos.position.y});
    // if (on_ground) {
    //     int vel = (int)pos.position.x * 0.3;
    //     actor_spr.setTexture(actor_tex);
    //     actor_spr.setTextureRect(sf::IntRect({Tools::getStartSprite(8 - (vel % 9), direction_x) * 32, 0}, {direction_x * 32, 32}));
    // }
    // w->draw(actor_spr);
}
void Bulletc::on_collide(std::string where, int i, int j, Tilemap* tilemap, Sounds* sounds) {
    Enimy::on_collide(where, i, j, tilemap, sounds);
}
void Bulletc::on_collide_other(int i, int j, Tilemap* tilemap, Sounds* sounds) {
    Enimy::on_collide_other(i, j, tilemap, sounds);
}
void Bulletc::die(Tilemap* tilemap, Sounds* sounds) {
    Enimy::die(tilemap, sounds);
}
