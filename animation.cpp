#include "animation.h"
#include "planets.h"

#include <cmath>

// ==========================================
// Animation Variables
// ==========================================

static bool paused = false;

static float speedMultiplier = 0.40f;

static const float MIN_SPEED = 0.05f;
static const float MAX_SPEED = 5.0f;

static const float DEFAULT_SPEED = 0.40f;

// ==========================================
// Update Animation
// ==========================================

void updateAnimation()
{
    if (paused)
        return;

    for (int i = 0; i < PLANET_COUNT; i++)
    {
        // ==================================
        // Orbit Movement
        // ==================================

        planets[i].angle +=
            planets[i].speed * speedMultiplier;

        // ==================================
        // Planet Rotation
        // ==================================

        planets[i].rotation +=
            (i + 1) * 0.5f * speedMultiplier;

        // ==================================
        // Normalize Orbit Angle
        // ==================================

        planets[i].angle =
            fmodf(planets[i].angle, 360.0f);

        if (planets[i].angle < 0.0f)
        {
            planets[i].angle += 360.0f;
        }

        // ==================================
        // Normalize Rotation Angle
        // ==================================

        planets[i].rotation =
            fmodf(planets[i].rotation, 360.0f);

        if (planets[i].rotation < 0.0f)
        {
            planets[i].rotation += 360.0f;
        }
    }
}

// ==========================================
// Pause / Resume
// ==========================================

void togglePause()
{
    paused = !paused;
}

// ==========================================
// Speed Up
// ==========================================

void speedUp()
{
    speedMultiplier *= 1.25f;

    if (speedMultiplier > MAX_SPEED)
    {
        speedMultiplier = MAX_SPEED;
    }
}

// ==========================================
// Slow Down
// ==========================================

void slowDown()
{
    speedMultiplier /= 1.25f;

    if (speedMultiplier < MIN_SPEED)
    {
        speedMultiplier = MIN_SPEED;
    }
}

// ==========================================
// Reset Speed
// ==========================================

void resetSpeed()
{
    speedMultiplier = DEFAULT_SPEED;
}

// ==========================================
// Get Pause Status
// ==========================================

bool isPaused()
{
    return paused;
}

// ==========================================
// Get Speed
// ==========================================

float getSpeedMultiplier()
{
    return speedMultiplier;
}

// ==========================================
// Reset Animation
// ==========================================

void resetAnimation()
{
    paused = false;

    speedMultiplier = DEFAULT_SPEED;

    for (int i = 0; i < PLANET_COUNT; i++)
    {
        planets[i].angle = 0.0f;
        planets[i].rotation = 0.0f;
    }
}
