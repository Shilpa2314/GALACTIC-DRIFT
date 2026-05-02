#ifndef DECORATIONFIELD_H
#define DECORATIONFIELD_H

#include <vector>

class DecorationField {
public:
    DecorationField(int width, int height, int planetCount);

    void update();
    void draw();

private:
    struct Planet {
        float x, y;
        float vx, vy;      // fixed velocity for life of planet
        int radius;
        int color;
        int type;          // 0=solid, 1=dual, 2=gas, 3=ringed
        bool isGiant;
        bool isSidePlanet; // true = spawned in side bands, false = rare middle
        bool hasMoon;
        float moonAngle;
        float moonSpeed;
        int moonRadius;
    };

    int width;
    int height;
    int planetCount;

    std::vector<Planet> planets;

    float stripePhase;     // global phase for axis stripes animation

    void spawnPlanet(bool giant = false);
    void respawnPlanet(Planet& p, bool giant);
    void initPlanetKinematics(Planet& p, bool giant);
};

#endif
