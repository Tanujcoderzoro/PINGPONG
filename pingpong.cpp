#include<SFML/Graphics.hpp>
#include<iostream>
#include<bits/stdc++.h>
#include<SFML/Audio.hpp>
#include<cmath>
int main()
{
    sf::RenderWindow window (sf::VideoMode({800,600}),"PINGPONG");
    window.setFramerateLimit(60);
    unsigned int SCORE1=0;
    unsigned int SCORE2=0;
    unsigned int score=0;
    sf::Texture tex;
    if(!tex.loadFromFile("court.png"))
    {
        return -1;
    }
    sf::Sprite spr(tex);

    sf::Font font;
    if(!font.openFromFile("Roboto_Condensed-Bold.ttf"))
    {
      return -1;
    }
    sf::Text text(font);
     text.setString("PLAYER 1:"+std::to_string(SCORE1));
    text.setPosition({200,15});

     sf::SoundBuffer buffer;
     if(!buffer.loadFromFile("c:\\Users\\Acer\\Downloads\\mixkit-game-ball-tap-2073.wav"))
     {
        return -1;
     }
     sf::Sound sound(buffer);

    sf::Text text1(font);
    
    text1.setString("PLAYER 2:"+std::to_string(SCORE2));
    text1.setPosition({500,15});

    
sf::CircleShape circle(20);
circle.setOrigin({20,20});
circle.setFillColor(sf::Color::Yellow);
circle.setPosition({400,300});
sf::Vector2f vel={6.0f,2.0f};
sf::RectangleShape rect1({30,200});

rect1.setPosition({0,0});
rect1.setFillColor(sf::Color(255,140,0));

sf::RectangleShape rect2({30,200});

rect2.setPosition({770,0});
rect2.setFillColor(sf::Color(0,220,225));
 bool paused;

while(window.isOpen())
{
    while(const std::optional event=window.pollEvent())
    {
     if(event->is<sf::Event::Closed>())
     {
        window.close();
     }
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P))
    {
         paused=true;
    }
    if(paused){
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))rect1.move({0,-5});
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))rect1.move({0,5});
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))rect2.move({0,-5});
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))rect2.move({0,5});

    if(rect1.getPosition().y<=0) rect1.setPosition({0,0});
    if(rect1.getPosition().y+200>600)rect1.setPosition({0,400});
    if(rect2.getPosition().y<=0)rect2.setPosition({770,0});
    if(rect2.getPosition().y+200>=600)rect2.setPosition({770,400});

    if(circle.getPosition().y-20<=0 || circle.getPosition().y+20>=600)
    {
        
        vel.y=-vel.y;
    }
    if(circle.getPosition().x-20<=0)
    {
       SCORE1++;
       score++;
       text.setString("PLAYER 1:"+std::to_string(SCORE1));
       circle.setPosition({400,300});
       vel.x=6.0f;
       vel.y=2.0f;
    }
    if(circle.getPosition().x+20>=800)
    {
       SCORE2++;
       text1.setString("PLAYER 2:"+std::to_string(SCORE2));
       score++;
       circle.setPosition({400,300});
        vel.x=-6.0f;
       vel.y=-2.0f;
    }
    if(circle.getGlobalBounds().findIntersection(rect1.getGlobalBounds()))
    {
        if(vel.x<0)vel.x=-vel.x+0.5f;
        sound.play();
    }
      if(circle.getGlobalBounds().findIntersection(rect2.getGlobalBounds()))
    {
        if(vel.x>0)vel.x=-vel.x-0.5f;
        sound.play();
    }
    if(score==5 )
    {
        window.close();
    }
    circle.move({vel.x,vel.y});

    window.clear();
    window.draw(spr);
    window.draw(circle);
    window.draw(text);
    window.draw(text1);
    window.draw(rect1);
    window.draw(rect2);
    window.display();
}


}
return 0;

}