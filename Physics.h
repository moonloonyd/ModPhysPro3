#pragma once

#include <SFML/System/Vector2.hpp>
#include <string>
#include <vector>

const float DT60 = 1.0f / 60.0f;    // шаг обычных объектов
const float DT240 = 1.0f / 240.0f;  // шаг быстрых объектов

// подвижное
struct Body {
  sf::Vector2f pos;
  sf::Vector2f vel;
  float r = 10.f;                 // радиус
  float e = 0.4f;                 // упругость от 0 до 1
  float mass() { return r * r; }  // масса
};

// аксис алайнд баундинг бокс прямоуг
struct StaticBox {
  float x, y, w, h;
};

class World {
 public:
  std::vector<StaticBox> statics;  // неподвижные
  std::vector<Body> normal;        // обычные 60 Гц
  std::vector<Body> fast;          // быстрые 240 Гц или 60 Гц

  bool useCCD = false;    // true = CCD, false = дискретная
  bool fastAt240 = true;  // true = снаряды на 240 Гц, false = на 60 Гц
  int shots = 0;

  void build();  // создание сцены
  void fire();
  int stepFrame();  // сколько шагов 240Гц пришлось на кадр, то есть либо 4 при
                    // fastAt240, либо 0 в остальном
  double checksum();        // сумма состояния для проверки детерминированности
  double avgSpeedNormal();  // средняя скорость обычных объектов

 private:
     //шаги
  void stepNormal(float dt);
  void stepFast(float dt);
  void move(Body& b, float dt);  // перемещение дискретное или CCD
};

//эксперимент
struct TunnelResult {
  bool tunneled;    // пролетел ли снаряд сквозь стенку
  float maxX;       // максимальная координата x снаряда
  double usPerRun;  // время симуляции 1 секунды, микросекунды
};
TunnelResult runTunnelTest(bool ccd, bool hz240, int repeats);
std::string runFullComparison();
