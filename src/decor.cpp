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
    GLfloat c[4]    = { r, g, b, 1.0f };
    GLfloat spec[4] = { 0.12f, 0.12f, 0.12f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, c);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shine);
}

// Weathered sunken shipwreck with tapered hull, rails, and moss seated on sandHeight
void drawShipwreck(float x, float z) {
    float y0 = sandHeight(x, z);
    glPushMatrix();
    glTranslatef(x, y0 - 0.08f, z);
    glRotatef(-18.0f, 0.0f, 1.0f, 0.0f);
    glRotatef(7.0f, 0.0f, 0.0f, 1.0f);

    // Tapered weathered wooden hull (narrower at keel, wider at deck)
    setMat(0.30f, 0.22f, 0.15f, 5.0f);
    glBegin(GL_QUADS);
    // Starboard (+Z) sloped hull side
    glNormal3f(0.0f, -0.25f, 0.97f);
    glVertex3f(-2.0f, 0.05f, 0.55f); glVertex3f(1.8f, 0.05f, 0.45f);
    glVertex3f( 2.1f, 1.05f, 0.85f); glVertex3f(-2.2f, 1.10f, 0.92f);
    // Port (-Z) sloped hull side
    glNormal3f(0.0f, -0.25f, -0.97f);
    glVertex3f( 1.8f, 0.05f, -0.45f); glVertex3f(-2.0f, 0.05f, -0.55f);
    glVertex3f(-2.2f, 1.10f, -0.92f); glVertex3f( 2.1f, 1.05f, -0.85f);
    // Stern transom
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-2.0f, 0.05f, -0.55f); glVertex3f(-2.0f, 0.05f, 0.55f);
    glVertex3f(-2.2f, 1.10f,  0.92f); glVertex3f(-2.2f, 1.10f, -0.92f);
    // Wooden deck
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-2.2f, 1.08f, -0.90f); glVertex3f(-2.2f, 1.08f, 0.90f);
    glVertex3f( 2.1f, 1.03f,  0.83f); glVertex3f( 2.1f, 1.03f, -0.83f);
    glEnd();

    // Pointed bow prow
    glPushMatrix();
    glTranslatef(2.0f, 0.56f, 0.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glScalef(0.82f, 0.55f, 1.0f);
    glutSolidCone(1.0, 1.45, 8, 2);
    glPopMatrix();

    // Deck side rails & posts
    setMat(0.24f, 0.17f, 0.12f, 4.0f);
    for (int s = -1; s <= 1; s += 2) {
        glPushMatrix();
        glTranslatef(-0.1f, 1.32f, 0.84f * s);
        glScalef(3.8f, 0.07f, 0.07f);
        glutSolidCube(1.0);
        glPopMatrix();
        for (float px = -1.8f; px <= 1.6f; px += 0.85f) {
            glPushMatrix();
            glTranslatef(px, 1.18f, 0.84f * s);
            glScalef(0.07f, 0.28f, 0.07f);
            glutSolidCube(1.0);
            glPopMatrix();
        }
    }

    // Raised stern cabin
    setMat(0.26f, 0.19f, 0.13f, 5.0f);
    glPushMatrix();
    glTranslatef(-1.25f, 1.42f, 0.0f);
    glScalef(1.55f, 0.72f, 1.28f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Broken main mast + tilted yardarm
    setMat(0.22f, 0.16f, 0.11f, 4.0f);
    glPushMatrix();
    glTranslatef(0.45f, 1.00f, 0.0f);
    glRotatef(-82.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric(), 0.075f, 0.045f, 2.45f, 8, 1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.45f, 2.45f, -0.75f);
    glRotatef(18.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric(), 0.042f, 0.042f, 1.50f, 6, 1);
    glPopMatrix();

    // Soft green moss/algae patches
    setMat(0.18f, 0.42f, 0.22f, 4.0f);
    glPushMatrix();
    glTranslatef(-0.35f, 1.12f, 0.45f);
    glScalef(1.20f, 0.22f, 0.60f);
    glutSolidSphere(0.52, 8, 6);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(1.25f, 1.00f, -0.32f);
    glScalef(0.85f, 0.20f, 0.52f);
    glutSolidSphere(0.48, 8, 6);
    glPopMatrix();

    glPopMatrix();
}

// Dark vertical internal filter/intake column in the back-right corner (video_2)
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

    setMat(0.08f, 0.09f, 0.11f, 14.0f);
    glPushMatrix();
    glTranslatef(0.0f, yBot + 0.55f, 0.0f);
    glScalef(0.88f, 1.35f, 0.88f);
    glutSolidCube(1.0);
    glPopMatrix();

    glPopMatrix();
}

void drawStarfish(float x, float z, float size, float yaw) {
    setMat(0.92f, 0.44f, 0.18f, 6.0f);
    glPushMatrix();
    glTranslatef(x, sandHeight(x, z) + 0.05f, z);
    glRotatef(yaw, 0.0f, 1.0f, 0.0f);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0.0f, 0.04f, 0.0f);
    for (int i = 0; i <= 10; i++) {
        float a = i * (2.0f * (float)M_PI / 10.0f);
        float r = (i % 2 == 0) ? size : size * 0.42f;
        glVertex3f(r * std::cos(a), 0.0f, r * std::sin(a));
    }
    glEnd();
    glPopMatrix();
}

void drawShell(float x, float z, float s, float r, float g, float b) {
    setMat(r, g, b, 24.0f);
    glPushMatrix();
    glTranslatef(x, sandHeight(x, z) + 0.10f * s, z);
    glScalef(s, s * 0.52f, s * 0.82f);
    glutSolidSphere(0.5, 10, 8);
    glPopMatrix();
}

} // namespace

void drawDecor() {
    drawShipwreck(0.4f, -3.6f);
    drawFilterColumn();

    drawStarfish(-3.6f, 2.2f, 0.55f, 25.0f);
    drawShell(-4.8f, 3.2f, 0.42f, 0.94f, 0.88f, 0.80f);
    drawShell( 4.2f, 3.0f, 0.38f, 0.92f, 0.84f, 0.78f);
}