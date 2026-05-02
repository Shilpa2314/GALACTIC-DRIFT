#include "RandomEvents.h"
#include <cstdlib>
#include <algorithm>
#include <cmath>

// ----------------------------------------------------
// Constructor: Initialize timers and frequency settings
// ----------------------------------------------------
RandomEvents::RandomEvents()
{
    cometTimer = 50;
    starburstTimer = 120;
    pulseTimer = 200;
    flashTimer = 150;
    binaryTimer = 260;
    parallelCometTimer = 220;
    supernovaTimer = 300;

    // ------------------------------
    // Frequency control (FRAME BASED)
    // Easy to tune:
    // cometFreqMin = minimum frames to next spawn
    // cometFreqMax = max frames to next spawn
    // ------------------------------
    cometFreqMin = 80;
    cometFreqMax = 180; // Regular comets
    starburstFreqMin = 160;
    starburstFreqMax = 260; // Small bursts
    pulseFreqMin = 300;
    pulseFreqMax = 480; // Pulsing giant stars
    flashFreqMin = 100;
    flashFreqMax = 200; // Short meteor flashes
    binaryFreqMin = 360;
    binaryFreqMax = 540; // Binary star pairs
    parallelCometFreqMin = 260;
    parallelCometFreqMax = 420; // Parallel comets
    supernovaFreqMin = 300;
    supernovaFreqMax = 500; // Supernova pops
}

// ----------------------------------------------------
// UPDATE LOOP FOR ALL EVENTS
// ----------------------------------------------------
void RandomEvents::update(int width, int height)
{
    // -----------------------------------------
    // Regular Comets
    // -----------------------------------------
    if (cometTimer <= 0)
    {
        spawnComet(width, height);
        cometTimer = cometFreqMin + rand() % (cometFreqMax - cometFreqMin);
    }
    else
        cometTimer--;

    for (auto &c : comets)
    {
        c.x += c.vx;
        c.y += c.vy;
        c.life--;
    }
    comets.erase(std::remove_if(comets.begin(), comets.end(),
                                [&](const Comet &c)
                                {
                                    return (c.life <= 0 ||
                                            c.x < -120 || c.x > width + 120 ||
                                            c.y < -120 || c.y > height + 120);
                                }),
                 comets.end());

    // -----------------------------------------
    // Starbursts
    // -----------------------------------------
    if (starburstTimer <= 0)
    {
        spawnStarburst(width, height);
        starburstTimer = starburstFreqMin + rand() % (starburstFreqMax - starburstFreqMin);
    }
    else
        starburstTimer--;

    for (auto &s : starbursts)
        s.life--;
    starbursts.erase(std::remove_if(starbursts.begin(), starbursts.end(),
                                    [](const Starburst &s)
                                    { return s.life <= 0; }),
                     starbursts.end());

    // -----------------------------------------
    // Giant Pulsing Stars (Event A)
    // -----------------------------------------
    if (pulseTimer <= 0)
    {
        spawnPulse(width, height);
        pulseTimer = pulseFreqMin + rand() % (pulseFreqMax - pulseFreqMin);
    }
    else
        pulseTimer--;

    for (auto &p : pulses)
        p.life--;
    pulses.erase(std::remove_if(pulses.begin(), pulses.end(),
                                [](const GiantPulse &p)
                                { return p.life <= 0; }),
                 pulses.end());

    // -----------------------------------------
    // Meteor Flash (Event B)
    // -----------------------------------------
    if (flashTimer <= 0)
    {
        spawnFlash(width, height);
        flashTimer = flashFreqMin + rand() % (flashFreqMax - flashFreqMin);
    }
    else
        flashTimer--;

    for (auto &m : flashes)
        m.life--;
    flashes.erase(std::remove_if(flashes.begin(), flashes.end(),
                                 [](const MeteorFlash &m)
                                 { return m.life <= 0; }),
                  flashes.end());

    // -----------------------------------------
    // Binary Stars (Event D)
    // -----------------------------------------
    if (binaryTimer <= 0)
    {
        spawnBinary(width, height);
        binaryTimer = binaryFreqMin + rand() % (binaryFreqMax - binaryFreqMin);
    }
    else
        binaryTimer--;

    for (auto &b : binaries)
    {
        b.life--;
        b.angle += 0.12f;
    }
    binaries.erase(std::remove_if(binaries.begin(), binaries.end(),
                                  [](const BinaryStar &b)
                                  { return b.life <= 0; }),
                   binaries.end());

    // -----------------------------------------
    // Parallel Comet Pair (Event F)
    // -----------------------------------------
    if (parallelCometTimer <= 0)
    {
        spawnParallelComet(width, height);
        parallelCometTimer = parallelCometFreqMin +
                             rand() % (parallelCometFreqMax - parallelCometFreqMin);
    }
    else
        parallelCometTimer--;

    for (auto &pc : pcomets)
    {
        pc.x1 += pc.vx;
        pc.y1 += pc.vy;
        pc.x2 += pc.vx;
        pc.y2 += pc.vy;
        pc.life--;
    }
    pcomets.erase(std::remove_if(pcomets.begin(), pcomets.end(),
                                 [&](const ParallelComet &pc)
                                 {
                                     return pc.life <= 0 ||
                                            pc.x1 < -120 || pc.x1 > width + 120 ||
                                            pc.y1 < -120 || pc.y1 > height + 120;
                                 }),
                  pcomets.end());

    // -----------------------------------------
    // Supernova Pop (Event G)
    // -----------------------------------------
    if (supernovaTimer <= 0)
    {
        spawnSupernova(width, height);
        supernovaTimer = supernovaFreqMin +
                         rand() % (supernovaFreqMax - supernovaFreqMin);
    }
    else
        supernovaTimer--;

    for (auto &sn : supernovas)
        sn.life--;
    supernovas.erase(std::remove_if(supernovas.begin(), supernovas.end(),
                                    [](const Supernova &sn)
                                    { return sn.life <= 0; }),
                     supernovas.end());
}

// ----------------------------------------------------
// DRAW EVENTS
// ----------------------------------------------------
void RandomEvents::draw() const
{
    // -------------------------------------
    // Regular Comets
    // -------------------------------------
    for (const auto &c : comets)
    {

        int cx = (int)c.x;
        int cy = (int)c.y;

        // ---------- Multi-layer comet core ----------
        setcolor(LIGHTBLUE);
        setfillstyle(SOLID_FILL, LIGHTBLUE);
        fillellipse(cx, cy, c.radius, c.radius);

        setcolor(CYAN);
        setfillstyle(SOLID_FILL, CYAN);
        fillellipse(cx, cy, (int)(c.radius * 0.7), (int)(c.radius * 0.7));

        setcolor(LIGHTRED);
        setfillstyle(SOLID_FILL, LIGHTRED);
        fillellipse(cx, cy, (int)(c.radius * 0.45), (int)(c.radius * 0.45));

        setcolor(WHITE);
        setfillstyle(SOLID_FILL, WHITE);
        fillellipse(cx, cy, (int)(c.radius * 0.25), (int)(c.radius * 0.25));

        // ---------- Better line-stack trail ----------
        float dx = c.vx;
        float dy = c.vy;

        // Normalize velocity for trail direction
        float len = sqrt(dx * dx + dy * dy);
        if (len == 0)
            len = 1;
        float nx = dx / len;
        float ny = dy / len;

        // 7 stacked trail lines
        for (int i = 1; i <= 7; i++)
        {
            int t = i * 4; // spacing
            int px = (int)(cx - nx * t * 2);
            int py = (int)(cy - ny * t * 2);

            // horizontal offset to make triangle-shape illusion
            int spread = (int)(i * 1.5f);

            // color fades from red → cyan → lightblue
            int col = (i < 3 ? LIGHTRED : (i < 5 ? CYAN : LIGHTBLUE));

            setcolor(col);
            line(cx, cy, px - spread, py);
            line(cx, cy, px + spread, py);
        }
    }

    // -------------------------------------
    // Starbursts
    // -------------------------------------
    for (const auto &s : starbursts)
    {
        int col = (s.life > 12) ? YELLOW : LIGHTGRAY;
        setcolor(col);
        line(s.x - 10, s.y, s.x + 10, s.y);
        line(s.x, s.y - 10, s.x, s.y + 10);
        line(s.x - 7, s.y - 7, s.x + 7, s.y + 7);
        line(s.x - 7, s.y + 7, s.x + 7, s.y - 7);
    }

    // -------------------------------------
    // Pulsing Giant Star (A)
    // -------------------------------------
    for (const auto &p : pulses)
    {
        int r = p.maxRadius - (p.life / 2);
        if (r < 5)
            r = 5;

        setcolor(WHITE);
        circle(p.x, p.y, r);
        setcolor(LIGHTCYAN);
        circle(p.x, p.y, r + 3);
    }

    // -------------------------------------
    // Quick Meteor Flash (B)
    // -------------------------------------
    for (const auto &m : flashes)
    {
        setcolor(WHITE);
        line(m.x1, m.y1, m.x2, m.y2);
    }

    // -------------------------------------
    // Binary Stars Rotation (D)
    // -------------------------------------
    for (const auto &b : binaries)
    {
        float a1 = b.angle;
        float a2 = b.angle + 3.1415f;

        int x1 = b.cx + cos(a1) * b.radius;
        int y1 = b.cy + sin(a1) * b.radius;

        int x2 = b.cx + cos(a2) * b.radius;
        int y2 = b.cy + sin(a2) * b.radius;

        setcolor(WHITE);
        putpixel(x1, y1, WHITE);
        putpixel(x2, y2, WHITE);
    }

    // -------------------------------------
    // Parallel Comet Pair (F)
    // -------------------------------------
    for (const auto &pc : pcomets)
    {

        // -------------- Draw comet 1 head layers --------------
        int cx1 = (int)pc.x1;
        int cy1 = (int)pc.y1;

        setcolor(LIGHTBLUE);
        fillellipse(cx1, cy1, pc.radius1, pc.radius1);
        setcolor(CYAN);
        fillellipse(cx1, cy1, pc.radius1 * 0.7, pc.radius1 * 0.7);
        setcolor(LIGHTRED);
        fillellipse(cx1, cy1, pc.radius1 * 0.45, pc.radius1 * 0.45);
        setcolor(WHITE);
        fillellipse(cx1, cy1, pc.radius1 * 0.25, pc.radius1 * 0.25);

        // -------------- Draw comet 2 head layers --------------
        int cx2 = (int)pc.x2;
        int cy2 = (int)pc.y2;

        setcolor(LIGHTBLUE);
        fillellipse(cx2, cy2, pc.radius2, pc.radius2);
        setcolor(CYAN);
        fillellipse(cx2, cy2, pc.radius2 * 0.7, pc.radius2 * 0.7);
        setcolor(LIGHTRED);
        fillellipse(cx2, cy2, pc.radius2 * 0.45, pc.radius2 * 0.45);
        setcolor(WHITE);
        fillellipse(cx2, cy2, pc.radius2 * 0.25, pc.radius2 * 0.25);

        // ---------- Shared direction vector ----------
        float len = sqrt(pc.vx * pc.vx + pc.vy * pc.vy);
        float nx = (pc.vx / len);
        float ny = (pc.vy / len);

        for (int i = 1; i <= 7; i++)
        {
            int t = i * 4;
            int spread = (int)(i * 1.5f);
            int col = (i < 3 ? LIGHTRED : (i < 5 ? CYAN : LIGHTBLUE));

            // Comet 1 trail
            int px1 = (int)(cx1 - nx * t * 2);
            int py1 = (int)(cy1 - ny * t * 2);
            setcolor(col);
            line(cx1, cy1, px1 - spread, py1);
            line(cx1, cy1, px1 + spread, py1);

            // Comet 2 trail
            int px2 = (int)(cx2 - nx * t * 2);
            int py2 = (int)(cy2 - ny * t * 2);
            line(cx2, cy2, px2 - spread, py2);
            line(cx2, cy2, px2 + spread, py2);
        }
    }

    // -------------------------------------
    // Supernova Pop (G)
    // -------------------------------------
    for (const auto &sn : supernovas)
    {
        int r = sn.maxRadius - (sn.life / 2);
        if (r < 2)
            r = 2;

        // Core
        setcolor(WHITE);
        fillellipse(sn.x, sn.y, r / 2, r / 2);

        // Shockwaves
        setcolor(YELLOW);
        circle(sn.x, sn.y, r);

        setcolor(LIGHTRED);
        circle(sn.x, sn.y, r + 3);

        setcolor(LIGHTGRAY);
        circle(sn.x, sn.y, r + 6);
    }
}

// ----------------------------------------------------
// SPAWN FUNCTIONS
// ----------------------------------------------------
void RandomEvents::spawnComet(int width, int height)
{
    Comet c;

    int side = rand() % 3; // 0=TOP, 1=LEFT, 2=RIGHT

    if (side == 0)
    {
        // TOP → downward
        c.x = rand() % width;
        c.y = -20;

        c.vx = (rand() % 5) - 2; // drift -2..+2
        c.vy = 3 + rand() % 4;   // 3..6
    }
    else if (side == 1)
    {
        // LEFT → right
        c.x = -30;
        c.y = rand() % height;

        c.vx = 3 + rand() % 4;   // 3..6
        c.vy = (rand() % 5) - 2; // drift
    }
    else
    {
        // RIGHT → left
        c.x = width + 30;
        c.y = rand() % height;

        c.vx = -(3 + rand() % 4); // left direction
        c.vy = (rand() % 5) - 2;
    }

    c.radius = 3 + rand() % 6; // 3..8
    c.life = 260 + rand() % 200;

    comets.push_back(c);
}

void RandomEvents::spawnStarburst(int width, int height)
{
    Starburst s;
    s.x = 40 + rand() % (width - 80);
    s.y = 40 + rand() % (height - 150);
    s.life = 25;
    starbursts.push_back(s);
}

void RandomEvents::spawnPulse(int width, int height)
{
    GiantPulse p;
    p.x = 60 + rand() % (width - 120);
    p.y = 60 + rand() % (height - 200);
    p.maxRadius = 15 + rand() % 20;
    p.life = p.maxRadius * 4;
    pulses.push_back(p);
}

void RandomEvents::spawnFlash(int width, int height)
{
    MeteorFlash m;
    m.x1 = rand() % width;
    m.y1 = rand() % height;
    m.x2 = m.x1 + 20 + rand() % 40;
    m.y2 = m.y1 + (rand() % 20 - 10);
    m.life = 6;
    flashes.push_back(m);
}

void RandomEvents::spawnBinary(int width, int height)
{
    BinaryStar b;
    b.cx = 60 + rand() % (width - 120);
    b.cy = 60 + rand() % (height - 200);
    b.radius = 10 + rand() % 18;
    b.angle = 0;
    b.life = 80 + rand() % 40;
    binaries.push_back(b);
}

void RandomEvents::spawnParallelComet(int width, int height)
{
    ParallelComet pc;

    int side = rand() % 3;

    if (side == 0)
    {
        pc.x1 = rand() % width;
        pc.y1 = -40;
        pc.x2 = pc.x1 + 30;
        pc.y2 = pc.y1 - 25;

        pc.vx = (rand() % 5) - 2;
        pc.vy = 3 + rand() % 4;
    }
    else if (side == 1)
    {
        pc.x1 = -30;
        pc.y1 = rand() % height;
        pc.x2 = pc.x1 - 30;
        pc.y2 = pc.y1 + 25;

        pc.vx = 3 + rand() % 4;
        pc.vy = (rand() % 5) - 2;
    }
    else
    {
        pc.x1 = width + 30;
        pc.y1 = rand() % height;
        pc.x2 = pc.x1 + 30;
        pc.y2 = pc.y1 - 25;

        pc.vx = -(3 + rand() % 4);
        pc.vy = (rand() % 5) - 2;
    }

    pc.radius1 = 3 + rand() % 6;
    pc.radius2 = 3 + rand() % 6;
    pc.life = 260 + rand() % 200;

    pcomets.push_back(pc);
}

void RandomEvents::spawnSupernova(int width, int height)
{
    Supernova sn;

    sn.x = 60 + rand() % (width - 120);
    sn.y = 60 + rand() % (height - 200);

    sn.maxRadius = 12 + rand() % 25;
    sn.life = sn.maxRadius * 3;

    supernovas.push_back(sn);
}
