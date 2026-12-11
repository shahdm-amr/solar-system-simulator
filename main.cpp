#define _CRT_SECURE_NO_WARNINGS
#include <GL/freeglut.h>
#include <GL/glu.h>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <cstdio>
#include <string>

#include "planets.h"
#include "orbits.h"
#include "animation.h"
#include "transformation.h"
#include "vector3d.h"
#include "extras.h"
// ==========================================
// GLOBAL VARIABLES
// ==========================================

const int STAR_COUNT = 1500;
const float PI = 3.14159265f;

float aspect = 1000.0f / 700.0f;

float halfW = 1000.0f / 700.0f;
float halfH = 1.0f;

float starX[STAR_COUNT];
float starY[STAR_COUNT];
float starSize[STAR_COUNT];
float starBrightness[STAR_COUNT];
float starTwinkleSpeed[STAR_COUNT];
float starTwinkleOffset[STAR_COUNT];
// ==========================================
// DOUBLE CLICK VARIABLES
// ==========================================

int lastClickTime = 0;

int lastClickX = 0;
int lastClickY = 0;

int lastClickedPlanet = -1;

const int DOUBLE_CLICK_TIME = 350;
const int DOUBLE_CLICK_DISTANCE = 10;

// ==========================================
// PLANET SELECTION
// ==========================================

int selectedPlanet = -1;
float selectionPulse = 0.0f;
bool showPlanetInfo = true;
bool showHUD = false;
// ==========================================
// RANDOM FLOAT
// ==========================================

float randomFloat(float min, float max)
{
    return min + (max - min) *
        (static_cast<float>(rand()) / RAND_MAX);
}


// ==========================================
// INITIALIZE STARS
// ==========================================

void initializeBackground()
{
    srand(static_cast<unsigned int>(time(0)));

    for (int i = 0; i < STAR_COUNT; i++)
    {
        starX[i] = randomFloat(-1.0f, 1.0f);
        starY[i] = randomFloat(-1.0f, 1.0f);
        starSize[i] = randomFloat(1.0f, 3.0f);

        starBrightness[i] = randomFloat(0.35f, 1.0f);
        starTwinkleSpeed[i] = randomFloat(1.0f, 4.0f);
        starTwinkleOffset[i] = randomFloat(0.0f, 6.28f);
    }
}


// ==========================================
// BACKGROUND + NEBULA
// ==========================================

void drawBackground()
{
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);

    // ======================================
    // 1. Base Gradient
    // ======================================

    glDisable(GL_BLEND);

    glBegin(GL_QUADS);

    glColor3f(0.004f, 0.006f, 0.025f);
    glVertex2f(-halfW, -halfH);

    glColor3f(0.010f, 0.015f, 0.055f);
    glVertex2f(halfW, -halfH);

    glColor3f(0.015f, 0.020f, 0.075f);
    glVertex2f(halfW, halfH);

    glColor3f(0.006f, 0.010f, 0.040f);
    glVertex2f(-halfW, halfH);

    glEnd();


    // ======================================
    // 2. Nebula Rendering
    // ======================================

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


    // Soft cloud function
    auto drawNebula = [](float x, float y,
        float radiusX, float radiusY,
        float r, float g, float b,
        float alpha)
        {
            const int SEGMENTS = 100;

            glBegin(GL_TRIANGLE_FAN);

            // Center
            glColor4f(r, g, b, alpha);
            glVertex2f(x, y);

            // Outer edge
            glColor4f(r, g, b, 0.0f);

            for (int i = 0; i <= SEGMENTS; i++)
            {
                float angle =
                    2.0f * 3.14159265f * i / SEGMENTS;

                float px = x + cosf(angle) * radiusX;
                float py = y + sinf(angle) * radiusY;

                glVertex2f(px, py);
            }

            glEnd();
        };


    // ======================================
    // 3. BLUE NEBULA - LEFT
    // ======================================

    drawNebula(
        -halfW * 0.60f,
        halfH * 0.25f,
        halfW * 0.75f,
        halfH * 0.65f,
        0.04f, 0.12f, 0.50f,
        0.22f
    );

    drawNebula(
        -halfW * 0.45f,
        halfH * 0.38f,
        halfW * 0.48f,
        halfH * 0.38f,
        0.08f, 0.22f, 0.75f,
        0.18f
    );

    drawNebula(
        -halfW * 0.75f,
        -halfH * 0.15f,
        halfW * 0.42f,
        halfH * 0.55f,
        0.02f, 0.18f, 0.48f,
        0.16f
    );


    // ======================================
    // 4. PURPLE NEBULA - RIGHT
    // ======================================

    drawNebula(
        halfW * 0.55f,
        -halfH * 0.25f,
        halfW * 0.70f,
        halfH * 0.65f,
        0.30f, 0.06f, 0.48f,
        0.23f
    );

    drawNebula(
        halfW * 0.40f,
        -halfH * 0.40f,
        halfW * 0.48f,
        halfH * 0.42f,
        0.45f, 0.10f, 0.60f,
        0.20f
    );

    drawNebula(
        halfW * 0.75f,
        halfH * 0.20f,
        halfW * 0.40f,
        halfH * 0.55f,
        0.22f, 0.08f, 0.42f,
        0.16f
    );


    // ======================================
    // 5. CYAN NEBULA
    // ======================================

    drawNebula(
        halfW * 0.05f,
        halfH * 0.65f,
        halfW * 0.55f,
        halfH * 0.42f,
        0.02f, 0.35f, 0.55f,
        0.18f
    );

    drawNebula(
        -halfW * 0.15f,
        halfH * 0.50f,
        halfW * 0.35f,
        halfH * 0.30f,
        0.05f, 0.28f, 0.65f,
        0.15f
    );


    // ======================================
    // 6. PINK / MAGENTA ACCENT
    // ======================================

    drawNebula(
        halfW * 0.30f,
        halfH * 0.05f,
        halfW * 0.32f,
        halfH * 0.38f,
        0.40f, 0.08f, 0.40f,
        0.12f
    );


    // ======================================
    // 7. Restore
    // ======================================

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}

// ==========================================
// DRAW STARS
// ==========================================

void drawStars()
{
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glEnable(GL_POINT_SMOOTH);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Current time for animation
    float time = glutGet(GLUT_ELAPSED_TIME) * 0.001f;

    for (int i = 0; i < STAR_COUNT; i++)
    {
        // Twinkling effect
        float twinkle =
            0.5f + 0.5f * sinf(
                time * starTwinkleSpeed[i] +
                starTwinkleOffset[i]
            );

        // Minimum brightness so stars never disappear
        float brightness =
            starBrightness[i] * (0.3f + 0.7f * twinkle);

        glColor4f(
            brightness,
            brightness,
            brightness,
            brightness
        );

        // Point size must be outside glBegin/glEnd
        glPointSize(starSize[i]);

        glBegin(GL_POINTS);

        glVertex2f(
            starX[i] * halfW,
            starY[i] * halfH
        );

        glEnd();
    }

    glDisable(GL_BLEND);
    glDisable(GL_POINT_SMOOTH);
}
// ==========================================
// TEXT DRAWING
// ==========================================

void drawText(float x, float y, const char* text)
{
    glRasterPos2f(x, y);

    for (int i = 0; text[i] != '\0'; i++)
    {
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, text[i]);
    }
}

// ==========================================
// HUD
// ==========================================

void drawHUD()
{
    if (!showHUD)
        return;

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


    // ======================================
    // 1. HUD Projection
    // ======================================

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();

    gluOrtho2D(0, 1000, 0, 700);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();


    // ======================================
    // 2. Panel Dimensions
    // ======================================

    float panelX = 20.0f;
    float panelY = 55.0f;

    float panelW = 290.0f;
    float panelH = 625.0f;


    // ======================================
    // 3. Panel Background
    // ======================================

    glColor4f(
        0.008f,
        0.015f,
        0.055f,
        0.94f
    );

    glBegin(GL_QUADS);

    glVertex2f(panelX, panelY);
    glVertex2f(panelX + panelW, panelY);

    glVertex2f(panelX + panelW, panelY + panelH);
    glVertex2f(panelX, panelY + panelH);

    glEnd();


    // ======================================
    // 4. Panel Border
    // ======================================

    glColor4f(
        0.25f,
        0.55f,
        0.95f,
        0.85f
    );

    glLineWidth(1.5f);

    glBegin(GL_LINE_LOOP);

    glVertex2f(panelX, panelY);
    glVertex2f(panelX + panelW, panelY);

    glVertex2f(panelX + panelW, panelY + panelH);
    glVertex2f(panelX, panelY + panelH);

    glEnd();


    // ======================================
    // 5. Text Helper
    // ======================================

    auto drawText = [](float x, float y,
        const char* text,
        void* font,
        float r, float g, float b)
        {
            glColor3f(r, g, b);

            glRasterPos2f(x, y);

            for (const char* c = text; *c != '\0'; c++)
            {
                glutBitmapCharacter(font, *c);
            }
        };


    // ======================================
    // 6. Divider Helper
    // ======================================

    auto drawDivider = [](float y)
        {
            glColor4f(
                0.20f,
                0.40f,
                0.70f,
                0.65f
            );

            glBegin(GL_LINES);

            glVertex2f(35.0f, y);
            glVertex2f(275.0f, y);

            glEnd();
        };


    // ======================================
    // HEADER
    // ======================================

    drawText(
        35, 650,
        "SOLAR SYSTEM",
        GLUT_BITMAP_HELVETICA_18,
        0.30f, 0.75f, 1.0f
    );

    drawText(
        35, 630,
        "Planetary Simulation",
        GLUT_BITMAP_8_BY_13,
        0.65f, 0.75f, 0.90f
    );

    drawDivider(615);


    // ======================================
    // SYSTEM STATUS
    // ======================================

    drawText(
        35, 590,
        "SYSTEM STATUS",
        GLUT_BITMAP_8_BY_13,
        0.25f, 0.80f, 1.0f
    );


    // Animation Status

    if (isPaused())
    {
        drawText(
            35, 570,
            "Animation: PAUSED",
            GLUT_BITMAP_8_BY_13,
            1.0f, 0.65f, 0.20f
        );
    }
    else
    {
        drawText(
            35, 570,
            "Animation: RUNNING",
            GLUT_BITMAP_8_BY_13,
            0.20f, 1.0f, 0.50f
        );
    }


    // Speed

    char speedText[100];

    sprintf(
        speedText,
        "Speed: %.2fx",
        getSpeedMultiplier()
    );

    drawText(
        35, 550,
        speedText,
        GLUT_BITMAP_8_BY_13,
        0.85f, 0.90f, 1.0f
    );


    // Zoom

    char zoomText[100];

    sprintf(
        zoomText,
        "Zoom: %.2fx",
        getZoom()
    );

    drawText(
        35, 530,
        zoomText,
        GLUT_BITMAP_8_BY_13,
        0.85f, 0.90f, 1.0f
    );

    // Camera Angle
    char angleText[100];

    sprintf(
        angleText,
        "Tilt: %.0f  Rot: %.0f  FOV: %.0f",
        getTilt(),
        fmodf(getRotation(), 360.0f),
        getFOV()
    );

    drawText(
        35, 510,
        angleText,
        GLUT_BITMAP_8_BY_13,
        0.85f, 0.90f, 1.0f
    );


    // ======================================
    // Selected Planet
    // ======================================

    char selectedText[100];

    if (selectedPlanet >= 0 &&
        selectedPlanet < PLANET_COUNT)
    {
        sprintf(
            selectedText,
            "Selected: %s",
            planets[selectedPlanet].name
        );
    }
    else
    {
        sprintf(
            selectedText,
            "Selected: None"
        );
    }

    drawText(
        35, 490,
        selectedText,
        GLUT_BITMAP_8_BY_13,
        1.0f, 0.85f, 0.30f
    );



    drawDivider(475);


    // ======================================
    // CAMERA CONTROLS
    // ======================================

    drawText(
        35, 455,
        "CAMERA CONTROLS",
        GLUT_BITMAP_8_BY_13,
        0.25f, 0.80f, 1.0f
    );


    drawText(
        35, 435,
        "Arrow Keys : Rotate",
        GLUT_BITMAP_8_BY_13,
        0.80f, 0.85f, 0.95f
    );

    drawText(
        35, 415,
        "W A S D : Move",
        GLUT_BITMAP_8_BY_13,
        0.80f, 0.85f, 0.95f
    );

    drawText(
        35, 395,
        "Z / X : Zoom   [ / ] : FOV",
        GLUT_BITMAP_8_BY_13,
        0.80f, 0.85f, 0.95f
    );

    drawText(
        35, 375,
        "Click : Select   1/2/3 : View",
        GLUT_BITMAP_8_BY_13,
        0.80f, 0.85f, 0.95f
    );

    drawText(
        35, 355,
        "Double Click : Focus",
        GLUT_BITMAP_8_BY_13,
        0.80f, 0.85f, 0.95f
    );


    drawDivider(340);


    // ======================================
    // SYSTEM CONTROLS
    // ======================================

    drawText(
        35, 320,
        "SYSTEM CONTROLS",
        GLUT_BITMAP_8_BY_13,
        0.25f, 0.80f, 1.0f
    );


    drawText(
        35, 300,
        "H : Toggle HUD",
        GLUT_BITMAP_8_BY_13,
        0.80f, 0.85f, 0.95f
    );

    drawText(
        35, 280,
        "P / Space : Pause / Resume",
        GLUT_BITMAP_8_BY_13,
        0.80f, 0.85f, 0.95f
    );

    drawText(
        35, 260,
        "+ / - : Speed",
        GLUT_BITMAP_8_BY_13,
        0.80f, 0.85f, 0.95f
    );

    drawText(
        35, 240,
        "N / B : Next / Previous",
        GLUT_BITMAP_8_BY_13,
        0.80f, 0.85f, 0.95f
    );

    drawText(
        35, 220,
        "F : Focus Selected",
        GLUT_BITMAP_8_BY_13,
        0.80f, 0.85f, 0.95f
    );

    drawText(
        35, 200,
        "R : Reset",
        GLUT_BITMAP_8_BY_13,
        0.80f, 0.85f, 0.95f
    );

    drawText(
        35, 180,
        "ESC : Deselect",
        GLUT_BITMAP_8_BY_13,
        0.80f, 0.85f, 0.95f
    );

    drawText(
        35, 160,
        "Q : Exit",
        GLUT_BITMAP_8_BY_13,
        0.30f, 0.75f, 1.0f
    );

    drawExtrasHUDSection();



    // ======================================
    // RESTORE OPENGL
    // ======================================

    glPopMatrix();

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_BLEND);
}
// ==========================================
// VECTOR HELPERS
// ==========================================

// Planet position as a Vector3D (scene units)
Vector3D getPlanetPosition(int i)
{
    float px, py;
    getOrbitPosition(planets[i], planets[i].angle, px, py);
    return Vector3D(px / 500.0f, py / 500.0f, 0.0f);
}

// Velocity = (position after one frame of movement) - (current position)
Vector3D getPlanetVelocity(int i)
{
    float nx, ny;
    float step = planets[i].speed * getSpeedMultiplier();   // degrees per frame
    getOrbitPosition(planets[i], planets[i].angle + step, nx, ny);
    Vector3D next(nx / 500.0f, ny / 500.0f, 0.0f);
    return next - getPlanetPosition(i);
}

// ==========================================
// SELECTED PLANET INFO PANEL
// ==========================================

void drawPlanetInfoPanel()
{
    if (selectedPlanet == -1 || !showPlanetInfo)
        return;

    const Planet& p = planets[selectedPlanet];

    // Screen coordinates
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

    // ======================================
    // PANEL BACKGROUND
    // ======================================

    glColor4f(0.025f, 0.045f, 0.12f, 0.92f);

    glBegin(GL_QUADS);

    glVertex2f(670, 250);
    glVertex2f(975, 250);
    glVertex2f(975, 660);
    glVertex2f(670, 660);

    glEnd();

    // ======================================
    // PANEL BORDER
    // ======================================

    glColor4f(0.2f, 0.65f, 1.0f, 0.9f);

    glLineWidth(2.0f);

    glBegin(GL_LINE_LOOP);

    glVertex2f(670, 250);
    glVertex2f(975, 250);
    glVertex2f(975, 660);
    glVertex2f(670, 660);

    glEnd();

    // ======================================
    // CLOSE BUTTON
    // ======================================

    glColor4f(0.8f, 0.15f, 0.25f, 0.9f);

    glBegin(GL_QUADS);

    glVertex2f(935, 620);
    glVertex2f(960, 620);
    glVertex2f(960, 645);
    glVertex2f(935, 645);

    glEnd();

    // X
    glColor3f(1.0f, 1.0f, 1.0f);

    glLineWidth(2.0f);

    glBegin(GL_LINES);

    glVertex2f(942, 627);
    glVertex2f(953, 638);

    glVertex2f(953, 627);
    glVertex2f(942, 638);

    glEnd();

    // ======================================
    // PLANET NAME
    // ======================================

    glColor3f(0.4f, 0.85f, 1.0f);

    glRasterPos2f(700, 615);

    const char* title = p.name;

    while (*title)
    {
        glutBitmapCharacter(
            GLUT_BITMAP_HELVETICA_18,
            *title
        );

        title++;
    }

    // ======================================
    // PLANET SYMBOL
    // ======================================

    glColor3f(p.r, p.g, p.b);

    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(820, 560);

    for (int i = 0; i <= 360; i += 5)
    {
        float a = i * PI / 180.0f;

        glVertex2f(
            820 + 35 * cosf(a),
            560 + 35 * sinf(a)
        );
    }

    glEnd();

    // Planet outline
    glColor3f(0.7f, 0.9f, 1.0f);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i <= 360; i += 5)
    {
        float a = i * PI / 180.0f;

        glVertex2f(
            820 + 35 * cosf(a),
            560 + 35 * sinf(a)
        );
    }

    glEnd();

    // ======================================
    // INFORMATION
    // ======================================

    glColor3f(0.85f, 0.9f, 1.0f);

    char info[100];

    // Radius
    sprintf(info, "Radius: %d units", p.radius);

    glRasterPos2f(700, 500);

    for (int i = 0; info[i]; i++)
        glutBitmapCharacter(GLUT_BITMAP_9_BY_15, info[i]);

    // Orbit
    sprintf(info, "Orbit Distance: %d units", p.orbitRadius);

    glRasterPos2f(700, 465);

    for (int i = 0; info[i]; i++)
        glutBitmapCharacter(GLUT_BITMAP_9_BY_15, info[i]);

    // Speed
    sprintf(info, "Speed: %.3f", p.speed);

    glRasterPos2f(700, 430);

    for (int i = 0; info[i]; i++)
        glutBitmapCharacter(GLUT_BITMAP_9_BY_15, info[i]);

    // Angle
    sprintf(info, "Angle: %.1f degrees", p.angle);

    glRasterPos2f(700, 395);

    for (int i = 0; info[i]; i++)
        glutBitmapCharacter(GLUT_BITMAP_9_BY_15, info[i]);

    // Rings
    glRasterPos2f(700, 360);

    const char* ringText =
        p.hasRings ? "Rings: Yes" : "Rings: No";

    for (int i = 0; ringText[i]; i++)
        glutBitmapCharacter(GLUT_BITMAP_9_BY_15, ringText[i]);
    // ======================================
// VECTOR INFO
// ======================================

    Vector3D pos = getPlanetPosition(selectedPlanet);
    Vector3D sun(0, 0, 0);
    Vector3D vel = getPlanetVelocity(selectedPlanet);
    Vector3D dir = vel.normalized();

    sprintf(info, "Dist to Sun: %.3f", distanceBetween(pos, sun));
    glRasterPos2f(700, 325);
    for (int i = 0; info[i]; i++)
        glutBitmapCharacter(GLUT_BITMAP_9_BY_15, info[i]);

    sprintf(info, "Dir: (%.2f, %.2f)", dir.x, dir.y);
    glRasterPos2f(700, 290);
    for (int i = 0; info[i]; i++)
        glutBitmapCharacter(GLUT_BITMAP_9_BY_15, info[i]);
    // ======================================
    // RESTORE
    // ======================================

    glLineWidth(1.0f);

    glDisable(GL_BLEND);

    glEnable(GL_DEPTH_TEST);

    glPopMatrix();

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);
}

// ==========================================
// DISPLAY
// ==========================================

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // --------------------------------------------------
    // PASS 1: SCREEN-SPACE BACKGROUND + STARS
    // Keep these independent from the 3D camera.
    // --------------------------------------------------
    glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(-halfW, halfW, -halfH, halfH, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    drawBackground();
    drawStars();
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();

    // Clear depth so the background pass cannot affect the 3D scene.
    glClear(GL_DEPTH_BUFFER_BIT);

    // --------------------------------------------------
    // PASS 2: PERSPECTIVE SOLAR SYSTEM SCENE
    // --------------------------------------------------
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(getFOV(), aspect, 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();


    glPushMatrix();
    applyCameraTransform();

    // ======================================
    // Orbits
    // ======================================

    drawAllOrbits();

    // ======================================
    // Sun + Planets
    // ======================================

    drawSolarSystemBodies();

    // Moons, asteroid belt, trails, measure line
    drawExtrasWorld();

    // ==========================================
    // SELECTED PLANET HIGHLIGHT
    // ==========================================

    if (selectedPlanet != -1)
    {
        drawPlanetHighlight(
            planets[selectedPlanet],
            (sinf(selectionPulse) + 1.0f) / 2.0f
        );
    }

    // ======================================
    // Planet Labels
    // ======================================

    drawPlanetLabels();

    glPopMatrix();

    // ======================================
    // HUD
    // ======================================

    if (showHUD)
    {
        drawHUD();
    }

    // ==========================================
    // PLANET INFO PANEL
    // ==========================================

    drawPlanetInfoPanel();

    // Measure result, demo banner, toast messages
    drawExtrasOverlay();

    glutSwapBuffers();
}

// ==========================================
// PLANET SELECTION
// ==========================================

int selectPlanetAtPosition(int mouseX, int mouseY)
{
    // Project planet centers through the exact current camera matrices.
    // This makes mouse selection reliable with perspective, tilt, zoom and pan.
    int windowWidth = glutGet(GLUT_WINDOW_WIDTH);
    int windowHeight = glutGet(GLUT_WINDOW_HEIGHT);
    GLint viewport[4];
    GLdouble projection[16];
    GLdouble modelview[16];

    glGetIntegerv(GL_VIEWPORT, viewport);
    glGetDoublev(GL_PROJECTION_MATRIX, projection);
    glGetDoublev(GL_MODELVIEW_MATRIX, modelview);

    // Temporarily build the same 3D camera matrix used by display().
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    applyCameraTransform();
    glGetDoublev(GL_MODELVIEW_MATRIX, modelview);

    int closestPlanet = -1;
    float closestDistance = 1.0e9f;
    const float clickY = (float)(windowHeight - mouseY);

    for (int i = 0; i < PLANET_COUNT; ++i)
    {
        float px, py;
        getOrbitPosition(planets[i], planets[i].angle, px, py);
        px /= 500.0f;
        py /= 500.0f;

        GLdouble screenX, screenY, screenZ;
        if (gluProject(px, py, 0.0, modelview, projection, viewport,
            &screenX, &screenY, &screenZ) != GL_TRUE)
            continue;

        // Estimate the visible radius by projecting a point beside the planet.
        GLdouble edgeX, edgeY, edgeZ;
        float worldRadius = (planets[i].radius / 500.0f) * 2.5f;
        gluProject(px + worldRadius, py, 0.0, modelview, projection, viewport,
            &edgeX, &edgeY, &edgeZ);
        float hitRadius = (float)fabs(edgeX - screenX);
        if (hitRadius < 9.0f) hitRadius = 9.0f;
        if (hitRadius > 28.0f) hitRadius = 28.0f;

        float dx = (float)mouseX - (float)screenX;
        float dy = clickY - (float)screenY;
        float distance = sqrtf(dx * dx + dy * dy);

        if (distance <= hitRadius && distance < closestDistance)
        {
            closestDistance = distance;
            closestPlanet = i;
        }
    }

    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    return closestPlanet;
}

// ==========================================
// MOUSE CLICK
// ==========================================

void mouseSelect(int button, int state, int x, int y)
{
    // Only Left Mouse Button
    if (button != GLUT_LEFT_BUTTON ||
        state != GLUT_DOWN)
    {
        return;
    }


    // ======================================
    // 1. Convert Mouse Coordinates
    // ======================================

    int windowWidth =
        glutGet(GLUT_WINDOW_WIDTH);

    int windowHeight =
        glutGet(GLUT_WINDOW_HEIGHT);

    float panelX =
        (float)x / windowWidth * 1000.0f;

    float panelY =
        (1.0f - (float)y / windowHeight)
        * 700.0f;


    // ======================================
    // 2. Close Planet Info Panel
    // ======================================

    if (selectedPlanet != -1 &&
        showPlanetInfo)
    {
        if (panelX >= 935 &&
            panelX <= 960 &&
            panelY >= 620 &&
            panelY <= 645)
        {
            selectedPlanet = -1;

            showPlanetInfo = false;

            stopCameraFocus();

            lastClickedPlanet = -1;

            glutPostRedisplay();

            return;
        }
    }


    // ======================================
    // Measure mode: pick two bodies
    // ======================================

    if (extrasMeasureActive())
    {
        extrasMeasureClick(extrasPickBody(x, y));

        glutPostRedisplay();

        return;
    }


    // ======================================
    // 3. Detect Clicked Planet
    // ======================================

    int clickedPlanet =
        selectPlanetAtPosition(x, y);


    // ======================================
    // 4. Detect Double Click
    // ======================================

    int currentTime =
        glutGet(GLUT_ELAPSED_TIME);

    bool isDoubleClick = false;

    if (clickedPlanet != -1 &&
        clickedPlanet == lastClickedPlanet)
    {
        if ((currentTime - lastClickTime)
            <= DOUBLE_CLICK_TIME &&
            abs(x - lastClickX)
            <= DOUBLE_CLICK_DISTANCE &&
            abs(y - lastClickY)
            <= DOUBLE_CLICK_DISTANCE)
        {
            isDoubleClick = true;
        }
    }


    // ======================================
    // 5. Update Click Information
    // ======================================

    lastClickTime = currentTime;

    lastClickX = x;
    lastClickY = y;

    lastClickedPlanet = clickedPlanet;


    // ======================================
    // 6. Select Planet
    // ======================================

    if (clickedPlanet != -1)
    {
        selectedPlanet = clickedPlanet;

        showPlanetInfo = true;

        selectionPulse = 0.0f;


        // Calculate Planet Position

        float planetX, planetY;
        getOrbitPosition(
            planets[selectedPlanet],
            planets[selectedPlanet].angle,
            planetX,
            planetY
        );


        // Convert to Scene Coordinates

        planetX /= 500.0f;
        planetY /= 500.0f;


        // ==================================
        // 7. Camera Focus
        // ==================================

        if (isDoubleClick)
        {
            focusOnPlanet(
                planetX,
                planetY,
                2.5f
            );

            printf(
                "Double Click: %s\n",
                planets[selectedPlanet].name
            );
        }
        else
        {
            focusOnPlanet(
                planetX,
                planetY,
                1.8f
            );
        }


        // Print Selected Planet

        printf(
            "Selected Planet: %s\n",
            planets[selectedPlanet].name
        );
    }


    // ======================================
    // 8. Click Outside Planets
    // ======================================

    else
    {
        selectedPlanet = -1;

        showPlanetInfo = false;

        stopCameraFocus();

        lastClickedPlanet = -1;
    }


    // ======================================
    // 9. Refresh Screen
    // ======================================

    glutPostRedisplay();
}


// ==========================================
// MOUSE: DRAG + WHEEL
// ==========================================
// Left drag  = rotate the camera
// Right drag = move the scene
// Wheel      = zoom
// A left click without dragging selects a planet.

static bool leftDown = false;
static bool rightDown = false;
static bool mouseDragged = false;

static int mouseLastX = 0;
static int mouseLastY = 0;
static int mousePressX = 0;
static int mousePressY = 0;

void mouseClick(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            leftDown = true;
            mouseDragged = false;

            mousePressX = x;
            mousePressY = y;
        }
        else
        {
            if (leftDown && !mouseDragged)
                mouseSelect(GLUT_LEFT_BUTTON, GLUT_DOWN, x, y);

            leftDown = false;
        }
    }
    else if (button == GLUT_RIGHT_BUTTON)
    {
        rightDown = (state == GLUT_DOWN);
    }

    mouseLastX = x;
    mouseLastY = y;
}

void mouseMotion(int x, int y)
{
    int dx = x - mouseLastX;
    int dy = y - mouseLastY;

    if (leftDown)
    {
        if (!mouseDragged &&
            (abs(x - mousePressX) > 4 || abs(y - mousePressY) > 4))
        {
            mouseDragged = true;
        }

        if (mouseDragged)
        {
            stopCameraFocus();
            rotateCameraBy(dx * 0.35f, dy * 0.30f);
        }
    }
    else if (rightDown)
    {
        stopCameraFocus();
        panByPixels((float)dx, (float)dy, glutGet(GLUT_WINDOW_HEIGHT));
    }

    mouseLastX = x;
    mouseLastY = y;

    glutPostRedisplay();
}

void mouseWheel(int wheel, int direction, int x, int y)
{
    (void)wheel;
    (void)x;
    (void)y;

    if (direction > 0)
        zoomIn();
    else if (direction < 0)
        zoomOut();

    glutPostRedisplay();
}


// ==========================================
// ANIMATION TIMER
// ==========================================

void timer(int value)
{
    updateAnimation();

    // Moons, asteroids, demo tour
    updateExtras();

    // Update smooth camera movement
    updateCameraFocus();

    // Update selected planet highlight
    if (selectedPlanet != -1)
    {
        selectionPulse += 0.05f;

        if (selectionPulse >= 6.28318f)
            selectionPulse = 0.0f;
    }

    glutPostRedisplay();

    glutTimerFunc(16, timer, 0);
}

// ==========================================
// Navigate to Next Planet
// ==========================================

void selectNextPlanet()
{
    if (selectedPlanet == -1)
        selectedPlanet = 0;
    else
        selectedPlanet++;

    if (selectedPlanet >= PLANET_COUNT)
        selectedPlanet = 0;

    showPlanetInfo = true;
    selectionPulse = 0.0f;

    float planetX, planetY;
    getOrbitPosition(
        planets[selectedPlanet],
        planets[selectedPlanet].angle,
        planetX,
        planetY
    );

    planetX /= 500.0f;
    planetY /= 500.0f;

    focusOnPlanet(planetX, planetY, 1.8f);

    printf("Selected Planet: %s\n",
        planets[selectedPlanet].name);

    glutPostRedisplay();
}

// ==========================================
// Navigate to Previous Planet
// ==========================================

void selectPreviousPlanet()
{
    if (selectedPlanet == -1)
        selectedPlanet = PLANET_COUNT - 1;
    else
        selectedPlanet--;

    if (selectedPlanet < 0)
        selectedPlanet = PLANET_COUNT - 1;

    showPlanetInfo = true;
    selectionPulse = 0.0f;

    float planetX, planetY;
    getOrbitPosition(
        planets[selectedPlanet],
        planets[selectedPlanet].angle,
        planetX,
        planetY
    );

    planetX /= 500.0f;
    planetY /= 500.0f;

    focusOnPlanet(planetX, planetY, 1.8f);

    printf("Selected Planet: %s\n",
        planets[selectedPlanet].name);

    glutPostRedisplay();
}

// ==========================================
// KEYBOARD
// ==========================================

void keyboard(unsigned char key, int x, int y)
{
    // Extra feature: M = measure distance
    if (extrasKeyboard(key))
    {
        glutPostRedisplay();
        return;
    }

    switch (key)
    {
        // Animation
    case 'p':
    case 'P':
    case ' ':
        togglePause();
        break;

    case '+':
    case '=':
        speedUp();
        break;

    case '-':
    case '_':
        slowDown();
        break;

        // Reset
    case 'r':
    case 'R':
        resetSpeed();
        resetCamera();

        selectedPlanet = -1;
        showPlanetInfo = false;
        selectionPulse = 0.0f;
        break;

        // Zoom
    case 'z':
    case 'Z':
        zoomIn();
        break;

    case 'x':
    case 'X':
        zoomOut();
        break;

        // Camera Movement
    case 'w':
    case 'W':
        panUp();
        break;

    case 's':
    case 'S':
        panDown();
        break;

    case 'a':
    case 'A':
        panLeft();
        break;

    case 'd':
    case 'D':
        panRight();
        break;

        // Next Planet
    case 'n':
    case 'N':
        selectNextPlanet();
        break;

        // Previous Planet
    case 'b':
    case 'B':
        selectPreviousPlanet();
        break;

        // Focus on Selected Planet
    case 'f':
    case 'F':
        if (selectedPlanet != -1)
        {
            float planetX, planetY;

            getOrbitPosition(
                planets[selectedPlanet],
                planets[selectedPlanet].angle,
                planetX,
                planetY
            );

            planetX /= 500.0f;
            planetY /= 500.0f;

            focusOnPlanet(planetX, planetY, 1.8f);
        }
        break;

        // Deselect Planet
    case 27:
        selectedPlanet = -1;
        showPlanetInfo = false;
        stopCameraFocus();
        break;

        // Exit
    case 'q':
    case 'Q':
        exit(0);
        break;

    case 'h':
    case 'H':
        showHUD = !showHUD;
        break;

        // Field Of View
    case '[':
        decreaseFOV();
        break;

    case ']':
        increaseFOV();
        break;

        // Camera Presets
    case '1':
        setCameraView(0.0f, 38.0f);
        break;

    case '2':
        setCameraView(0.0f, 60.0f);
        break;

    case '3':
        setCameraView(0.0f, 0.0f);
        break;
        // Vector Info (Dot / Cross) in Console
    case 'v':
    case 'V':
        if (selectedPlanet != -1)
        {
            Vector3D pos = getPlanetPosition(selectedPlanet);
            Vector3D vel = getPlanetVelocity(selectedPlanet);
            Vector3D earth = getPlanetPosition(2);   // Earth = index 2

            Vector3D normal = cross(pos, vel);   // orbit normal
            float d = dot(pos, vel);

            printf("Planet: %s\n", planets[selectedPlanet].name);
            printf("Position : (%.3f, %.3f, %.3f)\n", pos.x, pos.y, pos.z);
            printf("Distance : %.3f\n", pos.length());
            printf("Velocity : (%.4f, %.4f, %.4f), speed = %.4f\n",
                vel.x, vel.y, vel.z, vel.length());
            printf("Dot(pos, vel)   = %.5f\n", d);
            printf("Cross(pos, vel) = (%.4f, %.4f, %.4f)\n",
                normal.x, normal.y, normal.z);
            printf("Angle to Earth  = %.1f deg\n",
                angleBetween(pos, earth));
            printf("---------------------------\n");
        }
        break;
    }

    glutPostRedisplay();
}

// ==========================================
// SPECIAL KEYBOARD
// ==========================================

void specialKeyboard(int key, int x, int y)
{
    switch (key)
    {
    case GLUT_KEY_LEFT:
        rotateCameraLeft();
        break;

    case GLUT_KEY_RIGHT:
        rotateCameraRight();
        break;

    case GLUT_KEY_UP:
        rotateCameraUp();
        break;

    case GLUT_KEY_DOWN:
        rotateCameraDown();
        break;
    }

    glutPostRedisplay();
}


// ==========================================
// WINDOW RESIZE - 3D PERSPECTIVE
// ==========================================

void reshape(int width, int height)
{
    if (height == 0)
        height = 1;

    glViewport(0, 0, width, height);

    aspect = (float)width / (float)height;

    if (aspect >= 1.0f)
    {
        halfW = aspect;
        halfH = 1.0f;
    }
    else
    {
        halfW = 1.0f;
        halfH = 1.0f / aspect;
    }

    // ======================================
    // Perspective Projection
    // ======================================

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluPerspective(
        getFOV(),
        aspect,
        0.1f,
        100.0f
    );

    glMatrixMode(GL_MODELVIEW);

    glLoadIdentity();
}

// ==========================================
// MAIN
// ==========================================

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH | GLUT_MULTISAMPLE);

    glutInitWindowSize(1000, 700);

    glutInitWindowPosition(100, 50);

    glutCreateWindow("Solar System Simulator");

    // OpenGL Settings
    glEnable(GL_DEPTH_TEST);

    glDepthFunc(GL_LEQUAL);

    glClearColor(
        0.01f,
        0.012f,
        0.095f,
        1.0f
    );

    // Initialize Stars
    initializeBackground();
    initExtras();

    // Callbacks
    glutDisplayFunc(display);

    glutReshapeFunc(reshape);

    glutKeyboardFunc(keyboard);

    glutSpecialFunc(specialKeyboard);

    glutMouseFunc(mouseClick);

    glutMotionFunc(mouseMotion);

    glutMouseWheelFunc(mouseWheel);

    glutTimerFunc(16, timer, 0);

    // Start
    glutMainLoop();

    return 0;
}

