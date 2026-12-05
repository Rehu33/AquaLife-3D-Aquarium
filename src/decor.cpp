#include "decor.h"
#include <GL/freeglut.h>
#include <cmath>
#include "common.h"
#include "environment.h"

namespace {

GLUquadric* quadric() {
    static GLUquadric* q = nullptr;
    if (!q) {
        q = gluNewQuadric();
        gluQuadricNormals(q, GLU_SMOOTH);
    }
    return q;
}

void setMat(float r, float g, float b, float shine = 10.0f) {
    GLfloat c[4]      = { r, g, b, 1.0f };
    GLfloat spec[4]   = { 0.14f, 0.14f, 0.14f, 1.0f };
    GLfloat noEmit[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, c);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shine);
}

void setGlowMat(float r, float g, float b) {
    GLfloat c[4] = { r, g, b, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, c);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, c);
}

void drawCastle(float x, float z) {
    float y0 = sandHeight(x, z);
    glPushMatrix();
    glTranslatef(x, y0 - 0.05f, z);

    setMat(0.46f, 0.45f, 0.43f, 6.0f);
    glPushMatrix();
    glTranslatef(0.0f, 0.9f, 0.0f);
    glScalef(3.4f, 1.8f, 2.2f);
    glutSolidCube(1.0);
    glPopMatrix();

    setGlowMat(1.0f, 0.78f, 0.32f);
    glPushMatrix();
    glTranslatef(0.0f, 0.65f, 1.12f);
    glScalef(0.65f, 1.05f, 0.12f);
    glutSolidCube(1.0);
    glPopMatrix();

    struct Tower { float tx, tz, rad, h; };
    const Tower towers[3] = {
        {  0.0f, -0.1f, 0.62f, 3.6f },
        { -1.45f, 0.35f, 0.48f, 2.7f },
        {  1.45f, 0.35f, 0.48f, 2.7f }
    };

    for (const auto& t : towers) {
        setMat(0.50f, 0.48f, 0.45f, 8.0f);
        glPushMatrix();
        glTranslatef(t.tx, 0.0f, t.tz);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        gluCylinder(quadric(), t.rad, t.rad * 0.92f, t.h, 14, 1);
        glPopMatrix();

        setMat(0.24f, 0.34f, 0.46f, 18.0f);
        glPushMatrix();
        glTranslatef(t.tx, t.h, t.tz);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        glutSolidCone(t.rad * 1.25f, 1.25f, 14, 2);
        glPopMatrix();

        setGlowMat(1.0f, 0.82f, 0.38f);
        glPushMatrix();
        glTranslatef(t.tx, t.h * 0.68f, t.tz + t.rad * 0.94f);
        glScalef(0.22f, 0.36f, 0.12f);
        glutSolidCube(1.0);
        glPopMatrix();
    }

    setMat(0.5f, 0.5f, 0.5f);
    glPopMatrix();
}

void drawWaterfall(float x, float z) {
    float y0 = sandHeight(x, z);
    glPushMatrix();
    glTranslatef(x, y0, z);

    setMat(0.26f, 0.30f, 0.26f, 6.0f);
    const float tiers[3][4] = {
        { -0.6f, 2.6f, -0.8f, 1.5f },
        {  0.2f, 1.5f, -0.1f, 1.6f },
        {  0.9f, 0.6f,  0.6f, 1.4f }
    };
    for (int i = 0; i < 3; i++) {
        glPushMatrix();
        glTranslatef(tiers[i][0], tiers[i][1], tiers[i][2]);
        glScalef(tiers[i][3] * 1.25f, tiers[i][3] * 0.72f, tiers[i][3]);
        glutSolidSphere(1.0, 12, 8);
        glPopMatrix();
    }

    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    const int strips = 14;
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= strips; i++) {
        float t = (float)i / strips;
        float wy = 3.4f * (1.0f - t);
        float wx = -0.3f + 1.9f * t;
        float wz = -0.2f + 1.5f * t;
        float shimmer = 0.55f + 0.35f * std::sin(globalTime * 8.0f - t * 14.0f);
        float w = 0.45f + 0.25f * t;
        glColor4f(0.80f, 0.96f, 1.0f, shimmer * 0.78f);
        glVertex3f(wx - w * 0.4f, wy, wz + w * 0.4f);
        glVertex3f(wx + w * 0.4f, wy, wz - w * 0.4f);
    }
    glEnd();
    glPopAttrib();

    glPopMatrix();
}

void drawClamWithPearl(float x, float z) {
    float y0 = sandHeight(x, z);
    glPushMatrix();
    glTranslatef(x, y0 + 0.08f, z);
    glRotatef(25.0f, 0.0f, 1.0f, 0.0f);

    setMat(0.95f, 0.72f, 0.76f, 28.0f);
    glPushMatrix();
    glScalef(0.85f, 0.22f, 0.78f);
    glutSolidSphere(1.0, 14, 10);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.42f, -0.52f);
    glRotatef(-58.0f, 1.0f, 0.0f, 0.0f);
    glScalef(0.85f, 0.20f, 0.78f);
    glutSolidSphere(1.0, 14, 10);
    glPopMatrix();

    setGlowMat(1.0f, 0.98f, 0.90f);
    glPushMatrix();
    glTranslatef(0.0f, 0.28f, 0.05f);
    glutSolidSphere(0.28, 14, 12);
    glPopMatrix();

    setMat(0.5f, 0.5f, 0.5f);
    glPopMatrix();
}

void drawTreasureChest(float x, float z) {
    float y0 = sandHeight(x, z);
    glPushMatrix();
    glTranslatef(x, y0 + 0.02f, z);
    glRotatef(-28.0f, 0.0f, 1.0f, 0.0f);

    setMat(0.36f, 0.22f, 0.11f, 12.0f);
    glPushMatrix();
    glTranslatef(0.0f, 0.38f, 0.0f);
    glScalef(1.35f, 0.75f, 0.88f);
    glutSolidCube(1.0);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.85f, -0.44f);
    glRotatef(-48.0f, 1.0f, 0.0f, 0.0f);
    glScalef(1.38f, 0.22f, 0.88f);
    glutSolidCube(1.0);
    glPopMatrix();

    setGlowMat(1.0f, 0.84f, 0.18f);
    glPushMatrix();
    glTranslatef(0.0f, 0.74f, 0.04f);
    glScalef(0.55f, 0.26f, 0.36f);
    glutSolidSphere(1.0, 12, 8);
    glPopMatrix();

    setMat(0.5f, 0.5f, 0.5f);
    glPopMatrix();
}

void drawShipwreck(float x, float z) {
    float y0 = sandHeight(x, z);
    glPushMatrix();
    glTranslatef(x, y0 - 0.08f, z);
    glRotatef(-18.0f, 0.0f, 1.0f, 0.0f);
    glRotatef(7.0f, 0.0f, 0.0f, 1.0f);

    setMat(0.30f, 0.22f, 0.15f, 5.0f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -0.25f, 0.97f);
    glVertex3f(-2.0f, 0.05f, 0.55f); glVertex3f(1.8f, 0.05f, 0.45f);
    glVertex3f( 2.1f, 1.05f, 0.85f); glVertex3f(-2.2f, 1.10f, 0.92f);
    glNormal3f(0.0f, -0.25f, -0.97f);
    glVertex3f( 1.8f, 0.05f, -0.45f); glVertex3f(-2.0f, 0.05f, -0.55f);
    glVertex3f(-2.2f, 1.10f, -0.92f); glVertex3f( 2.1f, 1.05f, -0.85f);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-2.0f, 0.05f, -0.55f); glVertex3f(-2.0f, 0.05f, 0.55f);
    glVertex3f(-2.2f, 1.10f,  0.92f); glVertex3f(-2.2f, 1.10f, -0.92f);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-2.2f, 1.08f, -0.90f); glVertex3f(-2.2f, 1.08f, 0.90f);
    glVertex3f( 2.1f, 1.03f,  0.83f); glVertex3f( 2.1f, 1.03f, -0.83f);
    glEnd();

    glPushMatrix();
    glTranslatef(2.0f, 0.56f, 0.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glScalef(0.82f, 0.55f, 1.0f);
    glutSolidCone(1.0, 1.45, 8, 2);
    glPopMatrix();

    setMat(0.24f, 0.17f, 0.12f, 4.0f);
    glPushMatrix();
    glTranslatef(0.45f, 1.00f, 0.0f);
    glRotatef(-82.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric(), 0.075f, 0.045f, 2.45f, 8, 1);
    glPopMatrix();

    glPopMatrix();
}

void drawFilterColumn() {
    const float fx =  TANK_WIDTH * 0.5f - 1.15f;
    const float fz = -TANK_DEPTH * 0.5f + 1.05f;
    const float yTop = WATER_LEVEL - 0.15f;
    const float yBot = 1.6f;

    glPushMatrix();
    glTranslatef(fx, 0.0f, fz);

    setMat(0.11f, 0.12f, 0.14f, 22.0f);
    glPushMatrix();
    glTranslatef(0.0f, yTop - 0.9f, 0.0f);
    glScalef(1.15f, 1.75f, 1.15f);
    glutSolidCube(1.0);
    glPopMatrix();

    setMat(0.14f, 0.15f, 0.17f, 18.0f);
    glPushMatrix();
    glTranslatef(0.0f, yBot, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric(), 0.32f, 0.32f, yTop - yBot - 1.6f, 12, 1);
    glPopMatrix();

    glPopMatrix();
}

void drawStarfish(float x, float z, float size, float yaw) {
    setMat(0.98f, 0.45f, 0.12f, 6.0f);
    glPushMatrix();
    glTranslatef(x, sandHeight(x, z) + 0.05f, z);
    glRotatef(yaw, 0.0f, 1.0f, 0.0f);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0.0f, 0.05f, 0.0f);
    for (int i = 0; i <= 10; i++) {
        float a = i * (2.0f * (float)M_PI / 10.0f);
        float r = (i % 2 == 0) ? size : size * 0.42f;
        glVertex3f(r * std::cos(a), 0.0f, r * std::sin(a));
    }
    glEnd();
    glPopMatrix();
}

} // namespace

void drawDecor() {
    drawCastle(0.0f, -2.5f);
    drawWaterfall(-6.5f, -2.0f);
    drawClamWithPearl(-7.0f, 3.6f);
    drawShipwreck(5.4f, -2.0f);
    drawTreasureChest(6.2f, 2.8f);
    drawFilterColumn();
    drawStarfish(2.6f, 3.8f, 0.65f, 20.0f);
}
