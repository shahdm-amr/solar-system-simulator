#ifndef ORBITS_H
#define ORBITS_H

#include "planets.h"

// Orbit shape
constexpr float ORBIT_RATIO = 0.80f;

// Midpoint Ellipse Algorithm
void midpointEllipse(int xc, int yc, int rx, int ry);

// Draw one orbit
void drawOrbit(const Planet& p);

// Draw all orbits
void drawAllOrbits();

// Calculate planet position
void getOrbitPosition(
    const Planet& p,
    float angleDeg,
    float& x,
    float& y
);

#endif