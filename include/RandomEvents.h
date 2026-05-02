#ifndef RANDOMEVENTS_H
#define RANDOMEVENTS_H

#include <vector>
#include <graphics.h>

class RandomEvents {
private:

    // --------------------------------------
    // Comets (Regular + Big Comet Support)
    // --------------------------------------
    struct Comet {
        float x, y;
        float vx, vy;
        int life;
        int radius;
    };

    // --------------------------------------
    // Starburst Event
    // --------------------------------------
    struct Starburst {
        float x, y;
        int life;
    };

    // --------------------------------------
    // Giant Pulsing Star (Event A)
    // --------------------------------------
    struct GiantPulse {
        float x, y;
        int life;
        int maxRadius;
    };

    // --------------------------------------
    // Quick Meteor Flash (Event B)
    // --------------------------------------
    struct MeteorFlash {
        float x1, y1;
        float x2, y2;
        int life;
    };

    // --------------------------------------
    // Binary Star Rotation (Event D)
    // --------------------------------------
    struct BinaryStar {
        float cx, cy;
        float angle;
        int life;
        int radius;
    };

    // --------------------------------------
    // Parallel Comet Pair (Event F)
    // --------------------------------------
    struct ParallelComet {
        float x1, y1;
        float x2, y2;
        float vx, vy;
        int radius1;
        int radius2;
        int life;
    };

    // --------------------------------------
    // Supernova Pop (Event G)
    // --------------------------------------
    struct Supernova {
        float x, y;
        int life;
        int maxRadius;
    };

    // --------------------------------------
    // Containers
    // --------------------------------------
    std::vector<Comet> comets;
    std::vector<Starburst> starbursts;
    std::vector<GiantPulse> pulses;
    std::vector<MeteorFlash> flashes;
    std::vector<BinaryStar> binaries;
    std::vector<ParallelComet> pcomets;
    std::vector<Supernova> supernovas;

    // --------------------------------------
    // Timers
    // --------------------------------------
    int cometTimer;
    int starburstTimer;
    int pulseTimer;
    int flashTimer;
    int binaryTimer;
    int parallelCometTimer;
    int supernovaTimer;

    // --------------------------------------
    // FREQUENCY CONTROL (Easy tuning)
    // --------------------------------------
    int cometFreqMin, cometFreqMax;
    int starburstFreqMin, starburstFreqMax;
    int pulseFreqMin, pulseFreqMax;
    int flashFreqMin, flashFreqMax;
    int binaryFreqMin, binaryFreqMax;
    int parallelCometFreqMin, parallelCometFreqMax;
    int supernovaFreqMin, supernovaFreqMax;

private:
    // Spawn functions
    void spawnComet(int width, int height);
    void spawnStarburst(int width, int height);
    void spawnPulse(int width, int height);
    void spawnFlash(int width, int height);
    void spawnBinary(int width, int height);
    void spawnParallelComet(int width, int height);
    void spawnSupernova(int width, int height);

public:
    RandomEvents();

    void update(int width, int height);
    void draw() const;
};

#endif
