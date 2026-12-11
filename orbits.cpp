#include "orbits.h"
#include <GL/freeglut.h>
#include <cmath>

// ==========================================
// Plot Pixel
// ==========================================

static void plotPixel(int x, int y)
{
    glVertex2f(x / 500.0f, y / 500.0f);
}

// ==========================================
// Plot 4 Symmetric Points
// ==========================================

static void plot4(int xc, int yc, int x, int y)
{
    plotPixel(xc + x, yc + y);
    plotPixel(xc - x, yc + y);
    plotPixel(xc + x, yc - y);
    plotPixel(xc - x, yc - y);
}

// ==========================================
// Midpoint Ellipse Algorithm
// ==========================================

void midpointEllipse(int xc, int yc, int rx, int ry)
{
    long long rx2 = (long long)rx * rx;
    long long ry2 = (long long)ry * ry;

    long long x = 0;
    long long y = ry;

    long long px = 0;
    long long py = 2 * rx2 * y;

    // Region 1
    double p1 = ry2 - rx2 * ry + 0.25 * rx2;

    while (px < py)
    {
        plot4(xc, yc, (int)x, (int)y);

        x++;

        px += 2 * ry2;

        if (p1 < 0)
        {
            p1 += ry2 + px;
        }
        else
        {
            y--;

            py -= 2 * rx2;

            p1 += ry2 + px - py;
        }
    }

    // Region 2
    double p2 =
        ry2 * (x + 0.5) * (x + 0.5) +
        rx2 * (y - 1.0) * (y - 1.0) -
        (double)rx2 * ry2;

    while (y >= 0)
    {
        plot4(xc, yc, (int)x, (int)y);

        y--;

        py -= 2 * rx2;

        if (p2 > 0)
        {
            p2 += rx2 - py;
        }
        else
        {
            x++;

            px += 2 * ry2;

            p2 += rx2 - py + px;
        }
    }
}

// ==========================================
// IMPROVED ORBIT DRAWING
// ==========================================

void drawOrbit(const Planet& p)
{
    int a = p.orbitRadius;

    int b = (int)(p.orbitRadius * ORBIT_RATIO);

    // Original Orbit Color
    glColor4f(0.45f, 0.60f, 0.85f, 0.65f);

    // Original Orbit Thickness
    glPointSize(1.5f);

    glBegin(GL_POINTS);

    midpointEllipse(0, 0, a, b);

    glEnd();
}

// ==========================================
// Draw All Orbits
// ==========================================

void drawAllOrbits()
{
    for (int i = 0; i < PLANET_COUNT; i++)
    {
        drawOrbit(planets[i]);
    }
}

// ==========================================
// Get Planet Position
// ==========================================

void getOrbitPosition(
    const Planet& p,
    float angleDeg,
    float& x,
    float& y
)
{
    float rad = angleDeg * 3.14159265f / 180.0f;

    x = p.orbitRadius * cosf(rad);

    y = p.orbitRadius * ORBIT_RATIO * sinf(rad);
}