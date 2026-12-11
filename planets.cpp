#include <GL/freeglut.h>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <cstring>

#include "planets.h"
#include "orbits.h"

// ==========================================
// 1. Constants & Planet Data
// ==========================================

// 1.0 scene unit = 500 virtual pixels
static const float UNIT = 500.0f;
static const float PI_F = 3.14159265f;

// Converts virtual pixels to scene coordinates
static float toScene(float v)
{
    return v / UNIT;
}

// ==========================================
// Planet Data
// ==========================================

// name, radius, RGB, orbitRadius, startAngle, speed, hasRings

Planet planets[PLANET_COUNT] =
{
    { "Mercury",  7, 0.65f, 0.62f, 0.60f, 105,  20.0f, 4.150f, false },
    { "Venus",   12, 0.92f, 0.76f, 0.45f, 150,  80.0f, 1.600f, false },
    { "Earth",   13, 0.15f, 0.45f, 0.95f, 198, 140.0f, 1.000f, false },
    { "Mars",    10, 0.85f, 0.32f, 0.16f, 246, 200.0f, 0.530f, false },
    { "Jupiter", 30, 0.82f, 0.64f, 0.46f, 316, 260.0f, 0.084f, false },
    { "Saturn",  24, 0.92f, 0.82f, 0.56f, 397, 300.0f, 0.034f, true  },
    { "Uranus",  17, 0.55f, 0.85f, 0.90f, 460, 330.0f, 0.012f, false },
    { "Neptune", 16, 0.25f, 0.36f, 0.92f, 518,  10.0f, 0.006f, false }
};

// ==========================================
// 2. Midpoint Circle Algorithm
// ==========================================

// Calculate half widths of circle
static std::vector<int> midpointHalfWidths(int radius)
{
    std::vector<int> halfWidth(radius + 1, 0);

    int x = 0;
    int y = radius;

    int p = 1 - radius;

    while (x <= y)
    {
        halfWidth[y] = std::max(halfWidth[y], x);
        halfWidth[x] = std::max(halfWidth[x], y);

        x++;

        if (p < 0)
        {
            p += 2 * x + 1;
        }
        else
        {
            y--;

            p += 2 * (x - y) + 1;
        }
    }

    return halfWidth;
}

// ==========================================
// Filled Midpoint Circle
// ==========================================

void midpointCircleFilled(int xc, int yc, int radius)
{
    if (radius <= 0)
        return;

    std::vector<int> halfWidth =
        midpointHalfWidths(radius);

    glBegin(GL_QUADS);

    for (int row = -radius; row <= radius; row++)
    {
        float w = halfWidth[std::abs(row)] + 0.5f;

        float y0 = yc + row - 0.5f;
        float y1 = yc + row + 0.5f;

        glVertex2f(toScene(xc - w), toScene(y0));
        glVertex2f(toScene(xc + w), toScene(y0));
        glVertex2f(toScene(xc + w), toScene(y1));
        glVertex2f(toScene(xc - w), toScene(y1));
    }

    glEnd();
}

// ==========================================
// 3. Shaded Sphere
// ==========================================

static float clamp01(float v)
{
    if (v < 0.0f)
        return 0.0f;

    if (v > 1.0f)
        return 1.0f;

    return v;
}

// Mix two colors
static void mixColor(
    float& r,
    float& g,
    float& b,
    float r2,
    float g2,
    float b2,
    float t
)
{
    t = clamp01(t);

    r += (r2 - r) * t;
    g += (g2 - g) * t;
    b += (b2 - b) * t;
}

// ==========================================
// Enhanced Surface Patterns
// ==========================================

static void surfacePattern(
    const char* name,
    float nx,
    float ny,
    float& r,
    float& g,
    float& b
)
{
    // ======================================
    // Jupiter - Gas Giant Bands
    // ======================================
    if (strcmp(name, "Jupiter") == 0)
    {
        float band =
            0.5f + 0.5f *
            sinf(ny * 22.0f + sinf(nx * 4.0f) * 1.5f);

        mixColor(
            r, g, b,
            0.78f, 0.48f, 0.30f,
            band * 0.75f
        );

        float storm =
            (nx - 0.30f) * (nx - 0.30f) +
            (ny + 0.25f) * (ny + 0.25f) * 2.0f;

        if (storm < 0.025f)
        {
            mixColor(
                r, g, b,
                0.85f, 0.30f, 0.16f,
                0.95f
            );
        }
    }

    // ======================================
    // Saturn - Soft Golden Bands
    // ======================================
    else if (strcmp(name, "Saturn") == 0)
    {
        float band =
            0.5f + 0.5f *
            sinf(ny * 18.0f + sinf(nx * 3.0f));

        mixColor(
            r, g, b,
            0.90f, 0.72f, 0.48f,
            band * 0.65f
        );
    }

    // ======================================
    // Earth - Ocean, Continents and Ice
    // ======================================
    else if (strcmp(name, "Earth") == 0)
    {
        float land =
            sinf(nx * 6.0f + 1.0f) *
            sinf(ny * 5.0f + 2.0f) +
            0.45f * sinf(nx * 10.0f + ny * 4.0f) +
            0.25f * cosf(ny * 8.0f + nx * 3.0f);

        // Continents
        if (land > 0.30f)
        {
            mixColor(
                r, g, b,
                0.20f, 0.65f, 0.28f,
                0.90f
            );
        }

        // Darker land areas
        if (land > 0.70f)
        {
            mixColor(
                r, g, b,
                0.12f, 0.42f, 0.18f,
                0.50f
            );
        }

        // Polar ice
        if (ny > 0.88f || ny < -0.88f)
        {
            mixColor(
                r, g, b,
                0.92f, 0.97f, 1.0f,
                1.0f
            );
        }
    }

    // ======================================
    // Mars - Red Surface
    // ======================================
    else if (strcmp(name, "Mars") == 0)
    {
        float patch =
            sinf(nx * 8.0f + 1.0f) *
            sinf(ny * 7.0f + 2.0f) +
            0.35f * cosf(nx * 12.0f + ny * 5.0f);

        if (patch > 0.20f)
        {
            mixColor(
                r, g, b,
                0.55f, 0.22f, 0.12f,
                0.75f
            );
        }

        if (patch < -0.40f)
        {
            mixColor(
                r, g, b,
                0.75f, 0.38f, 0.22f,
                0.50f
            );
        }

        // Polar cap
        if (ny > 0.86f || ny < -0.92f)
        {
            mixColor(
                r, g, b,
                0.92f, 0.92f, 0.92f,
                0.90f
            );
        }
    }

    // ======================================
    // Venus - Cloud Patterns
    // ======================================
    else if (strcmp(name, "Venus") == 0)
    {
        float swirl =
            0.5f + 0.5f *
            sinf(ny * 12.0f + 2.5f * sinf(nx * 5.0f));

        mixColor(
            r, g, b,
            1.0f, 0.88f, 0.60f,
            swirl * 0.65f
        );
    }

    // ======================================
    // Mercury - Rocky Surface
    // ======================================
    else if (strcmp(name, "Mercury") == 0)
    {
        float crater =
            sinf(nx * 14.0f + 2.0f) *
            sinf(ny * 13.0f + 1.0f);

        if (crater > 0.35f)
        {
            mixColor(
                r, g, b,
                0.42f, 0.40f, 0.38f,
                0.75f
            );
        }

        if (crater < -0.45f)
        {
            mixColor(
                r, g, b,
                0.65f, 0.62f, 0.58f,
                0.35f
            );
        }
    }

    // ======================================
    // Uranus - Cyan Atmosphere
    // ======================================
    else if (strcmp(name, "Uranus") == 0)
    {
        float band =
            0.5f + 0.5f * sinf(ny * 12.0f);

        mixColor(
            r, g, b,
            0.70f, 0.95f, 1.0f,
            band * 0.30f
        );
    }

    // ======================================
    // Neptune - Deep Blue Atmosphere
    // ======================================
    else if (strcmp(name, "Neptune") == 0)
    {
        float band =
            0.5f + 0.5f *
            sinf(ny * 14.0f + sinf(nx * 3.0f));

        mixColor(
            r, g, b,
            0.35f, 0.55f, 1.0f,
            band * 0.35f
        );
    }
}

// ==========================================
// Draw 3D Shaded Planet
// ==========================================

static void drawShadedSphere(
    int xc,
    int yc,
    int radius,
    const Planet& p
)
{
    const int STACKS = 48;
    const int SLICES = 72;

    float centerDistance =
        sqrtf(
            static_cast<float>(xc * xc + yc * yc)
        );

    // ======================================
    // LIGHT DIRECTION FROM SUN
    // ======================================

    float lx = 0.0f;
    float ly = 0.0f;

    if (centerDistance > 0.0f)
    {
        lx = -xc / centerDistance;
        ly = -yc / centerDistance;
    }

    float lz = 0.45f;

    // Normalize Light
    float lightLength =
        sqrtf(lx * lx + ly * ly + lz * lz);

    lx /= lightLength;
    ly /= lightLength;
    lz /= lightLength;

    // ======================================
    // PLANET ROTATION
    // ======================================

    float rotationRad =
        p.rotation * PI_F / 180.0f;

    // ======================================
    // DRAW SPHERE
    // ======================================

    for (int stack = 0; stack < STACKS; stack++)
    {
        float lat0 =
            -PI_F / 2.0f +
            PI_F * stack / STACKS;

        float lat1 =
            -PI_F / 2.0f +
            PI_F * (stack + 1) / STACKS;

        glBegin(GL_QUAD_STRIP);

        for (int slice = 0; slice <= SLICES; slice++)
        {
            float lon =
                2.0f * PI_F * slice / SLICES;

            for (int side = 0; side < 2; side++)
            {
                float lat =
                    (side == 0) ? lat0 : lat1;

                // ==================================
                // SPHERE NORMAL
                // ==================================

                float nx =
                    cosf(lat) * cosf(lon);

                float ny =
                    sinf(lat);

                float nz =
                    cosf(lat) * sinf(lon);

                // ==================================
                // SURFACE ROTATION
                // ==================================

                float rotatedLon =
                    lon + rotationRad;

                float patternX =
                    cosf(lat) * sinf(rotatedLon);

                float patternY =
                    ny;

                // ==================================
                // BASE COLOR
                // ==================================

                float r = p.r;
                float g = p.g;
                float b = p.b;

                // ==================================
                // SURFACE PATTERN
                // ==================================

                surfacePattern(
                    p.name,
                    patternX,
                    patternY,
                    r,
                    g,
                    b
                );

                // ==================================
                // DIFFUSE LIGHT
                // ==================================

                float diffuse =
                    nx * lx +
                    ny * ly +
                    nz * lz;

                if (diffuse < 0.0f)
                    diffuse = 0.0f;

                // ==================================
                // AMBIENT LIGHT
                // ==================================

                float ambient = 0.12f;

                // ==================================
                // SUN LIGHT
                // ==================================

                float sunlight =
                    0.95f * diffuse;

                float light =
                    ambient + sunlight;

                // ==================================
                // SOFT SPECULAR HIGHLIGHT
                // ==================================

                float specular =
                    powf(diffuse, 18.0f) * 0.12f;

                // ==================================
                // RIM LIGHT
                // ==================================

                float viewZ = 1.0f;

                float viewDot =
                    nx * 0.0f +
                    ny * 0.0f +
                    nz * viewZ;

                if (viewDot < 0.0f)
                    viewDot = 0.0f;

                float rim =
                    powf(
                        1.0f - viewDot,
                        3.0f
                    ) * 0.12f;

                // ==================================
                // FINAL COLOR
                // ==================================

                float finalR =
                    r * light +
                    specular +
                    rim * 0.90f;

                float finalG =
                    g * light +
                    specular +
                    rim * 0.65f;

                float finalB =
                    b * light +
                    specular +
                    rim * 0.45f;

                glColor3f(
                    clamp01(finalR),
                    clamp01(finalG),
                    clamp01(finalB)
                );

                // ==================================
                // SPHERE POSITION
                // ==================================

                float px =
                    xc + radius * nx;

                float py =
                    yc + radius * ny;

                float pz =
                    radius * nz;

                // ==================================
                // NORMAL
                // ==================================

                glNormal3f(
                    nx,
                    ny,
                    nz
                );

                // ==================================
                // VERTEX
                // ==================================

                glVertex3f(
                    toScene(px),
                    toScene(py),
                    toScene(pz)
                );
            }
        }

        glEnd();
    }
}

void drawSun()
{
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);

    glEnable(GL_BLEND);

    // ======================================
    // OUTER SOLAR CORONA
    // ======================================

    glBlendFunc(GL_SRC_ALPHA, GL_ONE);

    for (int radius = 130; radius >= 45; radius -= 2)
    {
        float t = (float)(radius - 45) / (130.0f - 45.0f);

        float alpha = 0.0015f + (1.0f - t) * 0.0025f;

        glColor4f(
            1.0f,
            0.32f + (1.0f - t) * 0.35f,
            0.04f,
            alpha
        );

        midpointCircleFilled(0, 0, radius);
    }

    // ======================================
    // WARM OUTER GLOW
    // ======================================

    for (int radius = 90; radius >= 42; radius -= 2)
    {
        float t = (float)(radius - 42) / 48.0f;

        float alpha = 0.002f + (1.0f - t) * 0.005f;

        glColor4f(
            1.0f,
            0.40f + (1.0f - t) * 0.30f,
            0.06f,
            alpha
        );

        midpointCircleFilled(0, 0, radius);
    }

    // ======================================
    // INNER GLOW
    // ======================================

    for (int radius = 48; radius >= 37; radius--)
    {
        float t = (float)(radius - 37) / 11.0f;

        glColor4f(
            1.0f,
            0.55f + (1.0f - t) * 0.25f,
            0.08f,
            0.015f + (1.0f - t) * 0.015f
        );

        midpointCircleFilled(0, 0, radius);
    }

    // ======================================
    // SUN SURFACE
    // ======================================

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    // Outer orange layer
    glColor4f(
        1.0f,
        0.30f,
        0.015f,
        1.0f
    );

    midpointCircleFilled(0, 0, 40);

    // ======================================
    // GOLDEN LAYER
    // ======================================

    glColor4f(
        1.0f,
        0.48f,
        0.035f,
        1.0f
    );

    midpointCircleFilled(0, 0, 36);

    // ======================================
    // BRIGHT YELLOW LAYER
    // ======================================

    glColor4f(
        1.0f,
        0.72f,
        0.12f,
        1.0f
    );

    midpointCircleFilled(0, 0, 30);

    // ======================================
    // HOT CENTER
    // ======================================

    glColor4f(
        1.0f,
        0.88f,
        0.35f,
        1.0f
    );

    midpointCircleFilled(0, 0, 23);

    // ======================================
    // BRIGHT CORE
    // ======================================

    glColor4f(
        1.0f,
        0.98f,
        0.72f,
        1.0f
    );

    midpointCircleFilled(0, 0, 15);

    // ======================================
    // RESTORE OPENGL STATE
    // ======================================

    glDisable(GL_BLEND);

    glEnable(GL_DEPTH_TEST);
}

// ==========================================
// Saturn Rings - Filled Ring Bands
// ==========================================

static void drawRingHalf(
    int cx,
    int cy,
    float innerA,
    float innerB,
    float outerA,
    float outerB,
    float tiltDeg,
    bool front
)
{
    float tilt =
        tiltDeg * PI_F / 180.0f;

    float ct = cosf(tilt);
    float st = sinf(tilt);

    float startT =
        front ? PI_F : 0.0f;

    float endT =
        front ? 2.0f * PI_F : PI_F;

    const int SEGMENTS = 120;

    glBegin(GL_QUAD_STRIP);

    for (int i = 0; i <= SEGMENTS; i++)
    {
        float t =
            startT +
            (endT - startT) *
            i / SEGMENTS;

        // ==================================
        // OUTER EDGE
        // ==================================

        float exOuter =
            outerA * cosf(t);

        float eyOuter =
            outerB * sinf(t);

        float rxOuter =
            exOuter * ct -
            eyOuter * st;

        float ryOuter =
            exOuter * st +
            eyOuter * ct;

        // ==================================
        // INNER EDGE
        // ==================================

        float exInner =
            innerA * cosf(t);

        float eyInner =
            innerB * sinf(t);

        float rxInner =
            exInner * ct -
            eyInner * st;

        float ryInner =
            exInner * st +
            eyInner * ct;

        // ==================================
        // DRAW BAND
        // ==================================

        glVertex2f(
            toScene(cx + rxOuter),
            toScene(cy + ryOuter)
        );

        glVertex2f(
            toScene(cx + rxInner),
            toScene(cy + ryInner)
        );
    }

    glEnd();
}

// ==========================================
// Saturn Rings - Multi Layer System
// ==========================================

static void drawSaturnRings(
    int cx,
    int cy,
    int planetRadius,
    bool front
)
{
    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    float tilt = -20.0f;

    // ======================================
    // RING A - INNER DARK BAND
    // ======================================

    float inner1 = planetRadius * 1.25f;
    float outer1 = planetRadius * 1.48f;

    glColor4f(
        0.42f,
        0.32f,
        0.23f,
        0.78f
    );

    drawRingHalf(
        cx, cy,
        inner1, inner1 * 0.28f,
        outer1, outer1 * 0.28f,
        tilt,
        front
    );

    // ======================================
    // RING B - GOLDEN BAND
    // ======================================

    float inner2 = planetRadius * 1.50f;
    float outer2 = planetRadius * 1.82f;

    glColor4f(
        0.85f,
        0.70f,
        0.48f,
        0.92f
    );

    drawRingHalf(
        cx, cy,
        inner2, inner2 * 0.28f,
        outer2, outer2 * 0.28f,
        tilt,
        front
    );

    // ======================================
    // RING C - BRIGHT BAND
    // ======================================

    float inner3 = planetRadius * 1.84f;
    float outer3 = planetRadius * 2.08f;

    glColor4f(
        0.98f,
        0.88f,
        0.70f,
        0.95f
    );

    drawRingHalf(
        cx, cy,
        inner3, inner3 * 0.28f,
        outer3, outer3 * 0.28f,
        tilt,
        front
    );

    // ======================================
    // RING GAP
    // ======================================

    float inner4 = planetRadius * 2.10f;
    float outer4 = planetRadius * 2.16f;

    glColor4f(
        0.32f,
        0.25f,
        0.18f,
        0.55f
    );

    drawRingHalf(
        cx, cy,
        inner4, inner4 * 0.28f,
        outer4, outer4 * 0.28f,
        tilt,
        front
    );

    // ======================================
    // RING D - OUTER BRIGHT BAND
    // ======================================

    float inner5 = planetRadius * 2.18f;
    float outer5 = planetRadius * 2.42f;

    glColor4f(
        0.88f,
        0.78f,
        0.60f,
        0.85f
    );

    drawRingHalf(
        cx, cy,
        inner5, inner5 * 0.28f,
        outer5, outer5 * 0.28f,
        tilt,
        front
    );

    // ======================================
    // RING E - OUTER FAINT RING
    // ======================================

    float inner6 = planetRadius * 2.44f;
    float outer6 = planetRadius * 2.62f;

    glColor4f(
        0.65f,
        0.55f,
        0.42f,
        0.48f
    );

    drawRingHalf(
        cx, cy,
        inner6, inner6 * 0.28f,
        outer6, outer6 * 0.28f,
        tilt,
        front
    );

    // ======================================
    // RESTORE STATE
    // ======================================

    glDisable(GL_BLEND);
}

// ==========================================
// 6. Draw One Planet
// ==========================================

void drawPlanet(const Planet& p)
{
    // ======================================
    // Calculate Planet Position
    // ======================================

    float orbitX, orbitY;

    getOrbitPosition(
        p,
        p.angle,
        orbitX,
        orbitY
    );

    int cx = static_cast<int>(lroundf(orbitX));
    int cy = static_cast<int>(lroundf(orbitY));

    // ======================================
    // Saturn Back Rings
    // ======================================

    if (p.hasRings)
    {
        drawSaturnRings(
            cx,
            cy,
            p.radius,
            false
        );
    }

    // ======================================
    // Planet Body
    // ======================================

    drawShadedSphere(
        cx,
        cy,
        p.radius,
        p
    );

    // ======================================
    // Saturn Front Rings
    // ======================================

    if (p.hasRings)
    {
        drawSaturnRings(
            cx,
            cy,
            p.radius,
            true
        );
    }
}

// ==========================================
// IMPROVED PLANET LABELS
// ==========================================

    void drawPlanetLabels()
{
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    // Labels must always appear above scene objects
    glDisable(GL_DEPTH_TEST);

    for (int i = 0; i < PLANET_COUNT; i++)
    {
        const Planet& p = planets[i];

        float angle =
            p.angle * PI_F / 180.0f;

        float cx =
            p.orbitRadius * cosf(angle);

        float cy =
            p.orbitRadius *
            ORBIT_RATIO *
            sinf(angle);

        float labelX =
            cx + p.radius + 12;

        float labelY =
            cy + p.radius + 10;

        // Label color
        glColor3f(
            0.85f,
            0.92f,
            1.0f
        );

        glRasterPos2f(
            toScene(labelX),
            toScene(labelY)
        );

        const char* name = p.name;

        while (*name)
        {
            glutBitmapCharacter(
                GLUT_BITMAP_HELVETICA_12,
                *name
            );

            name++;
        }
    }

    // Restore depth
    glEnable(GL_DEPTH_TEST);
}

// ==========================================
// SELECTED PLANET HIGHLIGHT
// ==========================================

void drawPlanetHighlight(const Planet& p, float pulse)
{
    // Calculate planet position
    float cx, cy;
    getOrbitPosition(p, p.angle, cx, cy);

    // Highlight radius
    float highlightRadius = p.radius * (2.0f + pulse * 0.25f);

    // OpenGL settings
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // ======================================
    // OUTER GLOW
    // ======================================

    glColor4f(0.25f, 0.65f, 1.0f, 0.18f);

    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(toScene(cx), toScene(cy));

    for (int i = 0; i <= 360; i += 5)
    {
        float angle = i * PI_F / 180.0f;

        glVertex2f(
            toScene(cx + highlightRadius * cosf(angle)),
            toScene(cy + highlightRadius * sinf(angle))
        );
    }

    glEnd();

    // ======================================
    // INNER GLOW
    // ======================================

    glColor4f(0.3f, 0.8f, 1.0f, 0.25f);

    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(toScene(cx), toScene(cy));

    for (int i = 0; i <= 360; i += 5)
    {
        float angle = i * PI_F / 180.0f;

        glVertex2f(
            toScene(cx + (highlightRadius * 0.75f) * cosf(angle)),
            toScene(cy + (highlightRadius * 0.75f) * sinf(angle))
        );
    }

    glEnd();

    // ======================================
    // OUTLINE RING
    // ======================================

    glColor4f(0.5f, 0.9f, 1.0f, 1.0f);

    glLineWidth(2.5f);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i <= 360; i += 5)
    {
        float angle = i * PI_F / 180.0f;

        glVertex2f(
            toScene(cx + highlightRadius * cosf(angle)),
            toScene(cy + highlightRadius * sinf(angle))
        );
    }

    glEnd();

    // ======================================
    // RESTORE SETTINGS
    // ======================================

    glLineWidth(1.0f);

    glDisable(GL_BLEND);

    glEnable(GL_DEPTH_TEST);
}

// ==========================================
// 8. Draw Sun + All Planets
// ==========================================

void drawSolarSystemBodies()
{
    glDisable(GL_LIGHTING);

    glDisable(GL_TEXTURE_2D);

    drawSun();

    for (int i = 0; i < PLANET_COUNT; i++)
    {
        drawPlanet(planets[i]);
    }
}