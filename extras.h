#ifndef EXTRAS_H
#define EXTRAS_H

// ==========================================
// EXTRA FEATURES
//  1. Moons (Earth, Jupiter, Saturn) - hierarchical transformations
//  2. Asteroid belt between Mars and Jupiter
//  3. Mouse control (drag = rotate, right drag = move, wheel = zoom) -> main.cpp
//  4. Distance measurement between two bodies (vector subtraction + magnitude)
// ==========================================

void initExtras();
void updateExtras();                 // call every frame (timer)

void drawExtrasWorld();              // inside the 3D camera transform
void drawExtrasHUDSection();         // inside the left HUD (2D)
void drawExtrasOverlay();            // 2D overlay (measure result, toast)

bool extrasKeyboard(unsigned char key);   // true = key was used

// Measure mode
bool extrasMeasureActive();
int  extrasPickBody(int mouseX, int mouseY);   // -2 = Sun, 0..7 = planets, -1 = none
void extrasMeasureClick(int body);

void extrasToast(const char* text);

#endif
