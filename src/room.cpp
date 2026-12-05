#include "room.h"
#include <GL/freeglut.h>
#include <cmath>
#include <algorithm>
#include "common.h"

namespace {

const float X0 = -30.0f, X1 = 30.0f;
const float Z0 = -26.0f, Z1 = 26.0f;
const float FLOOR = -6.0f, CEIL = 22.0f;

struct Visitor {
    float x, z;
    float yaw;          // degrees (0 looks along +Z, 90 along +X)
    float speed;
    float walkPhase;
    float pauseTimer;
    bool  pausedNow;
    float shirtR, shirtG, shirtB;
    float pantsR, pantsG, pantsB;
    float scale;
};

Visitor visitors[3] = {
    { -13.5f,  11.0f,  45.0f, 2.2f, 0.0f, 1.5f, false, 0.16f, 0.18f, 0.24f, 0.12f, 0.14f, 0.18f, 1.05f },
    {  14.0f,   6.0f, -65.0f, 1.9f, 2.1f, 2.0f, false, 0.85f, 0.86f, 0.90f, 0.15f, 0.17f, 0.22f, 1.00f },
    {   4.5f, -15.5f, 140.0f, 2.0f, 4.2f, 1.8f, false, 0.22f, 0.42f, 0.65f, 0.18f, 0.20f, 0.26f, 0.95f }
};

float lastVisitorTime = 0.0f;

void setColorDayNight(float dr, float dg, float db, float nr, float ng, float nb) {
    glColor3f(mixf(nr, dr, dayFactor),
              mixf(ng, dg, dayFactor),
              mixf(nb, db, dayFactor));
}

void quadN(float nx, float ny, float nz,
           float x1, float y1, float z1,
           float x2, float y2, float z2,
           float x3, float y3, float z3,
           float x4, float y4, float z4) {
    glBegin(GL_QUADS);
    glNormal3f(nx, ny, nz);
    glVertex3f(x1, y1, z1);
    glVertex3f(x2, y2, z2);
    glVertex3f(x3, y3, z3);
    glVertex3f(x4, y4, z4);
    glEnd();
}

void litBox(float x0, float x1, float y0, float y1, float z0, float z1) {
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(x0, y1, z0); glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1); glVertex3f(x1, y1, z0);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0); glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(x0, y0, z1); glVertex3f(x1, y0, z1); glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(x1, y0, z0); glVertex3f(x0, y0, z0); glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(x1, y0, z1); glVertex3f(x1, y0, z0); glVertex3f(x1, y1, z0); glVertex3f(x1, y1, z1);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(x0, y0, z0); glVertex3f(x0, y0, z1); glVertex3f(x0, y1, z1); glVertex3f(x0, y1, z0);
    glEnd();
}

void updateVisitors() {
    if (isPaused) {
        lastVisitorTime = globalTime;
        return;
    }

    float dt = globalTime - lastVisitorTime;
    if (dt < 0.0f || dt > 0.1f) dt = 0.016f;
    lastVisitorTime = globalTime;

    const float islandHalfX = TANK_WIDTH * 0.5f + 2.6f;
    const float islandHalfZ = TANK_DEPTH * 0.5f + 2.6f;
    const float wallPadX = 3.2f;
    const float wallPadZ = 3.2f;

    for (int i = 0; i < 3; ++i) {
        Visitor& v = visitors[i];

        v.pauseTimer -= dt;
        if (v.pauseTimer <= 0.0f) {
            v.pausedNow = !v.pausedNow;
            v.pauseTimer = v.pausedNow ? (1.1f + 0.4f * i) : (2.6f + 0.7f * i);
            if (!v.pausedNow) {
                v.yaw += (i % 2 == 0) ? 55.0f : -65.0f;
            }
        }

        // Steer away from room walls and central aquarium island
        float steerX = 0.0f, steerZ = 0.0f;
        if (v.x < X0 + wallPadX) steerX += 2.5f;
        if (v.x > X1 - wallPadX) steerX -= 2.5f;
        if (v.z < Z0 + wallPadZ) steerZ += 2.5f;
        if (v.z > Z1 - wallPadZ) steerZ -= 2.5f;

        if (std::fabs(v.x - AQ_X) < islandHalfX && std::fabs(v.z - AQ_Z) < islandHalfZ) {
            if (std::fabs(v.x - AQ_X) > std::fabs(v.z - AQ_Z)) {
                steerX += (v.x >= AQ_X) ? 3.5f : -3.5f;
            } else {
                steerZ += (v.z >= AQ_Z) ? 3.5f : -3.5f;
            }
        }

        if (steerX != 0.0f || steerZ != 0.0f) {
            float desiredYaw = std::atan2(steerX, steerZ) * (180.0f / (float)M_PI);
            float diff = desiredYaw - v.yaw;
            while (diff > 180.0f) diff -= 360.0f;
            while (diff < -180.0f) diff += 360.0f;
            v.yaw += diff * std::min(4.0f * dt, 1.0f);
            v.pausedNow = false;
        }

        if (!v.pausedNow) {
            float rad = v.yaw * ((float)M_PI / 180.0f);
            v.x += std::sin(rad) * v.speed * dt;
            v.z += std::cos(rad) * v.speed * dt;
            v.walkPhase += dt * v.speed * 3.4f;
        }

        v.x = std::max(X0 + 2.2f, std::min(v.x, X1 - 2.2f));
        v.z = std::max(Z0 + 2.2f, std::min(v.z, Z1 - 2.2f));
    }
}

void drawOneVisitor(const Visitor& v) {
    float b = mixf(0.45f, 1.0f, dayFactor);
    float swing = v.pausedNow ? 0.0f : std::sin(v.walkPhase) * 26.0f;
    float bob   = v.pausedNow ? 0.0f : std::fabs(std::cos(v.walkPhase)) * 0.08f;

    glPushMatrix();
    glTranslatef(v.x, FLOOR + bob, v.z);
    glRotatef(v.yaw, 0.0f, 1.0f, 0.0f);
    glScalef(v.scale, v.scale, v.scale);

    // Left & right legs (pivot at hip y = 2.5)
    glColor3f(v.pantsR * b, v.pantsG * b, v.pantsB * b);
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(0.24f * side, 2.5f, 0.0f);
        glRotatef(swing * side, 1.0f, 0.0f, 0.0f);
        litBox(-0.16f, 0.16f, -2.5f, 0.0f, -0.18f, 0.18f);
        glPopMatrix();
    }

    // Torso / jacket
    glColor3f(v.shirtR * b, v.shirtG * b, v.shirtB * b);
    litBox(-0.48f, 0.48f, 2.45f, 4.55f, -0.28f, 0.28f);

    // Left & right arms
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(0.62f * side, 4.35f, 0.0f);
        glRotatef(-swing * 0.85f * side, 1.0f, 0.0f, 0.0f);
        litBox(-0.14f, 0.14f, -1.85f, 0.0f, -0.16f, 0.16f);
        glPopMatrix();
    }

    // Head + hair
    glColor3f(0.92f * b, 0.72f * b, 0.58f * b);
    glPushMatrix();
    glTranslatef(0.0f, 5.05f, 0.0f);
    glutSolidSphere(0.46, 12, 10);
    glPopMatrix();

    glColor3f(0.10f * b, 0.09f * b, 0.08f * b);
    glPushMatrix();
    glTranslatef(0.0f, 5.18f, -0.06f);
    glScalef(1.04f, 0.95f, 1.05f);
    glutSolidSphere(0.45, 12, 10);
    glPopMatrix();

    glPopMatrix();
}

void drawGlossyMarbleFloor() {
    const float tile = 6.0f;
    int nx = (int)((X1 - X0) / tile);
    int nz = (int)((Z1 - Z0) / tile);

    for (int i = 0; i < nx; i++) {
        for (int j = 0; j < nz; j++) {
            float xa = X0 + i * tile, xb = xa + tile;
            float za = Z0 + j * tile, zb = za + tile;
            if ((i + j) % 2 == 0) setColorDayNight(0.11f, 0.13f, 0.16f, 0.06f, 0.08f, 0.11f);
            else                  setColorDayNight(0.14f, 0.17f, 0.21f, 0.08f, 0.10f, 0.14f);
            quadN(0.0f, 1.0f, 0.0f, xa, FLOOR, za, xa, FLOOR, zb, xb, FLOOR, zb, xb, FLOOR, za);
        }
    }
}

void drawGalleryShell() {
    setColorDayNight(0.15f, 0.17f, 0.20f, 0.07f, 0.08f, 0.11f);

    quadN(0.0f, 0.0f, 1.0f,  X0, FLOOR, Z0, X1, FLOOR, Z0, X1, CEIL, Z0, X0, CEIL, Z0);
    quadN(1.0f, 0.0f, 0.0f,  X0, FLOOR, Z0, X0, FLOOR, Z1, X0, CEIL, Z1, X0, CEIL, Z0);
    quadN(-1.0f, 0.0f, 0.0f, X1, FLOOR, Z1, X1, FLOOR, Z0, X1, CEIL, Z0, X1, CEIL, Z1);
    quadN(0.0f, 0.0f, -1.0f, X1, FLOOR, Z1, X0, FLOOR, Z1, X0, CEIL, Z1, X1, CEIL, Z1);

    setColorDayNight(0.12f, 0.14f, 0.17f, 0.05f, 0.06f, 0.09f);
    quadN(0.0f, -1.0f, 0.0f, X0, CEIL, Z1, X1, CEIL, Z1, X1, CEIL, Z0, X0, CEIL, Z0);

    setColorDayNight(0.08f, 0.09f, 0.11f, 0.04f, 0.05f, 0.06f);
    const float pillarZ[3] = { -16.0f, 0.0f, 16.0f };
    for (int i = 0; i < 3; i++) {
        litBox(X0, X0 + 0.8f, FLOOR, CEIL, pillarZ[i] - 0.7f, pillarZ[i] + 0.7f);
        litBox(X1 - 0.8f, X1, FLOOR, CEIL, pillarZ[i] - 0.7f, pillarZ[i] + 0.7f);
    }
}

void drawCentralIslandPedestal() {
    glPushMatrix();
    glTranslatef(AQ_X, 0.0f, AQ_Z);

    const float hw = TANK_WIDTH * 0.5f;
    const float hd = TANK_DEPTH * 0.5f;

    setColorDayNight(0.05f, 0.06f, 0.07f, 0.03f, 0.03f, 0.04f);
    litBox(-hw + 0.2f, hw - 0.2f, FLOOR, FLOOR + 0.55f, -hd + 0.2f, hd - 0.2f);

    setColorDayNight(0.10f, 0.11f, 0.13f, 0.05f, 0.06f, 0.08f);
    litBox(-hw - 0.35f, hw + 0.35f, FLOOR + 0.55f, 0.0f, -hd - 0.35f, hd + 0.35f);

    setColorDayNight(0.07f, 0.08f, 0.10f, 0.04f, 0.04f, 0.05f);
    const float cY0 = TANK_HEIGHT - 0.15f;
    const float cY1 = TANK_HEIGHT + 0.95f;
    litBox(-hw - 0.35f, hw + 0.35f, cY0, cY1, -hd - 0.35f, -hd + 0.25f);
    litBox(-hw - 0.35f, hw + 0.35f, cY0, cY1,  hd - 0.25f,  hd + 0.35f);
    litBox(-hw - 0.35f, -hw + 0.25f, cY0, cY1, -hd - 0.35f, hd + 0.35f);
    litBox( hw - 0.25f,  hw + 0.35f, cY0, cY1, -hd - 0.35f, hd + 0.35f);
    // Open-top hood: only a slim light-fixture housing spans the tank,
    // so top and tilted camera views can still see inside.
    litBox(-hw + 0.25f, hw - 0.25f, TANK_HEIGHT + 0.10f, cY1, -1.5f, 1.5f);

    const int fronds = 18;
    for (int i = 0; i < fronds; i++) {
        float a = i * (2.0f * (float)M_PI / fronds);
        float tilt = 0.28f + 0.35f * ((i % 3) / 2.0f);
        float len  = 4.6f + 1.8f * ((i * 5) % 4) / 3.0f;
        float sway = std::sin(globalTime * 0.7f + i * 0.8f) * 0.15f;

        if (i % 2 == 0) setColorDayNight(0.14f, 0.44f, 0.16f, 0.07f, 0.22f, 0.09f);
        else            setColorDayNight(0.19f, 0.54f, 0.20f, 0.09f, 0.28f, 0.11f);

        float dx = std::cos(a) * std::sin(tilt);
        float dy = std::cos(tilt);
        float dz = std::sin(a) * std::sin(tilt);
        float sx = -dz * 0.42f, sz = dx * 0.42f;

        float bx = std::cos(a) * 1.4f, bz = std::sin(a) * 1.1f;
        float mx = bx + dx * len * 0.55f + sway * 0.5f;
        float my = cY1 + dy * len * 0.55f;
        float mz = bz + dz * len * 0.55f;
        float tx = bx + dx * len + sway;
        float ty = cY1 + dy * len - 0.6f * tilt;
        float tz = bz + dz * len;

        glBegin(GL_TRIANGLES);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(bx - sx * 0.3f, cY1, bz - sz * 0.3f);
        glVertex3f(mx + sx, my, mz + sz);
        glVertex3f(mx - sx, my, mz - sz);

        glVertex3f(mx + sx, my, mz + sz);
        glVertex3f(tx, ty, tz);
        glVertex3f(mx - sx, my, mz - sz);
        glEnd();
    }

    glPopMatrix();
}

void drawWallExhibitZ(float z, float x0, float x1, float y0, float y1) {
    glColor3f(0.04f, 0.05f, 0.07f);
    quadN(0, 0, 1, x0 - 0.4f, y0 - 0.4f, z + 0.06f, x1 + 0.4f, y0 - 0.4f, z + 0.06f,
                   x1 + 0.4f, y1 + 0.4f, z + 0.06f, x0 - 0.4f, y1 + 0.4f, z + 0.06f);

    glBegin(GL_QUADS);
    glColor3f(0.04f, 0.24f, 0.52f); glVertex3f(x0, y0, z + 0.12f); glVertex3f(x1, y0, z + 0.12f);
    glColor3f(0.10f, 0.64f, 0.90f); glVertex3f(x1, y1, z + 0.12f); glVertex3f(x0, y1, z + 0.12f);
    glEnd();

    glColor3f(0.75f, 0.72f, 0.58f);
    quadN(0, 0, 1, x0, y0, z + 0.16f, x1, y0, z + 0.16f, x1, y0 + 1.1f, z + 0.16f, x0, y0 + 1.1f, z + 0.16f);

    glColor3f(0.12f, 0.55f, 0.28f);
    glBegin(GL_TRIANGLES);
    glVertex3f(x0 + 1.2f, y0 + 0.8f, z + 0.18f); glVertex3f(x0 + 3.2f, y0 + 0.8f, z + 0.18f); glVertex3f(x0 + 2.2f, y0 + 5.2f, z + 0.18f);
    glVertex3f(x1 - 3.4f, y0 + 0.8f, z + 0.18f); glVertex3f(x1 - 1.0f, y0 + 0.8f, z + 0.18f); glVertex3f(x1 - 2.1f, y0 + 4.8f, z + 0.18f);
    glEnd();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glBegin(GL_QUADS);
    glColor4f(0.12f, 0.58f, 0.88f, 0.26f); glVertex3f(x0, FLOOR + 0.03f, z + 0.5f); glVertex3f(x1, FLOOR + 0.03f, z + 0.5f);
    glColor4f(0.05f, 0.28f, 0.55f, 0.02f); glVertex3f(x1, FLOOR + 0.03f, z + 7.5f); glVertex3f(x0, FLOOR + 0.03f, z + 7.5f);
    glEnd();
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void drawWallExhibitX(float x, float dir, float z0, float z1, float y0, float y1) {
    float ox = x + dir * 0.12f;
    glColor3f(0.04f, 0.05f, 0.07f);
    quadN(dir, 0, 0, x + dir * 0.06f, y0 - 0.4f, z0 - 0.4f, x + dir * 0.06f, y0 - 0.4f, z1 + 0.4f,
                     x + dir * 0.06f, y1 + 0.4f, z1 + 0.4f, x + dir * 0.06f, y1 + 0.4f, z0 - 0.4f);

    glBegin(GL_QUADS);
    glColor3f(0.04f, 0.26f, 0.56f); glVertex3f(ox, y0, z0); glVertex3f(ox, y0, z1);
    glColor3f(0.10f, 0.66f, 0.92f); glVertex3f(ox, y1, z1); glVertex3f(ox, y1, z0);
    glEnd();

    glColor3f(0.76f, 0.72f, 0.56f);
    quadN(dir, 0, 0, ox + dir * 0.03f, y0, z0, ox + dir * 0.03f, y0, z1,
                     ox + dir * 0.03f, y0 + 1.0f, z1, ox + dir * 0.03f, y0 + 1.0f, z0);

    glColor3f(0.14f, 0.58f, 0.26f);
    glBegin(GL_TRIANGLES);
    glVertex3f(ox + dir * 0.05f, y0 + 0.8f, z0 + 1.4f);
    glVertex3f(ox + dir * 0.05f, y0 + 0.8f, z0 + 3.6f);
    glVertex3f(ox + dir * 0.05f, y0 + 5.0f, z0 + 2.4f);
    glEnd();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glBegin(GL_QUADS);
    glColor4f(0.10f, 0.58f, 0.88f, 0.25f); glVertex3f(x + dir * 0.5f, FLOOR + 0.03f, z0); glVertex3f(x + dir * 0.5f, FLOOR + 0.03f, z1);
    glColor4f(0.05f, 0.28f, 0.55f, 0.02f); glVertex3f(x + dir * 7.5f, FLOOR + 0.03f, z1); glVertex3f(x + dir * 7.5f, FLOOR + 0.03f, z0);
    glEnd();
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void drawGalleryLightsAndExhibits() {
    glDisable(GL_LIGHTING);

    drawWallExhibitZ(Z0, -14.0f, 14.0f, 0.5f, 10.5f);
    drawWallExhibitX(X0,  1.0f, -14.0f, -2.0f, 0.5f, 10.5f);
    drawWallExhibitX(X0,  1.0f,   2.0f, 14.0f, 0.5f, 10.5f);
    drawWallExhibitX(X1, -1.0f, -14.0f, -2.0f, 0.5f, 10.5f);
    drawWallExhibitX(X1, -1.0f,   2.0f, 14.0f, 0.5f, 10.5f);

    float ledB = mixf(0.65f, 1.0f, dayFactor);
    glColor3f(0.90f * ledB, 0.96f * ledB, 1.0f * ledB);

    quadN(0, -1, 0, X0 + 0.3f, CEIL - 0.15f, Z0 + 0.2f, X1 - 0.3f, CEIL - 0.15f, Z0 + 0.2f,
                    X1 - 0.3f, CEIL - 0.15f, Z0 + 0.55f, X0 + 0.3f, CEIL - 0.15f, Z0 + 0.55f);
    quadN(0, -1, 0, X0 + 0.2f, CEIL - 0.15f, Z0 + 0.3f, X0 + 0.55f, CEIL - 0.15f, Z0 + 0.3f,
                    X0 + 0.55f, CEIL - 0.15f, Z1 - 0.3f, X0 + 0.2f, CEIL - 0.15f, Z1 - 0.3f);
    quadN(0, -1, 0, X1 - 0.55f, CEIL - 0.15f, Z0 + 0.3f, X1 - 0.2f, CEIL - 0.15f, Z0 + 0.3f,
                    X1 - 0.2f, CEIL - 0.15f, Z1 - 0.3f, X1 - 0.55f, CEIL - 0.15f, Z1 - 0.3f);

    quadN(0, 1, 0, X0 + 0.2f, FLOOR + 0.05f, Z0 + 0.2f, X0 + 0.5f, FLOOR + 0.05f, Z0 + 0.2f,
                   X0 + 0.5f, FLOOR + 0.05f, Z1 - 0.2f, X0 + 0.2f, FLOOR + 0.05f, Z1 - 0.2f);
    quadN(0, 1, 0, X1 - 0.5f, FLOOR + 0.05f, Z0 + 0.2f, X1 - 0.2f, FLOOR + 0.05f, Z0 + 0.2f,
                   X1 - 0.2f, FLOOR + 0.05f, Z1 - 0.2f, X1 - 0.5f, FLOOR + 0.05f, Z1 - 0.2f);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glColor4f(0.85f, 0.95f, 1.0f, mixf(0.55f, 0.38f, dayFactor));
    glPushMatrix();
    glTranslatef(AQ_X, 0.0f, AQ_Z);
    quadN(0, 1, 0, -11.4f, FLOOR + 0.04f, -8.8f, -11.4f, FLOOR + 0.04f, 8.8f,
                    11.4f, FLOOR + 0.04f,  8.8f,  11.4f, FLOOR + 0.04f, -8.8f);
    glPopMatrix();
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    glPushMatrix();
    glTranslatef(AQ_X, 0.0f, AQ_Z);
    glColor3f(0.85f, 0.97f, 1.0f);
    quadN(0, -1, 0,
          -TANK_WIDTH * 0.44f, TANK_HEIGHT + 0.02f, -1.2f,
           TANK_WIDTH * 0.44f, TANK_HEIGHT + 0.02f, -1.2f,
           TANK_WIDTH * 0.44f, TANK_HEIGHT + 0.02f,  1.2f,
          -TANK_WIDTH * 0.44f, TANK_HEIGHT + 0.02f,  1.2f);
    glPopMatrix();
}

} // namespace

void drawRoomBackdrop() {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_LIGHTING);
    glDisable(GL_FOG);
    glDisable(GL_BLEND);
    glDisable(GL_CULL_FACE);
    glDepthMask(GL_TRUE);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    GLfloat matSpec[] = { 0.18f, 0.20f, 0.22f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matSpec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 28.0f);

    updateVisitors();

    drawGlossyMarbleFloor();
    drawGalleryShell();
    drawCentralIslandPedestal();
    drawGalleryLightsAndExhibits();

    for (int i = 0; i < 3; ++i) {
        drawOneVisitor(visitors[i]);
    }

    glDisable(GL_COLOR_MATERIAL);
    glPopAttrib();
}
