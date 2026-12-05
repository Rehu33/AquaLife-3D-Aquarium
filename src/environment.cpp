#include "environment.h"
#include <GL/freeglut.h>
#include <cmath>
#include <cstdlib>

namespace {

float rnd01() { return (float)rand() / (float)RAND_MAX; }
float rndRange(float a, float b) { return a + (b - a) * rnd01(); }

float hashf(int i) {
    unsigned int n = (unsigned int)i * 2654435761u;
    return (float)(n & 0xFFFFu) / 65535.0f;
}

// Two prominent vertical bubble streams (left-center and right-center behind rocks)
const float EMIT_X[2] = { -4.8f,  5.2f };
const float EMIT_Z[2] = { -3.2f, -3.5f };

void resetBubble(Bubble& b, bool randomHeight) {
    int e = rand() % 2;
    b.x = EMIT_X[e] + rndRange(-0.45f, 0.45f);
    b.z = EMIT_Z[e] + rndRange(-0.45f, 0.45f);
    b.y = randomHeight ? rndRange(0.45f, WATER_LEVEL - 0.5f) : 0.45f;
    b.speed = rndRange(1.2f, 2.5f);
    b.size = rndRange(0.045f, 0.13f);
    b.wobbleOffset = rndRange(0.0f, 6.28f);
}

void sandVertex(float x, float z) {
    const float e = 0.05f;
    float h = sandHeight(x, z);
    float dhdx = (sandHeight(x + e, z) - sandHeight(x - e, z)) / (2.0f * e);
    float dhdz = (sandHeight(x, z + e) - sandHeight(x, z - e)) / (2.0f * e);
    float nl = std::sqrt(dhdx * dhdx + 1.0f + dhdz * dhdz);
    glNormal3f(-dhdx / nl, 1.0f / nl, -dhdz / nl);
    glVertex3f(x, h, z);
}

struct Rock { float x, z, s, yaw; int col; };

// Two craggy reef-rock clusters (left and right) leaving an open central swimming channel
const Rock ROCKS[] = {
    // Left reef cluster
    {-6.8f, -2.5f, 1.35f,  15.0f, 0},
    {-5.4f, -1.6f, 1.05f,  60.0f, 1},
    {-7.6f, -0.4f, 0.90f, -25.0f, 2},
    {-6.2f,  1.2f, 0.80f,  40.0f, 3},
    {-4.5f, -3.4f, 0.75f,  85.0f, 0},
    {-8.0f, -3.8f, 0.95f, -10.0f, 3},

    // Right reef cluster
    { 6.6f, -2.6f, 1.40f, -20.0f, 0},
    { 5.2f, -1.4f, 1.00f,  50.0f, 2},
    { 7.5f,  0.2f, 0.88f,  30.0f, 1},
    { 6.0f,  1.6f, 0.78f, -45.0f, 3},
    { 4.3f, -3.6f, 0.72f,  10.0f, 1},
    { 7.8f, -4.0f, 0.92f,  75.0f, 3}
};

const float ROCK_COL[4][3] = {
    {0.44f, 0.45f, 0.46f},   // reef grey
    {0.38f, 0.39f, 0.38f},   // dark stone
    {0.52f, 0.51f, 0.48f},   // pale reef rock
    {0.33f, 0.35f, 0.37f}    // slate
};

void drawLightRibbon(float centerX, float centerZ, float phase, bool horizontalX) {
    const int verticalSteps = 12;
    const int widthSteps = 8;
    const float topY = WATER_LEVEL - 0.35f;
    const float bottomY = 0.45f;

    float brightness = 0.85f + 0.15f * std::sin(globalTime * 0.6f + phase);
    float nightFactor = mixf(0.55f, 1.0f, dayFactor);

    for (int row = 0; row < verticalSteps; ++row) {
        glBegin(GL_QUAD_STRIP);
        for (int col = 0; col <= widthSteps; ++col) {
            float across = -1.0f + 2.0f * col / static_cast<float>(widthSteps);
            float sideFade = 1.0f - across * across;

            for (int edge = 0; edge < 2; ++edge) {
                float t = (row + edge) / static_cast<float>(verticalSteps);
                float y = topY + (bottomY - topY) * t;
                float halfWidth = 0.22f + 0.72f * t;
                float sway = std::sin(globalTime * 0.4f + phase + t) * 0.18f;

                float x = centerX + 0.75f * t + sway;
                float z = centerZ + 0.25f * t;
                if (horizontalX) x += across * halfWidth;
                else             z += across * halfWidth;

                float topFade = clamp01(t / 0.12f);
                float bottomFade = 1.0f - t;
                float alpha = 0.11f * brightness * sideFade * topFade * bottomFade * nightFactor;

                glColor4f(0.70f, 0.90f, 1.0f, alpha);
                glVertex3f(x, y, z);
            }
        }
        glEnd();
    }
}

void drawOnePlant(const Plant& p) {
    const int leaves = p.segments;
    const float greens[3][3] = {
        {0.14f, 0.56f, 0.20f},
        {0.20f, 0.68f, 0.24f},
        {0.10f, 0.45f, 0.17f}
    };

    glPushMatrix();
    glTranslatef(p.x, sandHeight(p.x, p.z) - 0.03f, p.z);

    for (int i = 0; i < leaves; i++) {
        float a    = i * 2.0f * (float)M_PI / leaves + p.swayOffset * 0.5f;
        float tilt = (p.height > 4.0f)
            ? (0.14f + 0.18f * ((i % 3) / 2.0f))
            : (0.28f + 0.28f * ((i % 3) / 2.0f));
        float len  = p.height * (0.76f + 0.24f * ((i * 7) % 5) / 4.0f);
        float sway = std::sin(globalTime * 0.95f + p.swayOffset + i * 0.45f) * 0.32f * (0.6f + 0.2f * (i % 2));

        float dx = std::cos(a) * std::sin(tilt);
        float dy = std::cos(tilt);
        float dz = std::sin(a) * std::sin(tilt);
        float sxv = -dz, szv = dx;
        float sl = std::sqrt(sxv * sxv + szv * szv);
        if (sl < 1e-4f) { sxv = 1.0f; szv = 0.0f; sl = 1.0f; }
        sxv /= sl; szv /= sl;

        float nx = dy * szv, ny = dz * sxv - dx * szv, nz = -dy * sxv;
        float nl = std::sqrt(nx * nx + ny * ny + nz * nz);
        if (nl > 1e-5f) { nx /= nl; ny /= nl; nz /= nl; }

        float w0 = 0.11f, w1 = (p.height > 4.0f) ? 0.19f : 0.24f;
        float tM = 0.55f;

        auto point = [&](float t, float w, float& ox, float& oy, float& oz) {
            ox = dx * len * t + sxv * w + sway * t * t;
            oy = dy * len * t;
            oz = dz * len * t + szv * w;
        };

        float L0x, L0y, L0z, R0x, R0y, R0z, L1x, L1y, L1z, R1x, R1y, R1z, Tx, Ty, Tz;
        point(0.0f, +w0, L0x, L0y, L0z);
        point(0.0f, -w0, R0x, R0y, R0z);
        point(tM,   +w1, L1x, L1y, L1z);
        point(tM,   -w1, R1x, R1y, R1z);
        point(1.0f,  0.0f, Tx, Ty, Tz);

        const float* c = greens[i % 3];
        GLfloat mat[4] = { c[0], c[1], c[2], 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, mat);

        glBegin(GL_TRIANGLES);
        glNormal3f(nx, ny, nz);
        glVertex3f(L0x, L0y, L0z); glVertex3f(L1x, L1y, L1z); glVertex3f(R1x, R1y, R1z);
        glVertex3f(L0x, L0y, L0z); glVertex3f(R1x, R1y, R1z); glVertex3f(R0x, R0y, R0z);
        glVertex3f(L1x, L1y, L1z); glVertex3f(Tx, Ty, Tz);    glVertex3f(R1x, R1y, R1z);
        glEnd();
    }
    glPopMatrix();
}

} // namespace

float sandHeight(float x, float z) {
    return 0.28f
         + 0.12f * std::sin(x * 0.65f) * std::cos(z * 0.85f)
         + 0.05f * std::sin(x * 2.1f + z * 1.5f);
}

void initEnvironment() {
    bubbles.clear();
    for (int i = 0; i < 96; i++) {
        Bubble b;
        resetBubble(b, true);
        bubbles.push_back(b);
    }

    plants.clear();
    struct PlantSpec { float x, z, h; int leaves; };
    const PlantSpec specs[] = {
        // Back-left tall stem plants
        {-8.8f, -5.6f, 6.2f, 8}, {-7.6f, -5.8f, 5.6f, 7},
        {-9.0f, -3.5f, 5.2f, 7}, {-8.4f, -1.8f, 4.4f, 7},
        // Back-right tall stem plants
        { 8.6f, -5.4f, 6.0f, 8}, { 7.4f, -5.8f, 5.4f, 7},
        { 8.8f, -2.8f, 5.0f, 7}, { 8.3f, -0.8f, 4.2f, 7},
        // Left rock-base bright rosettes
        {-5.2f,  1.8f, 2.2f, 8}, {-7.2f,  2.6f, 2.5f, 8}, {-4.2f, -0.6f, 2.0f, 7},
        // Right rock-base bright rosettes
        { 5.0f,  2.0f, 2.3f, 8}, { 7.1f,  2.4f, 2.4f, 8}, { 4.1f, -0.5f, 1.9f, 7}
    };

    for (const auto& s : specs) {
        Plant p;
        p.x = s.x;
        p.z = s.z;
        p.height = s.h;
        p.segments = s.leaves;
        p.segmentLength = 0.0f;
        p.swayOffset = rndRange(0.0f, 6.28f);
        plants.push_back(p);
    }
}

void updateBubbles(float dt) {
    for (auto& b : bubbles) {
        b.y += b.speed * dt;
        if (b.y > WATER_LEVEL - 0.25f) {
            resetBubble(b, false);
        }
    }
}

void drawSandBottom() {
    GLfloat noSpec[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, noSpec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 0.0f);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    const int NX = 28, NZ = 20;
    const float x0 = -TANK_WIDTH / 2.0f, z0 = -TANK_DEPTH / 2.0f;
    const float dx = TANK_WIDTH / NX, dz = TANK_DEPTH / NZ;

    for (int i = 0; i < NX; i++) {
        for (int j = 0; j < NZ; j++) {
            float xa = x0 + i * dx, xb = xa + dx;
            float za = z0 + j * dz, zb = za + dz;
            float h = hashf(i * 31 + j * 7);
            glColor3f(0.95f - 0.04f * h, 0.93f - 0.04f * h, 0.87f - 0.05f * h);

            // Counter-clockwise winding from above (+Y front face)
            glBegin(GL_QUADS);
            sandVertex(xa, za);
            sandVertex(xa, zb);
            sandVertex(xb, zb);
            sandVertex(xb, za);
            glEnd();
        }
    }
    glDisable(GL_COLOR_MATERIAL);
}

void drawRocks() {
    GLfloat spec[] = { 0.06f, 0.06f, 0.06f, 1.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, spec);
    glMaterialf(GL_FRONT, GL_SHININESS, 6.0f);

    for (const Rock& r : ROCKS) {
        GLfloat c[4] = { ROCK_COL[r.col][0], ROCK_COL[r.col][1], ROCK_COL[r.col][2], 1.0f };
        glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, c);

        float baseY = sandHeight(r.x, r.z);

        glPushMatrix();
        glTranslatef(r.x, baseY + r.s * 0.40f, r.z);
        glRotatef(r.yaw, 0.0f, 1.0f, 0.0f);
        glScalef(r.s * 1.35f, r.s * 0.90f, r.s * 1.05f);
        glutSolidSphere(1.0, 12, 9);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(r.x + r.s * 0.30f, baseY + r.s * 0.85f, r.z - r.s * 0.18f);
        glRotatef(r.yaw + 38.0f, 0.0f, 1.0f, 0.0f);
        glScalef(r.s * 0.72f, r.s * 0.62f, r.s * 0.68f);
        glutSolidSphere(1.0, 10, 8);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(r.x - r.s * 0.45f, baseY + r.s * 0.28f, r.z + r.s * 0.32f);
        glRotatef(r.yaw - 25.0f, 0.0f, 1.0f, 0.0f);
        glScalef(r.s * 0.60f, r.s * 0.45f, r.s * 0.55f);
        glutSolidSphere(1.0, 9, 7);
        glPopMatrix();
    }
}

void drawPlants() {
    GLfloat noSpecular[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, noSpecular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 0.0f);

    for (const auto& p : plants) {
        drawOnePlant(p);
    }
}

void drawBubbles() {
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_LIGHTING_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    GLfloat bubbleAmb[]  = { 0.85f, 0.95f, 1.00f, 0.42f };
    GLfloat bubbleDif[]  = { 0.92f, 0.97f, 1.00f, 0.42f };
    GLfloat bubbleSpec[] = { 1.00f, 1.00f, 1.00f, 1.00f };
    GLfloat bubbleEmit[] = { 0.32f, 0.44f, 0.52f, 1.00f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,  bubbleAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,  bubbleDif);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, bubbleSpec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, bubbleEmit);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 110.0f);

    for (const auto& b : bubbles) {
        glPushMatrix();
        float wobbleX = std::sin(globalTime * 3.0f + b.wobbleOffset) * 0.18f;
        float wobbleZ = std::cos(globalTime * 3.0f + b.wobbleOffset) * 0.18f;
        glTranslatef(b.x + wobbleX, b.y, b.z + wobbleZ);
        glutSolidSphere(b.size, 10, 10);
        glPopMatrix();
    }

    glPopAttrib();
}

void drawLightRays() {
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT |
                 GL_CURRENT_BIT | GL_LIGHTING_BIT);

    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glDisable(GL_CULL_FACE);
    glShadeModel(GL_SMOOTH);

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);

    const float positions[3][2] = {
        {-5.2f, -2.5f},
        { 0.0f, -0.5f},
        { 4.8f, -2.2f}
    };

    for (int i = 0; i < 3; ++i) {
        float phase = i * 1.7f;
        drawLightRibbon(positions[i][0], positions[i][1], phase, true);
        drawLightRibbon(positions[i][0], positions[i][1], phase, false);
    }

    glPopAttrib();
}