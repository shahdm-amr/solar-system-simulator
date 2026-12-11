#include <GL/freeglut.h>
#include <cmath>

#include "transformation.h"

// ======================================
// Camera Variables
// ======================================

static float cameraRotation = 0.0f;

// Initial 3D viewing angle
static const float DEFAULT_TILT = 38.0f;
static float cameraTilt = DEFAULT_TILT;
static float zoom = 1.12f;

static float panX = 0.0f;
static float panY = 0.0f;


// ======================================
// Camera Limits
// ======================================

static const float MIN_ZOOM = 0.35f;
static const float MAX_ZOOM = 3.0f;

static const float PAN_LIMIT = 2.5f;

// ======================================
// Camera Distance & Field Of View
// ======================================

// 2.65 * 1.12 so the default view looks exactly like before
static const float BASE_DISTANCE = 2.968f;

static const float DEFAULT_FOV = 48.0f;
static const float MIN_FOV = 20.0f;
static const float MAX_FOV = 90.0f;

static float fov = DEFAULT_FOV;



// ======================================
// Smooth Camera Focus Variables
// ======================================

static bool cameraFocusing = false;

static float targetPanX = 0.0f;
static float targetPanY = 0.0f;

static float targetZoom = 1.12f;

static const float FOCUS_SPEED = 0.08f;


// ======================================
// Rotation
// ======================================

void rotateCameraLeft()
{
    stopCameraFocus();

    cameraRotation -= 5.0f;
}

void rotateCameraRight()
{
    stopCameraFocus();

    cameraRotation += 5.0f;
}

void rotateCameraUp()
{
    stopCameraFocus();

    cameraTilt -= 3.0f;

    if (cameraTilt < -60.0f)
        cameraTilt = -60.0f;
}

void rotateCameraDown()
{
    stopCameraFocus();

    cameraTilt += 3.0f;

    if (cameraTilt > 60.0f)
        cameraTilt = 60.0f;
}

// ======================================
// Camera Presets
// ======================================

void setCameraView(float rotation, float tilt)
{
    stopCameraFocus();

    cameraRotation = rotation;
    cameraTilt = tilt;
}


// ======================================
// Mouse Helpers
// ======================================

void rotateCameraBy(float dRotation, float dTilt)
{
    cameraRotation += dRotation;

    cameraTilt += dTilt;

    if (cameraTilt < -60.0f)
        cameraTilt = -60.0f;

    if (cameraTilt > 60.0f)
        cameraTilt = 60.0f;
}

// Moves the scene by a mouse drag. The pixel size in scene units depends on
// the camera distance and the field of view, so the scene follows the cursor.
void panByPixels(float dxPixels, float dyPixels, int windowHeight)
{
    float distance = BASE_DISTANCE / zoom;
    float visibleHeight = 2.0f * distance * tanf(fov * 3.14159265f / 360.0f);
    float k = visibleHeight / (float)windowHeight;

    panX += dxPixels * k;
    panY -= dyPixels * k;

    if (panX > PAN_LIMIT)  panX = PAN_LIMIT;
    if (panX < -PAN_LIMIT) panX = -PAN_LIMIT;
    if (panY > PAN_LIMIT)  panY = PAN_LIMIT;
    if (panY < -PAN_LIMIT) panY = -PAN_LIMIT;
}


// ======================================
// Zoom
// ======================================

void zoomIn()
{
    stopCameraFocus();

    zoom *= 1.08f;

    if (zoom > MAX_ZOOM)
        zoom = MAX_ZOOM;
}

void zoomOut()
{
    stopCameraFocus();

    zoom /= 1.08f;

    if (zoom < MIN_ZOOM)
        zoom = MIN_ZOOM;
}


// ======================================
// Pan
// ======================================

void panLeft()
{
    stopCameraFocus();

    panX -= 0.08f;

    if (panX < -PAN_LIMIT)
        panX = -PAN_LIMIT;
}

void panRight()
{
    stopCameraFocus();

    panX += 0.08f;

    if (panX > PAN_LIMIT)
        panX = PAN_LIMIT;
}

void panUp()
{
    stopCameraFocus();

    panY += 0.08f;

    if (panY > PAN_LIMIT)
        panY = PAN_LIMIT;
}

void panDown()
{
    stopCameraFocus();

    panY -= 0.08f;

    if (panY < -PAN_LIMIT)
        panY = -PAN_LIMIT;
}


// ==========================================
// FOCUS ON PLANET
// ==========================================

void focusOnPlanet(float x, float y, float newTargetZoom)
{
    cameraFocusing = true;

    // ======================================
    // Clamp Target Zoom
    // ======================================

    if (newTargetZoom < MIN_ZOOM)
        newTargetZoom = MIN_ZOOM;

    if (newTargetZoom > MAX_ZOOM)
        newTargetZoom = MAX_ZOOM;

    targetZoom = newTargetZoom;


    // ======================================
    // Apply Camera Rotation
    // ======================================

    float rotationRad =
        cameraRotation * 3.14159265f / 180.0f;

    float cosRot = cosf(rotationRad);
    float sinRot = sinf(rotationRad);

    float rotatedX =
        x * cosRot - y * sinRot;

    float rotatedY =
        x * sinRot + y * cosRot;


    // ======================================
    // Apply Camera Tilt
    // ======================================

    float tiltRad =
        cameraTilt * 3.14159265f / 180.0f;

    float cosTilt =
        cosf(tiltRad);

    rotatedY *= cosTilt;


    // ======================================
    // Calculate Target Pan
    // ======================================

    targetPanX = -rotatedX;
    targetPanY = -rotatedY;

    // ======================================
    // Apply Pan Limits
    // ======================================

    if (targetPanX > PAN_LIMIT)
        targetPanX = PAN_LIMIT;

    if (targetPanX < -PAN_LIMIT)
        targetPanX = -PAN_LIMIT;

    if (targetPanY > PAN_LIMIT)
        targetPanY = PAN_LIMIT;

    if (targetPanY < -PAN_LIMIT)
        targetPanY = -PAN_LIMIT;
}


// ======================================
// Update Smooth Focus
// ======================================

void updateCameraFocus()
{
    if (!cameraFocusing)
        return;


    // ======================================
    // Smooth Pan Movement
    // ======================================

    panX +=
        (targetPanX - panX) * FOCUS_SPEED;

    panY +=
        (targetPanY - panY) * FOCUS_SPEED;


    // ======================================
    // Smooth Zoom Movement
    // ======================================

    zoom +=
        (targetZoom - zoom) * FOCUS_SPEED;


    // ======================================
    // Check If Camera Reached Target
    // ======================================

    if (fabsf(targetPanX - panX) < 0.001f &&
        fabsf(targetPanY - panY) < 0.001f &&
        fabsf(targetZoom - zoom) < 0.001f)
    {
        panX = targetPanX;
        panY = targetPanY;

        zoom = targetZoom;

        cameraFocusing = false;
    }
}


// ======================================
// Stop Focus
// ======================================

void stopCameraFocus()
{
    cameraFocusing = false;
}


// ======================================
// Check Focus
// ======================================

bool isCameraFocusing()
{
    return cameraFocusing;
}


void applyCameraTransform()
{
    // Camera distance (zoom = dolly: camera moves closer / farther)
    float distance = BASE_DISTANCE / zoom;

    glTranslatef(0.0f, 0.0f, -distance);

    // Pan
    glTranslatef(panX, panY, 0.0f);

    // Tilt
    glRotatef(cameraTilt, 1.0f, 0.0f, 0.0f);

    // Rotation
    glRotatef(cameraRotation, 0.0f, 0.0f, 1.0f);
}

// ======================================
// Field Of View
// ======================================

void increaseFOV()
{
    fov += 2.0f;

    if (fov > MAX_FOV)
        fov = MAX_FOV;
}

void decreaseFOV()
{
    fov -= 2.0f;

    if (fov < MIN_FOV)
        fov = MIN_FOV;
}

float getFOV()
{
    return fov;
}

// ======================================
// Reset Camera
// ======================================

void resetCamera()
{
    
    stopCameraFocus();

    cameraRotation = 0.0f;
    cameraTilt = DEFAULT_TILT;

    zoom = 1.12f;

    panX = 0.0f;
    panY = 0.0f;

    targetPanX = 0.0f;
    targetPanY = 0.0f;
    targetZoom = 1.12f;
    fov = DEFAULT_FOV;
}

// ======================================
// Getters
// ======================================

float getZoom()
{
    return zoom;
}

float getRotation()
{
    return cameraRotation;
}

float getTilt()
{
    return cameraTilt;
}

float getPanX()
{
    return panX;
}

float getPanY()
{
    return panY;
}
