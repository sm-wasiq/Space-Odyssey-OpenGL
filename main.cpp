/*
=============================================================
  Space Odyssey: NASA Rocket Launch to 3D Orbital Insertion
  Computer Graphics Project — C/C++ with FreeGLUT + OpenGL
  Version 4.8 (Integrated Windows Audio PlaySound Support)
=============================================================
  Compile Command (Code::Blocks / MinGW terminal):
    g++ main.cpp -o project.exe -lfreeglut -lopengl32 -lglu32 -lwinmm
=============================================================
*/

#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <cstring>

#ifdef _WIN32
#include <windows.h>
#include <mmsystem.h>
#endif

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Global States
float gTime      = 0.0f;
int   gFrame     = 1;
bool  gAnim      = true;
bool  gLight     = true;

float launchY    = 0.0f;
float rocketTilt = 0.0f;
bool  ignited    = false;

float car1X = -45.0f, car2X = -10.0f, car3X = 40.0f;
float windCup = 0.0f, windVane = 35.0f;

float f2Time   = 0.0f;
float orbitAngle = 0.0f, satSelfRot = 0.0f;
float camAX = 18.0f, camAY = -22.0f, camDist = 38.0f;

// --- Sound Function ---
void playAudio(const char* soundType) {
#ifdef _WIN32
    if (strcmp(soundType, "rocket") == 0) {
        // Plays sound asynchronously without freezing the OpenGL animation
        PlaySound(TEXT("rocket_launch.wav"), NULL, SND_ASYNC | SND_FILENAME);
    } else if (strcmp(soundType, "stop") == 0) {
        PlaySound(NULL, NULL, 0); // Stops audio
    }
#endif
}

// Drawing Helpers
void circle2D(float cx, float cy, float r, int n = 24) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= n; i++) {
        float a = 2.f * M_PI * i / n;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

void quad(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1); glVertex2f(x2, y1);
    glVertex2f(x2, y2); glVertex2f(x1, y2);
    glEnd();
}

void tri2D(float x1, float y1, float x2, float y2, float x3, float y3) {
    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1); glVertex2f(x2, y2); glVertex2f(x3, y3);
    glEnd();
}

// Scene Drawing Modules
void drawRoad() {
    glColor3f(0.22f, 0.22f, 0.24f); quad(-50.0f, -18.0f, 50.0f, -2.0f);
    glColor3f(0.90f, 0.90f, 0.92f); glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(-50.0f, -2.0f);  glVertex2f(50.0f, -2.0f);
    glVertex2f(-50.0f, -18.0f); glVertex2f(50.0f, -18.0f);
    glEnd(); glLineWidth(1.0f);

    glColor3f(0.95f, 0.85f, 0.10f);
    for (float x = -48.0f; x < 50.0f; x += 8.0f) quad(x, -10.5f, x + 4.5f, -9.5f);
}

void drawBeachSea() {
    glColor3f(0.88f, 0.82f, 0.58f); quad(-50.0f, -25.0f, 50.0f, -18.0f);
    glColor3f(0.08f, 0.32f, 0.65f); quad(-50.0f, -40.0f, 50.0f, -25.0f);
    for (int w = 0; w < 3; w++) {
        float wt = gTime * 1.5f + w * 1.2f;
        float wy = -37.0f + w * 4.5f + 0.6f * sinf(wt);
        glColor4f(0.65f, 0.85f, 1.0f, 0.5f - w * 0.1f);
        glLineWidth(1.8f);
        glBegin(GL_LINE_STRIP);
        for (float px = -50.0f; px <= 50.0f; px += 1.0f)
            glVertex2f(px, wy + 0.5f * sinf((px + 50.0f) / 100.0f * 4.0f * M_PI + wt));
        glEnd();
    }
    glLineWidth(1.0f);
}

void drawSingleTruck(float x, float y, float sc, bool goingRight, float mainR, float mainG, float mainB) {
    glPushMatrix(); glTranslatef(x, y, 0.0f); glScalef(sc, sc, 1.0f);
    if (!goingRight) glScalef(-1.0f, 1.0f, 1.0f);
    glColor3f(mainR, mainG, mainB); quad(-8.0f, 1.5f, 1.0f, 9.5f);
    glColor3f(0.95f, 0.35f, 0.05f);
    glBegin(GL_POLYGON);
    glVertex2f(1.0f, 1.5f); glVertex2f(7.5f, 1.5f); glVertex2f(7.5f, 5.0f); glVertex2f(4.0f, 8.0f); glVertex2f(1.0f, 8.0f);
    glEnd();
    glColor3f(0.85f, 0.95f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(2.0f, 4.8f); glVertex2f(6.8f, 4.8f); glVertex2f(4.0f, 7.2f); glVertex2f(2.0f, 7.2f);
    glEnd();
    float w1X = -4.5f, w2X = 5.0f, wY = 1.2f, rTire = 1.8f;
    glColor3f(0.1f, 0.1f, 0.1f);  circle2D(w1X, wY, rTire, 24); circle2D(w2X, wY, rTire, 24);
    glColor3f(0.6f, 0.6f, 0.6f);  circle2D(w1X, wY, rTire * 0.55f, 20); circle2D(w2X, wY, rTire * 0.55f, 20);
    glColor3f(0.2f, 0.2f, 0.2f);  circle2D(w1X, wY, rTire * 0.2f, 12); circle2D(w2X, wY, rTire * 0.2f, 12);
    glPopMatrix();
}

void drawPassengerCar(float x, float y, float sc, bool goingRight) {
    glPushMatrix(); glTranslatef(x, y, 0.0f); glScalef(sc, sc, 1.0f);
    if (!goingRight) glScalef(-1.0f, 1.0f, 1.0f);
    glColor3f(0.85f, 0.15f, 0.15f); quad(-5.0f, 1.5f, 5.0f, 4.5f);
    glColor3f(0.70f, 0.10f, 0.10f); quad(-2.5f, 4.5f, 2.5f, 7.0f);
    glColor3f(0.85f, 0.95f, 1.0f); quad(-2.0f, 4.8f, -0.3f, 6.5f); quad(0.3f, 4.8f, 2.0f, 6.5f);
    float w1X = -3.0f, w2X = 3.0f, wY = 1.5f, rTire = 1.4f;
    glColor3f(0.1f, 0.1f, 0.1f); circle2D(w1X, wY, rTire, 20); circle2D(w2X, wY, rTire, 20);
    glColor3f(0.7f, 0.7f, 0.7f); circle2D(w1X, wY, rTire * 0.5f, 16); circle2D(w2X, wY, rTire * 0.5f, 16);
    glPopMatrix();
}

void drawNASAComplex() {
    glColor3f(0.32f, 0.36f, 0.42f); quad(-50, -2, -35, 38);
    glColor3f(0.35f, 0.40f, 0.46f); quad(-42, -2, -24, 30);
    glColor3f(0.70f, 0.82f, 1.f);
    for (int r = 0; r < 4; r++) quad(-48, 3 + r * 8, -42, 7 + r * 8);
    for (int r = 0; r < 3; r++) quad(-38, 3 + r * 8, -30, 7 + r * 8);
    glColor3f(0.48f, 0.52f, 0.58f); quad(-49, -2, -26, 18);
    glColor3f(0.72f, 0.86f, 1.f);
    for (int r = 0; r < 2; r++)
        for (int c = 0; c < 3; c++)
            quad(-46 + c * 7, 1 + r * 7, -42 + c * 7, 5 + r * 7);
    glColor3f(0.20f, 0.22f, 0.25f); quad(-41, -2, -34, 5);

    glColor3f(0.92f, 0.92f, 0.94f); glLineWidth(2.8f);
    glBegin(GL_LINES);
    glVertex2f(-45.f, 12.f); glVertex2f(-45.f, 16.f); glVertex2f(-45.f, 16.f); glVertex2f(-42.f, 12.f); glVertex2f(-42.f, 12.f); glVertex2f(-42.f, 16.f);
    glVertex2f(-40.5f, 12.f); glVertex2f(-38.5f, 16.f); glVertex2f(-38.5f, 16.f); glVertex2f(-36.5f, 12.f); glVertex2f(-40.0f, 14.0f); glVertex2f(-37.0f, 14.0f);
    glVertex2f(-33.f, 16.f); glVertex2f(-35.5f, 16.f); glVertex2f(-35.5f, 16.f); glVertex2f(-35.5f, 14.0f); glVertex2f(-35.5f, 14.0f); glVertex2f(-33.f, 14.0f); glVertex2f(-33.f, 14.0f); glVertex2f(-33.f, 12.f); glVertex2f(-33.f, 12.f); glVertex2f(-35.5f, 12.f);
    glVertex2f(-31.5f, 12.f); glVertex2f(-29.5f, 16.f); glVertex2f(-29.5f, 16.f); glVertex2f(-27.5f, 12.f); glVertex2f(-31.0f, 14.0f); glVertex2f(-28.0f, 14.0f);
    glEnd(); glLineWidth(1.0f);

    float mx = -38.f, mbase = 18.f;
    glColor3f(0.68f, 0.68f, 0.70f); glLineWidth(2.0f);
    glBegin(GL_LINES); glVertex2f(mx, mbase); glVertex2f(mx, mbase + 6.f); glEnd(); glLineWidth(1.0f);

    glPushMatrix(); glTranslatef(mx, mbase + 5.f, 0); glRotatef(windCup, 0.f, 0.f, 1.f);
    for (int i = 0; i < 3; i++) {
        float a = (float)i * 120.f * M_PI / 180.f;
        float ax = 2.5f * cosf(a), ay = 2.5f * sinf(a);
        glColor3f(0.60f, 0.60f, 0.65f); glBegin(GL_LINES); glVertex2f(0, 0); glVertex2f(ax, ay); glEnd();
        glColor3f(0.90f, 0.30f, 0.08f); circle2D(ax, ay, 0.8f, 12);
    }
    glPopMatrix();
}

void drawRightCityBuildings() {
    glColor3f(0.42f, 0.45f, 0.50f); quad(12.0f, -2.0f, 28.0f, 15.0f);
    glColor3f(0.75f, 0.85f, 0.95f);
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            quad(14.0f + c * 4.5f, 1.0f + r * 4.5f, 17.0f + c * 4.5f, 4.0f + r * 4.5f);

    glColor3f(0.38f, 0.40f, 0.45f); quad(15.0f, 15.0f, 25.0f, 24.0f);
    for (int r = 0; r < 2; r++) {
        quad(17.0f, 16.0f + r * 3.8f, 19.5f, 18.5f + r * 3.8f);
        quad(20.5f, 16.0f + r * 3.8f, 23.0f, 18.5f + r * 3.8f);
    }

    glColor3f(0.32f, 0.34f, 0.38f); quad(18.0f, 24.0f, 22.0f, 29.0f);
    glLineWidth(2.0f); glColor3f(0.7f, 0.7f, 0.75f);
    glBegin(GL_LINES); glVertex2f(20.0f, 29.0f); glVertex2f(20.0f, 36.0f); glEnd(); glLineWidth(1.0f);

    glColor3f(0.35f, 0.38f, 0.42f); quad(28.0f, -2.0f, 44.0f, 20.0f);
    glColor3f(0.70f, 0.82f, 0.95f);
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 2; c++)
            quad(30.5f + c * 6.5f, 1.0f + r * 4.5f, 35.0f + c * 6.5f, 4.0f + r * 4.5f);

    glColor3f(0.28f, 0.30f, 0.35f); quad(22.0f, 12.0f, 36.0f, 27.0f); quad(38.0f, 15.0f, 50.0f, 32.0f);
}

void drawLaunchpad() {
    float px = -11.0f;
    glColor3f(0.28f, 0.28f, 0.32f); quad(px - 10.f, -2.f, px + 8.f, 2.f);
    glColor3f(0.48f, 0.50f, 0.54f); quad(px - 10.f, 2.f, px - 6.0f, 28.f);
    glColor3f(0.36f, 0.38f, 0.42f);
    glBegin(GL_LINES);
    for (int y = 2; y < 28; y += 5) {
        glVertex2f(px - 10.f, (float)y); glVertex2f(px - 6.0f, (float)(y + 5));
        glVertex2f(px - 6.0f, (float)y); glVertex2f(px - 10.f, (float)(y + 5));
    }
    glEnd();
    quad(px - 10.f, 10.f, px + 1.f, 12.f); quad(px - 10.f, 20.f, px + 1.f, 22.f);
}

void drawRocketCoreOnly(float cx, float baseY) {
    float coreW = 3.2f, coreH = 26.f;
    glColor3f(0.94f, 0.94f, 0.96f); quad(cx - coreW, baseY, cx + coreW, baseY + coreH);
    glColor3f(0.08f, 0.12f, 0.58f); glLineWidth(2.0f);
    float ry = baseY + coreH * 0.45f;
    glBegin(GL_LINES);
    glVertex2f(cx - 1.2f, ry); glVertex2f(cx - 1.2f, ry + 4.f);
    glVertex2f(cx - 1.2f, ry + 4.f); glVertex2f(cx + 1.2f, ry);
    glVertex2f(cx + 1.2f, ry); glVertex2f(cx + 1.2f, ry + 4.f);
    glEnd(); glLineWidth(1.0f);

    glColor3f(0.82f, 0.08f, 0.08f); quad(cx - coreW, baseY + coreH * 0.72f, cx + coreW, baseY + coreH * 0.78f);
    float ncbase = baseY + coreH;
    glColor3f(0.85f, 0.08f, 0.08f);
    glBegin(GL_POLYGON);
    glVertex2f(cx - coreW * 0.7f, ncbase); glVertex2f(cx + coreW * 0.7f, ncbase);
    glVertex2f(cx + coreW * 0.35f, ncbase + 8.f * 0.7f); glVertex2f(cx, ncbase + 8.f);
    glVertex2f(cx - coreW * 0.35f, ncbase + 8.f * 0.7f);
    glEnd();
}

void drawRocketFull(float cx, float baseY) {
    float boostW = 1.3f, boostH = 12.f, boostGap = 4.5f;
    for (int side = -1; side <= 1; side += 2) {
        float bx = cx + side * boostGap;
        glColor3f(0.90f, 0.90f, 0.92f); quad(bx - boostW, baseY, bx + boostW, baseY + boostH);
        glColor3f(0.82f, 0.08f, 0.08f); tri2D(bx - boostW, baseY + boostH, bx + boostW, baseY + boostH, bx, baseY + boostH + 3.f);
        glColor3f(0.42f, 0.38f, 0.35f); tri2D(bx - boostW, baseY, bx + boostW, baseY, bx, baseY - 2.5f);
    }
    drawRocketCoreOnly(cx, baseY);
}

void drawFireCircles(float cx, float baseY) {
    glColor4f(1.f, 1.f, 0.95f, 1.0f); circle2D(cx, baseY, 1.5f + 0.4f * sinf(gTime * 9.f));
    struct FB { float dx, dy, br, phase, gr; } balls[] = {
        { 0.0f, -1.5f, 2.2f, 0.0f, 0.75f }, {-1.8f, -1.0f, 1.8f, 0.8f, 0.65f }, { 1.8f, -1.0f, 1.8f, 1.6f, 0.65f },
        {-3.2f, -0.5f, 3.2f, 2.4f, 0.50f }, { 3.2f, -0.5f, 3.2f, 3.2f, 0.50f }, {-1.2f, -3.5f, 2.8f, 0.4f, 0.40f },
        { 1.2f, -3.5f, 2.8f, 1.2f, 0.40f }, { 0.0f, -5.0f, 4.2f, 2.0f, 0.30f }
    };
    for (int i = 0; i < 8; i++) {
        float puls = 0.5f * sinf(gTime * 7.f + balls[i].phase);
        float r = balls[i].br + puls;
        glColor4f(1.f, balls[i].gr, 0.f, 0.88f); circle2D(cx + balls[i].dx, baseY + balls[i].dy, r > 0.5f ? r : 0.5f);
    }
}

void drawSmokeCircles(float cx, float baseY) {
    struct SC { float dx, dy, r, ph; } smk[] = {
        { 0.0f, -2.f, 3.2f, 0.0f }, {-2.5f, -4.f, 4.5f, 0.6f }, { 2.8f, -3.5f, 4.2f, 1.2f },
        {-5.0f, -5.f, 6.0f, 1.8f }, { 5.2f, -4.5f, 5.8f, 2.4f }, { 0.5f, -6.f, 7.5f, 3.0f }
    };
    for (int i = 0; i < 6; i++) {
        float puls  = 0.9f * sinf(gTime * 2.5f + smk[i].ph);
        float drift = 0.8f * sinf(gTime * 0.9f + smk[i].ph * 0.7f);
        float r     = smk[i].r + puls;
        float alpha = 0.55f - (float)i * 0.03f;
        glColor4f(0.7f, 0.7f, 0.75f, alpha > 0.05f ? alpha : 0.05f);
        circle2D(cx + smk[i].dx + drift, baseY + smk[i].dy, r > 0.5f ? r : 0.5f);
    }
}

void drawTrailFire(float cx, float baseY, float strength) {
    if (strength < 0.01f) return;
    for (int i = 0; i < 9; i++) {
        float t = (float)i / 9.f;
        float dy = -(float)i * 2.2f * strength;
        float r = (2.8f - t * 1.8f) * strength;
        float heat = 1.f - t;
        float puls = 0.3f * sinf(gTime * 8.f + i * 1.1f);
        glColor4f(1.f, 0.25f + heat * 0.65f, 0.f, 0.85f - t * 0.55f);
        float ddx = 0.5f * sinf(gTime * 3.f + i * 0.7f) * strength;
        circle2D(cx + ddx, baseY + dy, (r + puls) > 0.3f ? (r + puls) : 0.3f);
    }
}

// Display Frames
void drawFrame1() {
    glBegin(GL_QUADS);
    glColor3f(0.05f, 0.12f, 0.38f); glVertex2f(-50, 40); glVertex2f(50, 40);
    glColor3f(0.48f, 0.72f, 0.95f); glVertex2f(50, -2); glVertex2f(-50, -2);
    glEnd();

    drawBeachSea(); drawNASAComplex(); drawRightCityBuildings(); drawRoad();
    drawSingleTruck(car1X, -16.0f, 0.85f, true, 0.1f, 0.75f, 0.2f);
    drawPassengerCar(car2X, -15.0f, 0.85f, true);
    drawSingleTruck(car3X, -8.0f, 0.85f, false, 0.15f, 0.35f, 0.85f);

    drawLaunchpad();
    if (ignited) { drawSmokeCircles(-11.f, 2.f); drawFireCircles(-11.f, 2.f); }

    glPushMatrix();
    glTranslatef(0.f, launchY, 0.f); glTranslatef(-11.f, 2.f, 0.f);
    glRotatef(rocketTilt, 0.f, 0.f, 1.f); glTranslatef(11.f, -2.f, 0.f);
    drawRocketFull(-11.f, 2.f);
    glPopMatrix();

    if (launchY > 0.5f) drawTrailFire(-11.f, 2.f + launchY, 1.0f - launchY / 65.f);
}

void drawFrame2() {
    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 0.0f);     glVertex2f(-50, 40); glVertex2f(50, 40);
    glColor3f(0.08f, 0.20f, 0.48f);  glVertex2f(50, -40); glVertex2f(-50, -40);
    glEnd();

    float cx = -15.f + f2Time * 4.5f, cy = -20.f + f2Time * 9.f;

    if (f2Time < 1.5f) {
        glPushMatrix(); glTranslatef(cx, cy, 0); glRotatef(10.f + (f2Time/1.5f)*35.f, 0, 0, 1); glTranslatef(-cx, -cy, 0);
        drawRocketFull(cx, cy); glPopMatrix(); drawTrailFire(cx, cy - 3.f, 1.0f);
    }
    else if (f2Time < 2.5f) {
        float sp = (f2Time - 1.5f) / 1.0f;
        drawRocketCoreOnly(cx, cy + sp * 8.f); drawTrailFire(cx, cy - 3.f + sp * 8.f, 0.8f);

        glPushMatrix();
        glTranslatef(cx - 5.8f - sp * 14.f, cy - sp * 4.f, 0); glRotatef(-30.f - sp * 60.f, 0, 0, 1);
        glColor3f(0.90f, 0.90f, 0.92f); quad(-1.6f, 0, 1.6f, 16.f);
        glColor3f(0.82f, 0.08f, 0.08f); tri2D(-1.6f, 16.f, 1.6f, 16.f, 0, 20.f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(cx + 5.8f + sp * 14.f, cy - sp * 4.f, 0); glRotatef(30.f + sp * 60.f, 0, 0, 1);
        glColor3f(0.90f, 0.90f, 0.92f); quad(-1.6f, 0, 1.6f, 16.f);
        glColor3f(0.82f, 0.08f, 0.08f); tri2D(-1.6f, 16.f, 1.6f, 16.f, 0, 20.f);
        glPopMatrix();
    }
    else {
        float sp = (f2Time - 2.5f) / 2.5f;
        if (sp > 1.0f) sp = 1.0f;
        float satY = cy + 12.f + sp * 8.f;
        glColor3f(0.72f, 0.72f, 0.78f); quad(cx - 1.8f, satY, cx + 5.8f, satY + 8.f);
        glColor3f(0.08f, 0.18f, 0.62f);
        quad(cx - 1.8f - sp * 8.f, satY + 2.f, cx - 1.8f, satY + 6.f);
        quad(cx + 5.8f, satY + 2.f, cx + 5.8f + sp * 8.f, satY + 6.f);
    }
}

void drawGeometricLandmass(float x, float y, float z, float size) {
    glPushMatrix(); glTranslatef(x, y, z);
    GLfloat landMat[] = {0.18f, 0.62f, 0.22f, 1.f}; glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, landMat);
    glColor3f(0.18f, 0.62f, 0.22f);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 5; i++) { float a = 2.f * M_PI * i / 5.f; glVertex3f(size * cosf(a), size * sinf(a), 0); }
    glEnd();
    glPopMatrix();
}

void draw3DEarth() {
    glPushMatrix(); glTranslatef(0.f, -28.f, -8.f);
    GLfloat oc[] = {0.08f, 0.32f, 0.72f, 1.f}, sp[] = {0.4f, 0.5f, 0.8f, 1.f}, sh[] = {50.f};
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, oc); glMaterialfv(GL_FRONT, GL_SPECULAR, sp); glMaterialfv(GL_FRONT, GL_SHININESS, sh);
    glColor3f(0.08f, 0.32f, 0.72f); glutSolidSphere(21.0, 48, 48);

    drawGeometricLandmass(-8.f, 12.f, 16.f, 5.5f); drawGeometricLandmass(10.f, 8.f, 17.f, 6.0f);
    glDisable(GL_LIGHTING); glColor4f(0.9f, 0.95f, 1.0f, 0.20f); glutSolidSphere(22.2, 32, 32);
    if (gLight) glEnable(GL_LIGHTING);
    glPopMatrix();
}

void draw3DFrame() {
    glLoadIdentity();
    float eyeX = camDist * sinf(camAY * M_PI / 180.f) * cosf(camAX * M_PI / 180.f);
    float eyeY = camDist * sinf(camAX * M_PI / 180.f);
    float eyeZ = camDist * cosf(camAY * M_PI / 180.f) * cosf(camAX * M_PI / 180.f);
    gluLookAt(eyeX, eyeY, eyeZ, 0, 0, 0, 0, 1, 0);

    draw3DEarth();
    glDisable(GL_LIGHTING); glColor4f(0.5f, 0.7f, 1.f, 0.4f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 120; i++) {
        float a = 2.f * M_PI * i / 120.f;
        glVertex3f(13.5f * cosf(a), 10.5f * sinf(a) * 0.3f, 10.5f * sinf(a));
    }
    glEnd();
    if (gLight) glEnable(GL_LIGHTING);

    glPushMatrix();
    glTranslatef(13.5f * cosf(orbitAngle), 10.5f * sinf(orbitAngle) * 0.3f, 10.5f * sinf(orbitAngle));
    glRotatef(satSelfRot, 0.2f, 1.f, 0.1f);
    GLfloat satMat[] = {0.70f, 0.72f, 0.78f, 1.f}; glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, satMat);
    glPushMatrix(); glScalef(2.5f, 1.2f, 1.2f); glutSolidCube(1.8f); glPopMatrix();

    GLfloat solMat[] = {0.08f,0.15f,0.62f,1.f}; glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, solMat);
    glPushMatrix(); glTranslatef(0.f, 0.f, 3.5f); glScalef(2.8f, 0.08f, 2.8f); glutSolidCube(1.8f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.f, 0.f, -3.5f); glScalef(2.8f, 0.08f, 2.8f); glutSolidCube(1.8f); glPopMatrix();
    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    int W = glutGet(GLUT_WINDOW_WIDTH), H = glutGet(GLUT_WINDOW_HEIGHT);
    if (H == 0) H = 1;

    if (gFrame <= 2) {
        glMatrixMode(GL_PROJECTION); glLoadIdentity();
        glOrtho(-50.0, 50.0, -40.0, 40.0, -1.0, 1.0);
        glMatrixMode(GL_MODELVIEW); glLoadIdentity();
        glDisable(GL_DEPTH_TEST); glDisable(GL_LIGHTING);
        if (gFrame == 1) drawFrame1(); else drawFrame2();
    } else {
        glMatrixMode(GL_PROJECTION); glLoadIdentity(); gluPerspective(45.0, (float)W/H, 0.1, 500.0);
        glMatrixMode(GL_MODELVIEW); glLoadIdentity();
        glEnable(GL_DEPTH_TEST); glDepthFunc(GL_LEQUAL);
        if (gLight) { glEnable(GL_LIGHTING); glEnable(GL_LIGHT0); } else glDisable(GL_LIGHTING);
        draw3DFrame();
    }
    glutSwapBuffers();
}

void reshape(int w, int h) { if (h == 0) h = 1; glViewport(0, 0, w, h); }

void timer(int v) {
    if (gAnim) {
        gTime += 0.016f;
        if (gFrame == 1) {
            windCup += 4.5f; windVane += 0.3f * sinf(gTime * 0.4f);
            car1X += 0.18f; if (car1X > 55.0f) car1X = -55.0f;
            car2X += 0.22f; if (car2X > 55.0f) car2X = -55.0f;
            car3X -= 0.15f; if (car3X < -55.0f) car3X = 55.0f;

            if (gTime > 3.0f && !ignited) {
                ignited = true;
                playAudio("rocket"); // Audio Trigger
            }
            if (gTime > 5.0f && launchY < 65.f) { launchY += 0.18f; rocketTilt = 8.f * sinf(launchY * 0.05f); }
            if (launchY > 63.f) { gFrame = 2; f2Time = 0.f; gTime = 0.f; }
        } else if (gFrame == 2) {
            f2Time += 0.014f;
            if (f2Time >= 5.5f) {
                gFrame = 3;
                gTime = 0.f;
                playAudio("stop");
            }
        } else {
            orbitAngle += 0.008f; satSelfRot += 0.35f;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void keyDown(unsigned char k, int x, int y) {
    switch (k) {
    case '1': gFrame=1; launchY=0; rocketTilt=0; ignited=false; gTime=0; break;
    case '2': gFrame=2; f2Time=0; gTime=0; break;
    case '3': gFrame=3; orbitAngle=0; satSelfRot=0; gTime=0; break;
    case ' ': gAnim = !gAnim; break;
    case 'r': case 'R':
        gFrame=1; launchY=0; rocketTilt=0; ignited=false; gTime=0;
        car1X=-45.0f; car2X=-10.0f; car3X=40.0f; f2Time=0; orbitAngle=0; playAudio("stop"); break;
    case 'l': case 'L': gLight = !gLight; break;
    case 'w': case 'W': if(gFrame==3) camAX -= 3.f; break;
    case 's': case 'S': if(gFrame==3) camAX += 3.f; break;
    case 'a': case 'A': if(gFrame==3) camAY -= 3.f; break;
    case 'd': case 'D': if(gFrame==3) camAY += 3.f; break;
    case 27: exit(0); break;
    }
}

void specKey(int k, int x, int y) {
    if (gFrame == 3) {
        if (k == GLUT_KEY_LEFT)  camAY -= 4.f;
        if (k == GLUT_KEY_RIGHT) camAY += 4.f;
        if (k == GLUT_KEY_UP)    camAX -= 3.f;
        if (k == GLUT_KEY_DOWN)  camAX += 3.f;
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1024, 768);
    glutInitWindowPosition(80, 40);
    glutCreateWindow("Space Odyssey | CG Project v4.8 (Audio Enabled)");

    glClearColor(0.02f, 0.04f, 0.10f, 1.f);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    GLfloat amb[] = {0.18f, 0.18f, 0.22f, 1.f}, dif[] = {0.92f, 0.90f, 0.82f, 1.f}, lp[] = {-25.f, 38.f, 55.f, 1.f};
    glLightfv(GL_LIGHT0, GL_AMBIENT, amb); glLightfv(GL_LIGHT0, GL_DIFFUSE, dif); glLightfv(GL_LIGHT0, GL_POSITION, lp);
    glEnable(GL_COLOR_MATERIAL); glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    glutDisplayFunc(display); glutReshapeFunc(reshape); glutKeyboardFunc(keyDown); glutSpecialFunc(specKey); glutTimerFunc(16, timer, 0);
    glutMainLoop();
    return 0;
}
