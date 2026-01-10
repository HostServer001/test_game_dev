#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <vector>
#include <iostream>
#include <memory>
using namespace std;

bool ctrlPressed = false;
bool ctrl_up_Pressed = false;
bool ctrl_down_Pressed = false;
double HARD_LIMIT_p = 9.0;
double HARD_LIMIT_m = -9.0;


class TestObject{
    private:
        unique_ptr<sf::RectangleShape> shape;
    public:
        TestObject(sf::Vector2f position, sf::Vector2f size){
            shape = make_unique<sf::RectangleShape>(sf::Vector2f(size.x,size.y));
            shape->setPosition(position);
            shape->setSize(size);
            curr_x = position.x;
            curr_y = position.y;
            vel_x = 0;
            vel_y = 0;
        }
        
        double vel_x;
        double vel_y;
        double curr_x;
        double curr_y;

        void render(sf::RenderWindow& window){
            window.draw(*shape);
        }
        void move(sf::RenderWindow& window,sf::Vector2f position){
            (*shape).setPosition(position);
            render(window);
        }
};


// WhatHappend is KeyPrssed or KeyReleased only
bool no_name(sf::Keyboard::Scancode key_pressed,const optional<sf::Event> event){
    if (const auto* key = event->getIf<sf::Event::KeyPressed>()){
        if (ctrlPressed){
            if (key->scancode == key_pressed){
                return true;
            }
        }
    }
    return false;
}

void updateMovement(double speed,TestObject* obj,sf::RenderWindow& window){
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)){
          if (obj->vel_x-speed > HARD_LIMIT_m){
              obj->vel_x -= speed;
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)){
          if (obj->vel_x+speed < HARD_LIMIT_p){
              obj->vel_x += speed;
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)){
            if (obj->vel_y-speed > HARD_LIMIT_m){
              obj->vel_y -= speed;
            }
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)){
          if (obj->vel_y+speed < HARD_LIMIT_p){
              obj->vel_y += speed;
            }
        }
        
        if (obj->curr_x > static_cast<double>(window.getSize().x) || obj->curr_x < 0){
           if (obj->curr_x < 0){
              obj->curr_x = static_cast<double>(window.getSize().x);
           }
           else{
           obj->curr_x = 0;
           }
        }
        
        if (obj->curr_y > static_cast<double>(window.getSize().y) || obj->curr_y < 0){
           if (obj->curr_y < 0){
             obj-> curr_y = static_cast<double>(window.getSize().y);
           }
           else{
           obj->curr_y = 0;
           }
        }
        obj->curr_x += obj->vel_x;
        obj->curr_y += obj->vel_y;
        (*obj).move(window,sf::Vector2f(obj->curr_x,obj->curr_y));
}


int main(){
    vector<sf::VideoMode> modes = sf::VideoMode::getFullscreenModes();
    auto screen = modes[0];
    unsigned int win_w = screen.size.x , win_h = screen.size.y;
    

    auto window = sf::RenderWindow(sf::VideoMode({win_w,win_h}), "Test Project"); //initializing window
    window.setFramerateLimit(60); //setting framerate

    const auto texture = sf::Texture("assets/lol.png");
    sf::Sprite sprite(texture);

    double init_x = 50, init_y = 50;
    TestObject gameObject(sf::Vector2f(init_x, init_y), sf::Vector2f(25, 25));

    double speed = 0.35;
    while (window.isOpen()){
        while (const std::optional event = window.pollEvent()){
            if (event->is<sf::Event::Closed>()){
                window.close();
            }
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()){
                if (key->scancode == sf::Keyboard::Scancode::LControl ||
                    key->scancode == sf::Keyboard::Scancode::RControl){
                    ctrlPressed = true;
                }
            } 
            if (const auto* key = event->getIf<sf::Event::KeyReleased>()){
                if (key->scancode == sf::Keyboard::Scancode::LControl ||
                    key->scancode == sf::Keyboard::Scancode::RControl){
                    ctrlPressed = false;
                }
            }
            ctrl_up_Pressed = no_name(sf::Keyboard::Scancode::Up,event);
            ctrl_down_Pressed = no_name(sf::Keyboard::Scancode::Down,event);
            
            if (ctrl_up_Pressed){
                speed += 0.1;
                cout << "Current speed: " << speed << endl;
            }
            if (ctrl_down_Pressed){
                if (speed-0.1 >= 0){
                  speed -= 0.1;
                  cout << "Current speed: " << speed << endl;
                }
            }
        }

        window.clear();
        updateMovement(speed,&gameObject,window);
        gameObject.render(window);
        window.display();

    }
}
