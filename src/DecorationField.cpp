#include "DecorationField.h"
#include <graphics.h>
#include <cstdlib>
#include <cmath>

DecorationField::DecorationField(int w, int h, int count)
    : width(w), height(h), planetCount(count), stripePhase(0.0f)
{
    planets.reserve(planetCount);

    // Spawn exactly planetCount planets, some rare giants
    for (int i = 0; i < planetCount; ++i) {
        bool giant = (rand() % 30 == 0); // ~3.33% chance to be giant
        spawnPlanet(giant);
    }
}

void DecorationField::spawnPlanet(bool giant) {
    Planet p;

    p.isGiant = giant;
    p.radius = giant ? (100 + rand() % 60)   // 100–160 px
                     : (20 + rand() % 40);  // 20–60 px

    // Color palette
    int palette[] = {
        LIGHTBLUE, LIGHTCYAN, CYAN,
        LIGHTGREEN, GREEN,
        LIGHTRED, RED,
        MAGENTA, LIGHTMAGENTA,
        YELLOW, BROWN, LIGHTGRAY, DARKGRAY
    };
    int paletteSize = sizeof(palette) / sizeof(int);
    p.color = palette[rand() % paletteSize];

    // Visual style 0..3
    p.type = rand() % 4;

    // Position: mostly side bands, rarely middle traveler
    bool rareMiddle = (!giant && (rand() % 100 < 10)); // 10% middle
    if (giant) rareMiddle = true; // giants are more dramatic in middle

    p.isSidePlanet = !rareMiddle;

    if (!rareMiddle) {
        // Side bands: x in [0,100] or [width-100,width]
        bool leftSide = (rand() % 2 == 0);
        if (leftSide) {
            p.x = 20 + rand() % 80;               // [20,100]
        } else {
            p.x = width - 100 + rand() % 80;      // [width-100, width-20]
        }
    } else {
        // Middle traveler
        if (width > 200)
            p.x = 100 + rand() % (width - 200);
        else
            p.x = rand() % width;
    }

    // Vertical distribution
    p.y = rand() % height;

    // Initialize velocity and moon
    initPlanetKinematics(p, giant);

    planets.push_back(p);
}

void DecorationField::respawnPlanet(Planet& p, bool giant) {
    p.isGiant = giant;
    p.radius = giant ? (100 + rand() % 60) : (20 + rand() % 40);

    // Same spawn logic: mostly side, rarely middle; giants = middle
    bool rareMiddle = (!giant && (rand() % 100 < 10));
    if (giant) rareMiddle = true;

    p.isSidePlanet = !rareMiddle;

    if (!rareMiddle) {
        bool leftSide = (rand() % 2 == 0);
        if (leftSide) {
            p.x = 20 + rand() % 80;
        } else {
            p.x = width - 100 + rand() % 80;
        }
    } else {
        if (width > 200)
            p.x = 100 + rand() % (width - 200);
        else
            p.x = rand() % width;
    }

    p.y = rand() % height;

    int palette[] = {
        LIGHTBLUE, LIGHTCYAN, CYAN,
        LIGHTGREEN, GREEN,
        LIGHTRED, RED,
        MAGENTA, LIGHTMAGENTA,
        YELLOW, BROWN, LIGHTGRAY, DARKGRAY
    };
    int paletteSize = sizeof(palette) / sizeof(int);
    p.color = palette[rand() % paletteSize];
    p.type = rand() % 4;

    initPlanetKinematics(p, giant);
}

void DecorationField::initPlanetKinematics(Planet& p, bool giant) {
    // Movement style chosen once and kept until planet leaves screen.

    // Base speed: depends on radius (depth parallax)
    float baseSpeed = 0.15f + p.radius * 0.002f; // bigger planets a bit faster

    if (p.isSidePlanet) {
        // Side planets: mostly vertical drift, slight variation; keep near sides
        p.vx = 0.0f;
        // Up or down
        float dir = (rand() % 2 == 0) ? 1.0f : -1.0f;
        p.vy = dir * baseSpeed;
    } else {
        // Middle travelers: gentle diagonal movement
        float angle = (rand() % 360) * 0.017453f; // degrees to radians
        float speed = baseSpeed * 0.7f;
        p.vx = cos(angle) * speed;
        p.vy = sin(angle) * speed;
    }

    // Moon parameters (random)
    p.hasMoon = (!giant && (rand() % 100 < 25)); // ~25% chance, giants no moon
    if (p.hasMoon) {
        p.moonRadius = std::max(3, p.radius / 5);
        p.moonAngle = (rand() % 360) * 0.017453f;
        p.moonSpeed = 0.005f + (rand() % 5) * 0.002f; // slow orbit
    } else {
        p.moonRadius = 0;
        p.moonAngle = 0.0f;
        p.moonSpeed = 0.0f;
    }
}

void DecorationField::update() {
    stripePhase += 0.01f; // global slow animation for stripes

    for (auto& p : planets) {
        // Move
        p.x += p.vx;
        p.y += p.vy;

        // Moon orbit update
        if (p.hasMoon) {
            p.moonAngle += p.moonSpeed;
            if (p.moonAngle > 6.28318f) p.moonAngle -= 6.28318f;
        }

        // If off-screen with some margin, respawn
        if (p.x < -p.radius * 3 ||
            p.x > width + p.radius * 3 ||
            p.y < -p.radius * 3 ||
            p.y > height + p.radius * 3)
        {
            // Small chance to respawn as giant, otherwise normal
            bool spawnGiant = (rand() % 300 == 0); // ~0.33% per respawn
            respawnPlanet(p, spawnGiant);
        }
    }
}

void DecorationField::draw() {
    for (const auto& p : planets) {
        int px = (int)p.x;
        int py = (int)p.y;

        // ------------- Draw planet body by type ------------- 

        // TYPE 0: Solid
        if (p.type == 0) {
            setcolor(p.color);
            setfillstyle(SOLID_FILL, p.color);
            fillellipse(px, py, p.radius, p.radius);
        }
        // TYPE 1: Dual-shade
        else if (p.type == 1) {
            int inner = p.color + 1;
            if (inner > WHITE) inner = p.color - 1;

            setcolor(p.color);
            setfillstyle(SOLID_FILL, p.color);
            fillellipse(px, py, p.radius, p.radius);

            setcolor(inner);
            setfillstyle(SOLID_FILL, inner);
            fillellipse(px, py, (int)(p.radius * 0.7f), (int)(p.radius * 0.7f));
        }
        // TYPE 2: Gas multi-layer
        else if (p.type == 2) {
            int c1 = p.color;
            int c2 = (p.color + 2) % 15;
            int c3 = (p.color + 4) % 15;

            setcolor(c1);
            setfillstyle(SOLID_FILL, c1);
            fillellipse(px, py, p.radius, p.radius);

            setcolor(c2);
            setfillstyle(SOLID_FILL, c2);
            fillellipse(px, py, (int)(p.radius * 0.75f), (int)(p.radius * 0.75f));

            setcolor(c3);
            setfillstyle(SOLID_FILL, c3);
            fillellipse(px, py, (int)(p.radius * 0.45f), (int)(p.radius * 0.45f));
        }
        // TYPE 3: Ringed
        else if (p.type == 3) {
            setcolor(LIGHTGRAY);
            for (int i = -3; i <= 3; ++i) {
                ellipse(px, py + i,
                        0, 360,
                        p.radius + 10,
                        p.radius / 2);
            }

            setcolor(p.color);
            setfillstyle(SOLID_FILL, p.color);
            fillellipse(px, py, p.radius, p.radius);
        }

        // ------------- Axis "rotation" stripes -------------
        // 3–4 horizontal bands that slowly shift with stripePhase
        int stripeCount = 3;
        for (int i = 0; i < stripeCount; ++i) {
            float localOffset = (i - (stripeCount - 1) / 2.0f) * (p.radius / 2.0f);
            float anim = stripePhase * (p.isGiant ? 0.4f : 0.7f);
            int sy = py + (int)(localOffset + anim);

            // Clip: only draw stripes if inside vertical planet span
            int dy = sy - py;
            if (std::abs(dy) >= p.radius) continue;

            // compute stripe width using circle equation
            int halfW = (int)std::sqrt((float)(p.radius * p.radius - dy * dy));

            int stripeColor = LIGHTGRAY;
            setcolor(stripeColor);
            line(px - halfW, sy, px + halfW, sy);
        }

        // ------------- Moon (if any) -------------
        if (p.hasMoon) {
            float orbitRadius = p.radius + (float)p.moonRadius + 6.0f;
            int mx = px + (int)(std::cos(p.moonAngle) * orbitRadius);
            int my = py + (int)(std::sin(p.moonAngle) * orbitRadius);

            setcolor(LIGHTGRAY);
            setfillstyle(SOLID_FILL, LIGHTGRAY);
            fillellipse(mx, my, p.moonRadius, p.moonRadius);
        }
    }
}
