#ifndef PLANETS_H
#define PLANETS_H

constexpr int PLANET_COUNT = 8;

struct Planet
{
    const char* name;

    int radius;

    float r, g, b;

    int orbitRadius;

    float angle;

    float speed;

    bool hasRings;

    float rotation = 0.0f;
};

extern Planet planets[PLANET_COUNT];

void midpointCircleFilled(
    int xc,
    int yc,
    int radius
);

void drawSun();

void drawPlanet(
    const Planet& p
);

void drawPlanetHighlight(const Planet& p, float pulse);

void drawSolarSystemBodies();

void drawPlanetLabels();
#endif