#include <GL/freeglut.h>
#include <GL/glu.h>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>

#include "extras.h"
#include "planets.h"
#include "orbits.h"
#include "animation.h"
#include "transformation.h"
#include "vector3d.h"

// Globals that live in main.cpp
extern int   selectedPlanet;
extern bool  showPlanetInfo;
extern float selectionPulse;
extern bool  showHUD;

static const float UNIT  = 500.0f;                 // 1.0 scene unit = 500 virtual pixels
static const float PI_F  = 3.14159265f;
static const float DEG2RAD = PI_F / 180.0f;

// ==========================================
// Small vector helper (private to this file)
// Replace with Vector3D from the vector module if you like.
// ==========================================

using Vec = Vector3D;

static Vector3D vsub(Vector3D a, Vector3D b) { return a - b; }
static float    vlen(Vector3D a)             { return a.length(); }
static Vector3D vnorm(Vector3D a)            { return a.normalized(); }

// Defined in main.cpp
Vector3D getPlanetPosition(int i);
Vector3D getPlanetVelocity(int i);

// ==========================================
// State
// ==========================================

static bool measureOn    = false;
static int  measureA     = -1;       // body ids: -2 = Sun, 0..7 = planets
static int  measureB     = -1;
static int  lightingMode = 0;        // moons use Phong shading

static char toastText[96] = "";
static int  toastUntil    = 0;

void extrasToast(const char* text)
{
    snprintf(toastText, sizeof(toastText), "%s", text);
    toastUntil = glutGet(GLUT_ELAPSED_TIME) + 1800;
}

bool extrasMeasureActive() { return measureOn; }

// ==========================================
// Text / 2D helpers
// ==========================================

static void txt(float x, float y, const char* s, void* font,
                float r, float g, float b)
{
    glColor3f(r, g, b);
    glRasterPos2f(x, y);
    for (const char* c = s; *c; c++)
        glutBitmapCharacter(font, *c);
}

static void txtCentered(float cx, float y, const char* s, void* font,
                        float r, float g, float b)
{
    int w = glutBitmapLength(font, reinterpret_cast<const unsigned char*>(s));
    txt(cx - w * 0.5f, y, s, font, r, g, b);
}

static void begin2D()
{
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 1000, 0, 700);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

static void end2D()
{
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glLineWidth(1.0f);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
}

static void box(float x0, float y0, float x1, float y1,
                float br, float bg, float bb, float ba,
                float lr, float lg, float lb)
{
    glColor4f(br, bg, bb, ba);
    glBegin(GL_QUADS);
    glVertex2f(x0, y0); glVertex2f(x1, y0);
    glVertex2f(x1, y1); glVertex2f(x0, y1);
    glEnd();

    glColor4f(lr, lg, lb, 0.9f);
    glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x0, y0); glVertex2f(x1, y0);
    glVertex2f(x1, y1); glVertex2f(x0, y1);
    glEnd();
}

// ==========================================
// 7. LIGHTING  (Blinn-Phong)
// ==========================================
// n = surface normal, l = direction to the Sun, v = direction to the camera
// (all unit vectors, in world space).
//   ambient  : constant light so the night side is not pure black
//   diffuse  : dot(n, l)                      (Lambert)
//   specular : pow(dot(n, normalize(l + v)))  (Blinn-Phong highlight)
//   rim      : bright edge (atmosphere feel)

void extrasGetViewDir(float& vx, float& vy, float& vz)
{
    // The camera does: Rx(tilt) * Rz(rotation).
    // The direction to the camera in world space is the inverse of that
    // applied to (0, 0, 1).
    float t = getTilt() * DEG2RAD;
    float r = getRotation() * DEG2RAD;

    vx = sinf(t) * sinf(r);
    vy = sinf(t) * cosf(r);
    vz = cosf(t);
}

void extrasShade(
    float nx, float ny, float nz,
    float lx, float ly, float lz,
    float vx, float vy, float vz,
    float r, float g, float b,
    float shininess,
    float& outR, float& outG, float& outB)
{
    float diff = nx * lx + ny * ly + nz * lz;
    if (diff < 0.0f) diff = 0.0f;

    // Mode 2: no lighting at all (flat)
    if (lightingMode == 2)
    {
        outR = r * 0.78f;
        outG = g * 0.78f;
        outB = b * 0.78f;
        return;
    }

    float light = 0.12f + 0.95f * diff;

    outR = r * light;
    outG = g * light;
    outB = b * light;

    // Mode 0: add specular + rim
    if (lightingMode == 0)
    {
        float hx = lx + vx, hy = ly + vy, hz = lz + vz;
        float hl = sqrtf(hx * hx + hy * hy + hz * hz);

        if (hl > 1e-5f)
        {
            hx /= hl; hy /= hl; hz /= hl;
        }

        float nh = nx * hx + ny * hy + nz * hz;
        if (nh < 0.0f) nh = 0.0f;

        float spec = (diff > 0.0f) ? powf(nh, shininess) * 0.30f : 0.0f;

        float nv = nx * vx + ny * vy + nz * vz;
        if (nv < 0.0f) nv = 0.0f;

        float rim = powf(1.0f - nv, 3.0f) * 0.12f;

        outR += spec + rim * 0.90f;
        outG += spec * 0.97f + rim * 0.65f;
        outB += spec * 0.90f + rim * 0.45f;
    }
}

// Small lit sphere (used by moons). The current matrix must already be
// translated to the sphere center. worldPos is only used for the light direction.
static void drawLitSphere(float radius, float r, float g, float b,
                          float shininess, Vec worldPos)
{
    float d = sqrtf(worldPos.x * worldPos.x + worldPos.y * worldPos.y);
    Vec L = { 0.0f, 0.0f, 0.45f };

    if (d > 1e-6f)
    {
        L.x = -worldPos.x / d;
        L.y = -worldPos.y / d;
    }

    L = vnorm(L);

    float vx, vy, vz;
    extrasGetViewDir(vx, vy, vz);

    const int STACKS = 10;
    const int SLICES = 16;

    for (int s = 0; s < STACKS; s++)
    {
        float lat0 = -PI_F / 2.0f + PI_F * s / STACKS;
        float lat1 = -PI_F / 2.0f + PI_F * (s + 1) / STACKS;

        glBegin(GL_QUAD_STRIP);

        for (int k = 0; k <= SLICES; k++)
        {
            float lon = 2.0f * PI_F * k / SLICES;

            for (int side = 0; side < 2; side++)
            {
                float lat = side == 0 ? lat0 : lat1;

                float nx = cosf(lat) * cosf(lon);
                float ny = sinf(lat);
                float nz = cosf(lat) * sinf(lon);

                float cr, cg, cb;
                extrasShade(nx, ny, nz, L.x, L.y, L.z, vx, vy, vz,
                            r, g, b, shininess, cr, cg, cb);

                glColor3f(std::min(cr, 1.0f), std::min(cg, 1.0f), std::min(cb, 1.0f));
                glVertex3f(radius * nx, radius * ny, radius * nz);
            }
        }

        glEnd();
    }
}

// ==========================================
// Body positions (virtual pixels)
// ==========================================

static Vec bodyPos(int id)
{
    if (id < 0 || id >= PLANET_COUNT)
        return { 0.0f, 0.0f, 0.0f };

    float x, y;
    getOrbitPosition(planets[id], planets[id].angle, x, y);
    return { x, y, 0.0f };
}

static const char* bodyName(int id)
{
    if (id == -2) return "Sun";
    if (id >= 0 && id < PLANET_COUNT) return planets[id].name;
    return "?";
}

// ==========================================
// 1. MOONS
// ==========================================

struct Moon
{
    int         parent;
    const char* name;
    float       radius;     // virtual pixels
    float       orbitR;     // virtual pixels
    float       speed;      // degrees per frame (at speed x1)
    float       r, g, b;
    float       angle;
};

static Moon moons[] =
{
    // Earth
    { 2, "Moon",      4.0f, 30.0f,  3.0f, 0.78f, 0.78f, 0.75f, 0 },

    // Mars
    { 3, "Phobos",    2.0f, 17.0f,  8.0f, 0.60f, 0.55f, 0.50f, 0 },
    { 3, "Deimos",    1.5f, 24.0f,  4.5f, 0.70f, 0.65f, 0.58f, 0 },

    // Jupiter
    { 4, "Io",        3.5f, 44.0f,  6.0f, 0.92f, 0.82f, 0.40f, 0 },
    { 4, "Europa",    3.0f, 54.0f,  4.0f, 0.88f, 0.82f, 0.72f, 0 },
    { 4, "Ganymede",  4.5f, 66.0f,  2.5f, 0.62f, 0.57f, 0.52f, 0 },
    { 4, "Callisto",  4.0f, 80.0f,  1.5f, 0.42f, 0.38f, 0.34f, 0 },

    // Saturn
    { 5, "Enceladus", 2.5f, 70.0f,  4.0f, 0.95f, 0.95f, 0.98f, 0 },
    { 5, "Titan",     5.0f, 88.0f,  2.2f, 0.88f, 0.66f, 0.30f, 0 },
    { 5, "Iapetus",   3.0f, 108.0f, 1.2f, 0.60f, 0.55f, 0.50f, 0 },

    // Uranus
    { 6, "Miranda",   2.0f, 28.0f,  5.0f, 0.75f, 0.78f, 0.80f, 0 },
    { 6, "Titania",   3.0f, 40.0f,  3.0f, 0.70f, 0.68f, 0.66f, 0 },
    { 6, "Oberon",    3.0f, 50.0f,  2.2f, 0.62f, 0.58f, 0.56f, 0 },

    // Neptune (Triton orbits backwards)
    { 7, "Triton",    4.0f, 38.0f, -3.0f, 0.85f, 0.78f, 0.78f, 0 }
};

static const int MOON_COUNT = static_cast<int>(sizeof(moons) / sizeof(moons[0]));
static const float MOON_TILT = 18.0f;      // orbit inclination (degrees)

// Draws every moon with a parent -> child transformation chain:
//   planet position  ->  orbit tilt  ->  orbit angle  ->  orbit radius
static void drawMoons()
{
    glEnable(GL_DEPTH_TEST);

    for (int i = 0; i < MOON_COUNT; i++)
    {
        const Moon& m = moons[i];
        const Planet& p = planets[m.parent];

        Vec pp = bodyPos(m.parent);

        bool showRing = (selectedPlanet == m.parent) || (getZoom() > 1.5f);

        glPushMatrix();

        // 1) go to the parent planet
        glTranslatef(pp.x / UNIT, pp.y / UNIT, 0.0f);

        // 2) tilt the moon orbit plane
        glRotatef(MOON_TILT, 1.0f, 0.0f, 0.0f);

        // Orbit ring
        if (showRing)
        {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glColor4f(0.70f, 0.82f, 1.0f, 0.20f);
            glLineWidth(1.0f);

            glBegin(GL_LINE_LOOP);
            for (int k = 0; k < 64; k++)
            {
                float a = 2.0f * PI_F * k / 64.0f;
                glVertex3f(m.orbitR * cosf(a) / UNIT, m.orbitR * sinf(a) / UNIT, 0.0f);
            }
            glEnd();

            glDisable(GL_BLEND);
        }

        // 3) rotate by the orbit angle, 4) move out by the orbit radius
        glPushMatrix();
        glRotatef(m.angle, 0.0f, 0.0f, 1.0f);
        glTranslatef(m.orbitR / UNIT, 0.0f, 0.0f);

        // Undo the rotations so the sphere (and its lighting) stays world-aligned
        glRotatef(-m.angle, 0.0f, 0.0f, 1.0f);
        glRotatef(-MOON_TILT, 1.0f, 0.0f, 0.0f);

        // World position (for the light direction)
        float a = m.angle * DEG2RAD;
        float lx = m.orbitR * cosf(a);
        float ly = m.orbitR * sinf(a) * cosf(MOON_TILT * DEG2RAD);
        float lz = m.orbitR * sinf(a) * sinf(MOON_TILT * DEG2RAD);
        Vec world = { pp.x + lx, pp.y + ly, lz };

        drawLitSphere(m.radius / UNIT, m.r, m.g, m.b, 12.0f, world);

        // Moon name when the planet is selected
        if (selectedPlanet == m.parent)
        {
            glDisable(GL_DEPTH_TEST);
            glColor3f(0.80f, 0.90f, 1.0f);
            glRasterPos3f((m.radius + 3.0f) / UNIT, (m.radius + 3.0f) / UNIT, 0.0f);
            for (const char* c = m.name; *c; c++)
                glutBitmapCharacter(GLUT_BITMAP_HELVETICA_10, *c);
            glEnable(GL_DEPTH_TEST);
        }

        glPopMatrix();
        glPopMatrix();

        (void)p;
    }
}

// ==========================================
// 2. ASTEROID BELT  (between Mars and Jupiter)
// ==========================================

struct Asteroid
{
    float a;        // distance (virtual pixels)
    float angle;    // degrees
    float speed;    // degrees per frame (at speed x1)
    float z;        // small height offset
    float shade;    // brightness
};

static std::vector<Asteroid> asteroids;
static const int ASTEROID_COUNT = 1400;

static unsigned int rngState = 12345u;

static float rnd01()
{
    rngState = rngState * 1664525u + 1013904223u;
    return static_cast<float>((rngState >> 8) & 0xFFFF) / 65535.0f;
}

static void initAsteroids()
{
    asteroids.clear();

    // Mars orbit = planets[3], Jupiter orbit = planets[4]
    float inner = planets[3].orbitRadius + 22.0f;
    float outer = planets[4].orbitRadius - 26.0f;

    for (int i = 0; i < ASTEROID_COUNT; i++)
    {
        Asteroid s;

        // More asteroids near the middle of the belt
        float t = (rnd01() + rnd01()) * 0.5f;

        s.a     = inner + (outer - inner) * t;
        s.angle = rnd01() * 360.0f;
        s.speed = 0.22f * powf(((inner + outer) * 0.5f) / s.a, 1.5f);
        s.z     = (rnd01() - 0.5f) * 8.0f;
        s.shade = 0.35f + rnd01() * 0.55f;

        asteroids.push_back(s);
    }
}

static void drawAsteroids()
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glPointSize(getZoom() > 1.6f ? 2.6f : 1.8f);

    glBegin(GL_POINTS);

    for (size_t i = 0; i < asteroids.size(); i++)
    {
        const Asteroid& s = asteroids[i];

        float rad = s.angle * DEG2RAD;

        float x = s.a * cosf(rad);
        float y = s.a * ORBIT_RATIO * sinf(rad);

        glColor4f(0.62f * s.shade, 0.55f * s.shade, 0.48f * s.shade, 0.95f);
        glVertex3f(x / UNIT, y / UNIT, s.z / UNIT);
    }

    glEnd();

    glDisable(GL_POINT_SMOOTH);
    glDisable(GL_BLEND);
}

// ==========================================
// 4. MEASURE DISTANCE
// ==========================================

// Real orbit radius of each planet in AU (used for the "real scale" distance)
static const float REAL_AU[PLANET_COUNT] =
{
    0.387f, 0.723f, 1.000f, 1.524f, 5.203f, 9.537f, 19.19f, 30.07f
};

static Vec realPosAU(int id)
{
    if (id < 0 || id >= PLANET_COUNT)
        return { 0.0f, 0.0f, 0.0f };

    float a = planets[id].angle * DEG2RAD;
    return { REAL_AU[id] * cosf(a), REAL_AU[id] * sinf(a), 0.0f };
}

int extrasPickBody(int mx, int my)
{
    int h = glutGet(GLUT_WINDOW_HEIGHT);

    GLint viewport[4];
    GLdouble projection[16];
    GLdouble modelview[16];

    glGetIntegerv(GL_VIEWPORT, viewport);
    glGetDoublev(GL_PROJECTION_MATRIX, projection);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    applyCameraTransform();
    glGetDoublev(GL_MODELVIEW_MATRIX, modelview);
    glPopMatrix();

    float clickY = static_cast<float>(h - my);

    int best = -1;
    float bestDist = 1.0e9f;

    for (int id = -2; id < PLANET_COUNT; id++)
    {
        if (id == -1)
            continue;

        Vec p = bodyPos(id);
        float radiusUnits = (id == -2) ? 40.0f : static_cast<float>(planets[id].radius);

        GLdouble sx, sy, sz, ex, ey, ez;

        if (gluProject(p.x / UNIT, p.y / UNIT, 0.0, modelview, projection, viewport,
                       &sx, &sy, &sz) != GL_TRUE)
            continue;

        gluProject(p.x / UNIT + radiusUnits / UNIT * 2.5f, p.y / UNIT, 0.0,
                   modelview, projection, viewport, &ex, &ey, &ez);

        float hit = static_cast<float>(fabs(ex - sx));
        if (hit < 9.0f)  hit = 9.0f;
        if (hit > 40.0f) hit = 40.0f;

        float dx = static_cast<float>(mx) - static_cast<float>(sx);
        float dy = clickY - static_cast<float>(sy);
        float dist = sqrtf(dx * dx + dy * dy);

        if (dist <= hit && dist < bestDist)
        {
            bestDist = dist;
            best = id;
        }
    }

    return best;
}

void extrasMeasureClick(int body)
{
    if (body == -1)
    {
        if (measureA != -1 && measureB != -1)
        {
            measureA = measureB = -1;
            extrasToast("Measure cleared - pick two bodies");
        }
        return;
    }

    if (measureA == -1 || (measureA != -1 && measureB != -1))
    {
        measureA = body;
        measureB = -1;

        char msg[96];
        snprintf(msg, sizeof(msg), "From: %s - now click another body", bodyName(body));
        extrasToast(msg);
    }
    else if (body != measureA)
    {
        measureB = body;
    }
}

static void drawMeasureWorld()
{
    if (!measureOn || measureA == -1)
        return;

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Marker rings around the picked bodies
    for (int k = 0; k < 2; k++)
    {
        int id = (k == 0) ? measureA : measureB;
        if (id == -1)
            continue;

        Vec p = bodyPos(id);
        float rad = ((id == -2) ? 40.0f : planets[id].radius) + 8.0f;

        glColor4f(1.0f, 0.85f, 0.25f, 0.95f);
        glLineWidth(2.0f);

        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 40; i++)
        {
            float a = 2.0f * PI_F * i / 40.0f;
            glVertex3f((p.x + rad * cosf(a)) / UNIT, (p.y + rad * sinf(a)) / UNIT, 0.0f);
        }
        glEnd();
    }

    if (measureB != -1)
    {
        Vec a = bodyPos(measureA);
        Vec b = bodyPos(measureB);

        // Dashed line between the two bodies
        glEnable(GL_LINE_STIPPLE);
        glLineStipple(2, 0x0F0F);
        glLineWidth(2.0f);
        glColor4f(1.0f, 0.85f, 0.25f, 0.95f);

        glBegin(GL_LINES);
        glVertex3f(a.x / UNIT, a.y / UNIT, 0.0f);
        glVertex3f(b.x / UNIT, b.y / UNIT, 0.0f);
        glEnd();

        glDisable(GL_LINE_STIPPLE);

        // Label in the middle
        Vec d = vsub(b, a);
        char label[48];
        snprintf(label, sizeof(label), "%.0f units", vlen(d));

        glColor3f(1.0f, 0.92f, 0.5f);
        glRasterPos3f((a.x + b.x) * 0.5f / UNIT, (a.y + b.y) * 0.5f / UNIT + 0.02f, 0.0f);

        for (const char* c = label; *c; c++)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
    }

    glLineWidth(1.0f);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}

// ==========================================
// Init / Update / World drawing
// ==========================================

void initExtras()
{
    initAsteroids();

    for (int i = 0; i < MOON_COUNT; i++)
        moons[i].angle = i * 57.0f;
}

void updateExtras()
{
    if (!isPaused())
    {
        float m = getSpeedMultiplier();

        for (int i = 0; i < MOON_COUNT; i++)
        {
            moons[i].angle = fmodf(moons[i].angle + moons[i].speed * m, 360.0f);
        }

        for (size_t i = 0; i < asteroids.size(); i++)
        {
            asteroids[i].angle = fmodf(asteroids[i].angle + asteroids[i].speed * m, 360.0f);
        }
    }

}

void drawExtrasWorld()
{
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    drawAsteroids();
    drawMoons();
    drawMeasureWorld();

    glEnable(GL_DEPTH_TEST);
}

// ==========================================
// Keyboard
// ==========================================

bool extrasKeyboard(unsigned char key)
{
    if (key == 'm' || key == 'M')
    {
        measureOn = !measureOn;
        measureA = measureB = -1;
        extrasToast(measureOn ? "Measure mode: click two bodies" : "Measure mode: OFF");
        return true;
    }

    return false;
}

// ==========================================
// HUD section (left panel, bottom)
// ==========================================

static void statusLine(float y, const char* label, const char* state, bool on)
{
    txt(35, y, label, GLUT_BITMAP_8_BY_13, 0.80f, 0.85f, 0.95f);

    if (on)
        txt(190, y, state, GLUT_BITMAP_8_BY_13, 0.20f, 1.0f, 0.50f);
    else
        txt(190, y, state, GLUT_BITMAP_8_BY_13, 0.55f, 0.60f, 0.70f);
}

void drawExtrasHUDSection()
{
    glColor4f(0.20f, 0.40f, 0.70f, 0.65f);
    glBegin(GL_LINES);
    glVertex2f(35.0f, 143.0f);
    glVertex2f(275.0f, 143.0f);
    glEnd();

    txt(35, 125, "MOUSE & TOOLS", GLUT_BITMAP_8_BY_13, 0.25f, 0.80f, 1.0f);
    txt(35, 107, "Drag : Rotate  R-Drag : Move", GLUT_BITMAP_8_BY_13, 0.80f, 0.85f, 0.95f);
    txt(35, 90, "Wheel : Zoom", GLUT_BITMAP_8_BY_13, 0.80f, 0.85f, 0.95f);
    statusLine(70, "M : Measure", measureOn ? "[ON]" : "[OFF]", measureOn);
}

// ==========================================
// Overlay (measure result, toast)
// ==========================================

void drawExtrasOverlay()
{
    int now = glutGet(GLUT_ELAPSED_TIME);

    begin2D();

    // ---- Measure mode banner ----
    if (measureOn)
    {
        box(300, 655, 640, 688, 0.03f, 0.05f, 0.12f, 0.92f, 1.0f, 0.85f, 0.25f);
        txtCentered(470, 666, "MEASURE MODE - click two bodies (Sun included)",
                    GLUT_BITMAP_HELVETICA_12, 1.0f, 0.90f, 0.45f);
    }

    // ---- Measure result ----
    if (measureOn && measureA != -1 && measureB != -1)
    {
        Vec a = bodyPos(measureA);
        Vec b = bodyPos(measureB);
        float simUnits = vlen(vsub(b, a));

        Vec ra = realPosAU(measureA);
        Vec rb = realPosAU(measureB);
        float au = vlen(vsub(rb, ra));
        float millionKm = au * 149.6f;

        char title[96], line1[96], line2[96];
        snprintf(title, sizeof(title), "%s  <->  %s", bodyName(measureA), bodyName(measureB));
        snprintf(line1, sizeof(line1), "In simulation: %.0f units", simUnits);
        snprintf(line2, sizeof(line2), "Real scale now: %.2f AU  (%.0f million km)", au, millionKm);

        box(280, 20, 720, 110, 0.03f, 0.05f, 0.12f, 0.93f, 1.0f, 0.85f, 0.25f);
        txtCentered(500, 88, title, GLUT_BITMAP_HELVETICA_18, 1.0f, 0.90f, 0.45f);
        txtCentered(500, 62, line1, GLUT_BITMAP_HELVETICA_12, 0.85f, 0.90f, 1.0f);
        txtCentered(500, 40, line2, GLUT_BITMAP_HELVETICA_12, 0.85f, 0.90f, 1.0f);
    }

    // ---- Toast ----
    if (now < toastUntil && toastText[0])
    {
        float w = static_cast<float>(glutBitmapLength(
            GLUT_BITMAP_HELVETICA_12, reinterpret_cast<const unsigned char*>(toastText)));

        float y = (measureOn && measureB != -1) ? 128.0f : 40.0f;

        box(500 - w * 0.5f - 16, y - 8, 500 + w * 0.5f + 16, y + 22,
            0.03f, 0.05f, 0.12f, 0.92f, 0.25f, 0.65f, 1.0f);
        txtCentered(500, y, toastText, GLUT_BITMAP_HELVETICA_12, 0.90f, 0.95f, 1.0f);
    }

    end2D();
}
