#include <SFML/Graphics.hpp>
#include <SFML/Window/Window.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <optional>
#include <conio.h>
#include <windows.h>
#include <ctime>
const float TILE_SIZE = 32;

char key = 's';
int dX,dY;
bool ys = false;
int posX=5;
int posY=5;
sf::Vector2i food;
sf::Vector2i dir = {1,0};
std::vector<sf::Vector2i> ular = {{5,5},{5,6},{5,7}};
sf::Vector2i ularEn;
char inputtt(){
  if(_kbhit()){
    key = _getch();
    return key;
  }
  return key;
}
void move(char key){
  switch (key)
  {
   case 'w':dX=-32;dY=0;break;
   case 'a':dX=-32;dY=0;break;
   case 's':dX=0;dY=+32;break;
   case 'd':dX=32;dY=0;break;
  default:
    dX=0;
    dY=0;
    break;
  }
}
int main(){
  srand(time(NULL));
  food.x=rand()%10;
  food.y=rand()%10;
  /*
  for (int i=0; i<length; i++){
    ular.push_back({posX,posY+i});
  }
  */
  sf::RenderWindow window({sf::VideoMode({320,320}), "Ular"});
  sf::CircleShape makan({16});
  makan.setFillColor(sf::Color::Red);

  sf::RectangleShape rect({32,32});
  rect.setFillColor(sf::Color::Blue);
  rect.setPosition({160,160});

  sf::RectangleShape grid({32,32});
  grid.setFillColor(sf::Color::Transparent);
  grid.setOutlineThickness(1);
  grid.setOutlineColor(sf::Color(50,50,50));
  
  sf::Clock clock;
  while(window.isOpen()){
    while(auto event = window.pollEvent()){
      if(event->is<sf::Event::Closed>()){
        window.close();
      }
      if(event->is<sf::Event::KeyPressed>()){
        if(event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::W){if(dir!=sf::Vector2i(0,1)){dir={0,-1};};}
        else if(event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::A){if(dir!=sf::Vector2i(1,0)){dir={-1,0};};}
        else if(event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::S){if(dir!=sf::Vector2i(0,-1)){dir={0,1};};}
        else if(event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::D){if(dir!=sf::Vector2i(-1,0)){dir={1,0};};}
      }
    
  
  }
  window.clear();
  
  if(clock.getElapsedTime().asSeconds() > 0.2f){
      ularEn = ular.back();
      sf::Vector2i newHead = ular[0] + dir;

      ular.insert(ular.begin(),newHead);
      ular.pop_back();
      
      clock.restart();
  }
  for (auto &segment : ular){
        rect.setPosition({(segment.x * TILE_SIZE), ((segment.y * TILE_SIZE))});
        window.draw(rect);
  }
  for(int i=1; i<ular.size(); i++){
    if(ular[0] == ular[i]){
        window.close();
      }
  }
  if(ular[0].x < 0 || ular[0].x >= 10 ||
      ular[0].y < 0 || ular[0].y >= 10){
    window.close();
  }
  bool valid = false;
  if((ular[0].x)*TILE_SIZE == food.x*TILE_SIZE && (ular[0].y)*TILE_SIZE == food.y*TILE_SIZE){
    ular.push_back(ularEn);
    
    
    while(!valid){
      food.x=rand()%10;
      food.y=rand()%10;
      valid = true;
      for(auto &s : ular){
        if(s == food){
          valid = false;
        }
      }
    }
    
  }
  for(float x=0; x<10; x++)
for(float y=0; y<10; y++)
{
    grid.setPosition({x*32,y*32});
    window.draw(grid);
}
  makan.setPosition({food.x*TILE_SIZE,food.y*TILE_SIZE});
  window.draw(makan);
  window.display();
  
}
return 0;
}