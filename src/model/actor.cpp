#include "actor.hpp"

#include <algorithm>
#include <cmath>

#include "animation.hpp"
#include "iostream"
#include "tilemap.hpp"
#include "tools.hpp"

using namespace std;

Actor::Actor() : actor_spr(actor_tex_fall) {
    actorJetpack.init(3, 0.5f, "./src/asset/image/Dariu-jetpack.png", sf::IntRect({0, 0}, {32, 32}), true, 0, 0, false);
    actorRun.init(8, 0.5f, "./src/asset/image/Dariu-run.png", sf::IntRect({0, 0}, {32, 32}), true, 0, 0, false);
    actorIdle.init(1, 0.f, "./src/asset/image/Dariu-idle.png", sf::IntRect({0, 0}, {32, 32}), true, 0, 0, false);
    actorJump.init(1, 0.f, "./src/asset/image/Dariu-jump.png", sf::IntRect({0, 0}, {32, 32}), true, 0, 0, false);

    (void)actor_tex.loadFromFile("./src/asset/image/Dariu-run.png");
    (void)actor_tex_idle.loadFromFile("./src/asset/image/Dariu-idle.png");
    (void)actor_tex_jump.loadFromFile("./src/asset/image/Dariu-jump.png");
    (void)actor_tex_fall.loadFromFile("./src/asset/image/Dariu-run.png");
    actor_spr.setTexture(actor_tex_fall);
    start_pos = sf::FloatRect({672.f, 32.f}, {32.f, 32.f});
    abs_pos = pos;
    velocity = sf::Vector2f(0.f, 0.f);
    direction_x = 1;
    direction_y = 1;
    i_idle_sprite = 1;
    i_fall_sprite = 1;
    i_jump_sprite = 1;
    on_ground = false;
    gravity = 1.0;
    lift = -17;

    // sf::Color color = actorJetpack.setRandomColor();
    // actorRun.setColor(color);
    // actorIdle.setColor(color);
    // actorJump.setColor(color);
    // actor_spr.setColor(color);

    reset_position();
}

ActorCollisionResult collide_pushable_actor(Actor& actor, Actor& pushable) {
    ActorCollisionResult result;

    const float actorRight = actor.pos.position.x + actor.pos.size.x;
    const float actorBottom = actor.pos.position.y + actor.pos.size.y;
    const float pushableRight = pushable.pos.position.x + pushable.pos.size.x;
    const float pushableBottom = pushable.pos.position.y + pushable.pos.size.y;
    result.overlapX = std::min(actorRight, pushableRight) - std::max(actor.pos.position.x, pushable.pos.position.x);
    result.overlapY = std::min(actorBottom, pushableBottom) - std::max(actor.pos.position.y, pushable.pos.position.y);

    const bool onPushableTop = actor.velocity.y >= 0 &&
                               result.overlapX > 1.f &&
                               actorBottom >= pushable.pos.position.y - 0.001f &&
                               actorBottom <= pushable.pos.position.y + std::max(8.f, actor.velocity.y + 1.f);

    if (onPushableTop) {
        actor.pos.position.y = pushable.pos.position.y - actor.pos.size.y;
        actor.velocity.y = 0;
        actor.on_ground = true;
        result.where = "t";
        return result;
    }

    result.where = actor.pos.touch(pushable.pos);
    if (result.where == "l" && result.overlapY > 4.f && actor.velocity.x > 0.f) {
        actor.pos.position.x = pushable.pos.position.x - actor.pos.size.x;
        pushable.velocity.x = actor.velocity.x;
    } else if (result.where == "r" && result.overlapY > 4.f && actor.velocity.x < 0.f) {
        actor.pos.position.x = pushable.pos.position.x + pushable.pos.size.x;
        pushable.velocity.x = actor.velocity.x;
    }

    return result;
}

point Actor::getCoord(Tilemap* tilemap, int offset_i, int offset_j) {
    point coord;
    coord.i = (int)(pos.position.y + offset_i) / pos.size.y;
    coord.j = (int)(pos.position.x + offset_j) / pos.size.x;

    if (coord.i < 0) coord.i = 0;
    if (coord.i > tilemap->H - 1) coord.i = tilemap->H - 1;

    if (coord.j < 0) coord.j = 0;
    if (coord.j > tilemap->W) coord.j = tilemap->W - 1;

    return coord;
}
bool Actor::inWater(Tilemap* tilemap) {
    int i = static_cast<int>(this->pos.position.y) / 32;
    int j = static_cast<int>(this->pos.position.x) / 32;

    return tilemap->getTileChar(i, j) == 'W' || tilemap->getTileChar(i + 1, j) == 'W' || tilemap->getTileChar(i, j + 1) == 'W';
}
bool Actor::completelyInWater(Tilemap* tilemap) {
    int i = static_cast<int>(this->pos.position.y) / 32;
    int j = static_cast<int>(this->pos.position.x) / 32;

    return tilemap->getTileChar(i, j) == 'W';
}
bool Actor::submersedInWater(Tilemap* tilemap) {
    int i = static_cast<int>(this->pos.position.y) / 32;
    int j = static_cast<int>(this->pos.position.x) / 32;

    return tilemap->getTileChar(i, j) == 'W' && tilemap->getTileChar(i - 1, j) == 'W';
}
void Actor::jump(Tilemap* tilemap) {
    velocity.y = lift;
}
void Actor::jump(bool little) {
    velocity.y = lift * 0.3;
}
void Actor::add_gravity() {
    velocity.y += 1;
    pos.position.y += velocity.y;
}
void Actor::add_water_resistence_vertical(Tilemap* tilemap) {
    if (inWater(tilemap)) {
        if (velocity.y < 0) {
            velocity.y = velocity.y * 0.95;  // UP
        } else {
            velocity.y = velocity.y * 0.1;  // DOWN
        }
    }
}
void Actor::add_water_resistence_horizontal(Tilemap* tilemap) {
    if (inWater(tilemap)) {
        velocity.x = velocity.x * 0.5;
    }
}
void Actor::set_position(float left, float top) {
    pos.position.x = left;
    pos.position.y = top;
    start_pos.position.x = left;
    start_pos.position.y = top;
}
void Actor::reset_position() {
    this->pos = sf::FloatRect({start_pos.position.x, start_pos.position.y}, {32.f, 32.f});
}
void Actor::update(Tilemap* tilemap, Sounds* sounds) {
    updates++;
    if (updates > 99999) updates = 0;

    if (this->jetPack) {
        this->updateFly(tilemap, sounds);
    } else {
        if (sounds->jetpack_sound.getStatus() == sf::SoundSource::Status::Playing) {
            sounds->jetpack_sound.pause();
        }
        this->updateWalk(tilemap, sounds);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) || sf::Joystick::isButtonPressed(0, 1)) {
        if (space_released) {
            space_released = false;
            if (this->jetPack) {
                this->jetPack = false;
            } else if (this->jetPackFuel > 0) {
                this->jetPack = true;
            }
        }
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl)) {
        if (lcontroll_released) {
            shot(sounds);
            lcontroll_released = false;
        }
    } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Numpad0)) {
        if (zerokey_released) {
            shot(sounds);
            zerokey_released = false;
        }
    }
    update_bullets(tilemap, sounds);
}
void Actor::updateWalk(Tilemap* tilemap, Sounds* sounds) {
    // ---------------- Y ----------------

    if (sf::Joystick::isButtonPressed(0, 2)) {
    }

    /*
     *  [Letter My_control]
     *
     *      [X1]
     *  []        []
     *      [Z3]
     */

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) || sf::Joystick::isButtonPressed(0, 3)) {
        if (up_released) {
            if (on_ground) {
                if (sounds->jump_sound.getStatus() == sf::SoundSource::Status::Stopped) {
                    sounds->jump_sound.play();
                }
                jump(tilemap);
                up_released = false;
            }
        }
    } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z)) {
        if (z_released) {
            if (on_ground) {
                if (sounds->jump_sound.getStatus() == sf::SoundSource::Status::Stopped) {
                    sounds->jump_sound.play();
                }
                jump(tilemap);
                z_released = false;
            }
        }
    }

    // if (!on_ground || std::abs(velocity.y) > 0.001f) {
    add_gravity();
    add_water_resistence_vertical(tilemap);
    // }
    collision_y(tilemap, sounds);

    // ---------------- X ----------------

    float controll_x = sf::Joystick::getAxisPosition(0, sf::Joystick::Axis::X);  // -100 to 100
    if (std::abs(controll_x) < 15.f) controll_x = 0.f;

    if (controll_x != 0) {
        velocity.x = (controll_x / 100) * 5;
        if (controll_x > 0) {
            direction_x = 1;
        } else if (controll_x < 0) {
            direction_x = -1;
        }
    } else {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            velocity.x += 1;
            direction_x = 1;
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            velocity.x -= 1;
            direction_x = -1;
        } else {
            velocity.x = 0;
        }
    }
    if (velocity.x > 5) velocity.x = 5;
    if (velocity.x < -5) velocity.x = -5;

    pos.position.x += velocity.x;

    collision_x(tilemap, sounds);

    // -----------------------------------

    collision_other(tilemap, sounds);

    collision_portal(tilemap, sounds);
}
void Actor::updateFly(Tilemap* tilemap, Sounds* sounds) {
    if (this->jetPackFuel > 0) {
        this->jetPackFuel -= this->jetPackConsume;
        if (sounds->jetpack_sound.getStatus() == sf::SoundSource::Status::Stopped ||
            sounds->jetpack_sound.getStatus() == sf::SoundSource::Status::Paused) {
            sounds->jetpack_sound.play();
        }
    }
    if (this->jetPackFuel <= 0) {
        this->jetPack = false;
        this->jetPackFuel = 0;
    }

    // ---------------- Y ----------------
    float controll_y = sf::Joystick::getAxisPosition(0, sf::Joystick::Axis::Y);  // -100 to 100

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) || controll_y < 0) {
        velocity.y = -5;
    } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) || controll_y > 0) {
        velocity.y = 5;
    } else {
        velocity.y = 0;
    }

    pos.position.y += velocity.y;
    collision_y(tilemap, sounds);

    // ---------------- X ----------------

    float controll_x = sf::Joystick::getAxisPosition(0, sf::Joystick::Axis::X);  // -100 to 100
    if (std::abs(controll_x) < 15.f) controll_x = 0.f;

    if (controll_x != 0) {
        velocity.x = (controll_x / 100) * 5;
        if (controll_x > 0) {
            direction_x = 1;
        } else if (controll_x < 0) {
            direction_x = -1;
        }
    } else {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            velocity.x += 1;
            direction_x = 1;
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            velocity.x -= 1;
            direction_x = -1;
        } else {
            velocity.x = 0;
        }
    }
    if (velocity.x > 5) velocity.x = 5;
    if (velocity.x < -5) velocity.x = -5;

    pos.position.x += velocity.x;

    collision_x(tilemap, sounds);

    // -----------------------------------

    collision_other(tilemap, sounds);

    collision_portal(tilemap, sounds);
}
void Actor::collision_y(Tilemap* tilemap, Sounds* sounds) {
    on_ground = false;

    for (int i = pos.position.y / 32; i <= (pos.position.y + pos.size.y) / 32; i++) {
        for (int j = pos.position.x / 32; j < (pos.position.x + pos.size.x) / 32; j++) {
            if (is_block(tilemap->getTileChar(i, j))) {
                if (velocity.y > 0) {
                    on_collide("ground", i, j, tilemap, sounds);
                    pos.position.y = i * 32 - pos.size.y;
                    on_ground = true;
                } else if (velocity.y < 0) {
                    on_collide("top", i, j, tilemap, sounds);
                    pos.position.y = i * 32 + 32;
                } else if (std::abs((pos.position.y + pos.size.y) - (i * 32)) <= 0.001f) {
                    on_ground = true;
                }
                velocity.y = 0;
                break;
            }
        }
    }

    sf::FloatRect pos1 = sf::FloatRect({pos.position.x, pos.position.y + 1}, {pos.size.x, pos.size.y});
    for (auto& plataform : tilemap->plataforms) {
        if (plataform->pos.findIntersection(pos1).has_value()) {
            if (velocity.y > 0) {
                pos.position.y = plataform->pos.position.y - pos.size.y;
                pos.position.x += plataform->velocity.x;
                on_ground = true;
            } else if (velocity.y < 0) {
                pos.position.y = plataform->pos.position.y + plataform->pos.size.y;
            }
            velocity.y = 0;
            break;
        }
    }
}
void Actor::collision_x(Tilemap* tilemap, Sounds* sounds) {
    for (int i = pos.position.y / 32; i < (pos.position.y + pos.size.y) / 32; i++) {
        for (int j = pos.position.x / 32; j <= (pos.position.x + pos.size.x) / 32; j++) {
            if (is_block(tilemap->getTileChar(i, j))) {
                if (velocity.x < 0) {
                    on_collide("left", i, j, tilemap, sounds);
                    const int j2 = ((int)pos.position.x / 32) + 1;
                    if (!is_block(tilemap->map[i][j2])) {
                        pos.position.x = j * 32 + 32;
                    }
                }
                if (velocity.x > 0) {
                    on_collide("right", i, j, tilemap, sounds);
                    pos.position.x = j * 32 - pos.size.x;
                }
            }
        }
    }

    for (auto& plataform : tilemap->plataforms) {
        if (plataform->pos.findIntersection(pos).has_value()) {
            if (velocity.x > 0) {
                pos.position.x = plataform->pos.position.x - pos.size.x;
            } else if (velocity.x < 0) {
                pos.position.x = plataform->pos.position.x + plataform->pos.size.y;
            }
            velocity.x = 0;
            break;
        }
    }
}

void Actor::collision_other(Tilemap* tilemap, Sounds* sounds) {
    for (int i = pos.position.y / 32; i < (pos.position.y + pos.size.y) / 32; i++) {
        for (int j = pos.position.x / 32; j < (pos.position.x + pos.size.x) / 32; j++) {
            on_collide_other(i, j, tilemap, sounds);
        }
    }
}
void Actor::draw(sf::RenderWindow* w) {
    const int spriteWidth = static_cast<int>(pos.size.x);
    const int spriteHeight = static_cast<int>(pos.size.y);

    if (this->jetPack) {
        actorJetpack.anime(sf::IntRect({Tools::getStartSprite(actorJetpack.getFrame(), direction_x) * spriteWidth, 0}, {direction_x * spriteWidth, spriteHeight}), direction_x);
        actorJetpack.draw(pos.position.x, pos.position.y, w);
        this->drawJetpackTime(w);
    } else {
        if (on_ground) {
            if (velocity.x == 0) {
                actorIdle.anime(sf::IntRect({Tools::getStartSprite(0, direction_x) * spriteWidth, 0}, {direction_x * spriteWidth, spriteHeight}), direction_x);
                actorIdle.draw(pos.position.x, pos.position.y, w);

            } else {
                actorRun.anime(sf::IntRect({Tools::getStartSprite((int)pos.position.x % actorRun.q_frame, direction_x) * spriteWidth, 0}, {direction_x * spriteWidth, spriteHeight}), direction_x);
                actorRun.draw(pos.position.x, pos.position.y, w);
            }
        } else {
            actorJump.anime(sf::IntRect({Tools::getStartSprite(0, direction_x) * spriteWidth, 0}, {direction_x * spriteWidth, spriteHeight}), direction_x);
            actorJump.draw(pos.position.x, pos.position.y, w);
        }
    }

    if (0) {
        sf::RectangleShape rectangle;
        rectangle.setSize(sf::Vector2f(pos.size.x, pos.size.y));
        rectangle.setFillColor(sf::Color(0, 0, 0, 0));
        rectangle.setOutlineColor(sf::Color::Red);
        rectangle.setOutlineThickness(2.f);
        rectangle.setPosition({pos.position.x, pos.position.y});
        w->draw(rectangle);
    }

    this->draw_bullets(w);
}
void Actor::play_sound_pop(Sounds* sounds) {
    if (sounds->pop_sound0.getStatus() == sf::SoundSource::Status::Stopped) {
        sounds->pop_sound0.play();
    } else if (sounds->pop_sound1.getStatus() == sf::SoundSource::Status::Stopped) {
        sounds->pop_sound1.play();
    } else if (sounds->pop_sound2.getStatus() == sf::SoundSource::Status::Stopped) {
        sounds->pop_sound2.play();
    } else if (sounds->pop_sound3.getStatus() == sf::SoundSource::Status::Stopped) {
        sounds->pop_sound3.play();
    } else if (sounds->pop_sound4.getStatus() == sf::SoundSource::Status::Stopped) {
        sounds->pop_sound4.play();
    } else if (sounds->pop_sound5.getStatus() == sf::SoundSource::Status::Stopped) {
        sounds->pop_sound5.play();
    } else if (sounds->pop_sound6.getStatus() == sf::SoundSource::Status::Stopped) {
        sounds->pop_sound6.play();
    } else if (sounds->pop_sound7.getStatus() == sf::SoundSource::Status::Stopped) {
        sounds->pop_sound7.play();
    } else if (sounds->pop_sound8.getStatus() == sf::SoundSource::Status::Stopped) {
        sounds->pop_sound8.play();
    } else if (sounds->pop_sound9.getStatus() == sf::SoundSource::Status::Stopped) {
        sounds->pop_sound9.play();
    }
}
void Actor::on_collide(std::string where, int i, int j, Tilemap* tilemap, Sounds* sounds) {
}
void Actor::on_collide_other(int i, int j, Tilemap* tilemap, Sounds* sounds) {
}

void Actor::collision_portal(Tilemap* tilemap, Sounds* sounds) {
    auto posMap = getCoord(tilemap, pos.size.y / 2, pos.size.x / 2);

    if (onPortal) {
        if (!tilemap->isPortal(posMap.i, posMap.j)) {
            onPortal = false;
        }
    } else {
        if (tilemap->isPortal(posMap.i, posMap.j)) {
            onPortal = true;
            const auto point = tilemap->getMapOppositPortal(posMap.i, posMap.j);

            if (point.found) {
                this->pos.position.y = point.i * this->pos.size.y;
                this->pos.position.x = point.j * this->pos.size.x;
                this->velocity.y = this->velocity.y * -1;
            }
        }
    }
}
void Actor::die(Tilemap* tilemap, Sounds* sounds) {
}

bool Actor::is_block(char el) {
    return el == 'A' || el == 'B' || el == 'C' || el == 'D' || el == 'E' || el == 'F' || el == 'b' || el == 'R' || el == 'X' || el == 'G' || el == 'n' || el == 'w';
}
bool Actor::is_alive() {
    return state == States::Normal;
}
void Actor::drawJetpackTime(sf::RenderWindow* w) {
    float xLeft = pos.position.x + pos.size.x;
    float barTotal = this->jetPackCapacity * 0.1;
    float barFuel = this->jetPackFuel * 0.1;

    if (direction_x > 0)
        xLeft = pos.position.x - barTotal;

    sf::RectangleShape border(sf::Vector2f(pos.position.x, pos.position.y));
    border.setFillColor(sf::Color(255, 0, 0, 255));
    border.setPosition({xLeft, pos.position.y + barTotal});
    border.setSize(sf::Vector2f(10, 3));
    w->draw(border);

    sf::RectangleShape rectangle(sf::Vector2f(pos.position.x, pos.position.y));
    rectangle.setFillColor(sf::Color(255, 255, 255, 255));
    rectangle.setPosition({xLeft, pos.position.y + barTotal});
    rectangle.setSize(sf::Vector2f(barFuel, 3));
    w->draw(rectangle);
}
void Actor::shot(Sounds* sounds) {
    if (this->is_alive()) {
        auto bullet = new BulletGun();
        bullet->pos.position.y = this->pos.position.y + (this->pos.size.y / 4);
        if (this->direction_x > 0) {
            bullet->pos.position.x = this->pos.position.x + this->pos.size.x - (bullet->bulletGun.sprite.getLocalBounds().size.x);
        } else {
            bullet->pos.position.x = this->pos.position.x;
        }
        bullet->pos.size.x = bullet->bulletGun.sprite.getLocalBounds().size.x;
        bullet->pos.size.y = bullet->bulletGun.sprite.getLocalBounds().size.y;
        bullet->bulletGun.direction_x = this->direction_x;
        this->bulletguns.push_back(bullet);
    }
}
void Actor::draw_bullets(sf::RenderWindow* w) {
    for (auto& bullet : this->bulletguns) {
        bullet->draw(w);
    }
}
void Actor::update_bullets(Tilemap* tilemap, Sounds* sounds) {
    int index = 0;
    bool found = false;
    for (auto& bullet : this->bulletguns) {
        bullet->update(tilemap, sounds);
        if (bullet->collided) {
            found = true;
            break;
        }
        index++;
    }
    if (found) {
        this->bulletguns.erase(this->bulletguns.begin() + index);
    }
}
