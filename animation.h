#ifndef ANIMATION_H
#define ANIMATION_H

// Update planets movement
void updateAnimation();

// Pause and Resume
void togglePause();

// Speed controls
void speedUp();
void slowDown();
void resetSpeed();

// Animation status
bool isPaused();
float getSpeedMultiplier();

void resetAnimation();
#endif