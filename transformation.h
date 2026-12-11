#ifndef TRANSFORMATION_H
#define TRANSFORMATION_H

// Camera Rotation
void rotateCameraLeft();
void rotateCameraRight();

// Camera Tilt
void rotateCameraUp();
void rotateCameraDown();
void setCameraView(float rotation, float tilt);

// Mouse helpers (do not stop camera focus)
void rotateCameraBy(float dRotation, float dTilt);
void panByPixels(float dxPixels, float dyPixels, int windowHeight);

// Zoom
void zoomIn();
void zoomOut();

void increaseFOV();
void decreaseFOV();
float getFOV();

// Pan
void panLeft();
void panRight();
void panUp();
void panDown();

// Apply transformations
void applyCameraTransform();

// Reset all transformations
void resetCamera();

// Camera Focus
void focusOnPlanet(float x, float y, float targetZoom);
void updateCameraFocus();
void stopCameraFocus();
bool isCameraFocusing();

// Get current values
float getZoom();
float getRotation();
float getTilt();
float getPanX();
float getPanY();

#endif