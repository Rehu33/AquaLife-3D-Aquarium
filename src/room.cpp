#include "room.h"
#include <GL/freeglut.h>
#include <cmath>
#include "common.h"

namespace {

const float X0 = -30.0f, X1 = 30.0f;
const float Z0 = -26.0f, Z1 = 26.0f;
const float FLOOR = -6.0f, CEIL = 25.0f;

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
    // +Y top
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(x0, y1, z0); glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1); glVertex3f(x1, y1, z0);
    // -Y bottom
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0); glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    // +Z front
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(x0, y0, z1); glVertex3f(x1, y0, z1); glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
    // -Z back
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(x1, y0, z0); glVertex3f(x0, y0, z0); glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
    // +X right
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(x1, y0, z1); glVertex3f(x1, y0, z0); glVertex3f(x1, y1, z0); glVertex3f(x1, y1, z1);
    // -X left
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(x0, y0, z0); glVertex3f(x0, y0, z1); glVertex3f(x0, y1, z1); glVertex3f(x0, y1, z0);
    glEnd();
}

void drawFloor() {
    const float plankW = 3.0f;
    int n = (int)((X1 - X0) / plankW);
    for (int i = 0; i < n; i++) {
        float x0 = X0 + i * plankW;
        if (i % 2 == 0) setColorDayNight(0.52f, 0.37f, 0.24f, 0.24f, 0.17f, 0.11f);
        else            setColorDayNight(0.46f, 0.32f, 0.20f, 0.21f, 0.15f, 0.09f);
        quadN(0.0f, 1.0f, 0.0f,
              x0, FLOOR, Z0,
              x0, FLOOR, Z1,
              x0 + plankW, FLOOR, Z1,
              x0 + plankW, FLOOR, Z0);
    }
}

void drawWallsAndFeaturePanel() {
    // Warm-gray minimalist walls
    setColorDayNight(0.80f, 0.77f, 0.72f, 0.28f, 0.28f, 0.32f);

    quadN(0.0f, 0.0f, 1.0f,  X0, FLOOR, Z0, X1, FLOOR, Z0, X1, CEIL, Z0, X0, CEIL, Z0);
    quadN(1.0f, 0.0f, 0.0f,  X0, FLOOR, Z0, X0, FLOOR, Z1, X0, CEIL, Z1, X0, CEIL, Z0);
    quadN(-1.0f, 0.0f, 0.0f, X1, FLOOR, Z1, X1, FLOOR, Z0, X1, CEIL, Z0, X1, CEIL, Z1);
    quadN(0.0f, 0.0f, -1.0f, X1, FLOOR, Z1, X0, FLOOR, Z1, X0, CEIL, Z1, X1, CEIL, Z1);

    // Matte dark charcoal recessed center feature panel behind aquarium
    setColorDayNight(0.11f, 0.12f, 0.14f, 0.06f, 0.07f, 0.09f);
    litBox(-13.5f, 13.5f, FLOOR + 0.7f, CEIL - 1.5f, Z0, Z0 + 0.35f);

    // Rich walnut vertical wood slats flanking the center panel
    const float slatStartY = FLOOR + 0.7f;
    const float slatEndY   = CEIL - 1.5f;
    const float slatStep   = 1.15f;

    for (int i = 0; i < 10; i++) {
        float xa = -25.0f + i * slatStep;
        float xb = xa + 0.72f;
        if (i % 2 == 0) setColorDayNight(0.36f, 0.24f, 0.15f, 0.18f, 0.12f, 0.08f);
        else            setColorDayNight(0.31f, 0.20f, 0.12f, 0.15f, 0.10f, 0.06f);
        litBox(xa, xb, slatStartY, slatEndY, Z0, Z0 + 0.55f);
    }

    for (int i = 0; i < 10; i++) {
        float xa = 14.0f + i * slatStep;
        float xb = xa + 0.72f;
        if (i % 2 == 0) setColorDayNight(0.36f, 0.24f, 0.15f, 0.18f, 0.12f, 0.08f);
        else            setColorDayNight(0.31f, 0.20f, 0.12f, 0.15f, 0.10f, 0.06f);
        litBox(xa, xb, slatStartY, slatEndY, Z0, Z0 + 0.55f);
    }

    // Dark charcoal baseboards along all 4 walls
    setColorDayNight(0.11f, 0.11f, 0.13f, 0.06f, 0.06f, 0.08f);
    litBox(X0, X1, FLOOR, FLOOR + 0.75f, Z0, Z0 + 0.35f);
    litBox(X0, X1, FLOOR, FLOOR + 0.75f, Z1 - 0.35f, Z1);
    litBox(X0, X0 + 0.35f, FLOOR, FLOOR + 0.75f, Z0, Z1);
    litBox(X1 - 0.35f, X1, FLOOR, FLOOR + 0.75f, Z0, Z1);
}

void drawTrayCeiling() {
    setColorDayNight(0.90f, 0.89f, 0.87f, 0.32f, 0.32f, 0.36f);
    quadN(0.0f, -1.0f, 0.0f, X0, CEIL, Z1, X1, CEIL, Z1, X1, CEIL, Z0, X0, CEIL, Z0);

    const float dropY = CEIL - 1.3f;
    const float border = 5.5f;
    setColorDayNight(0.85f, 0.84f, 0.82f, 0.28f, 0.28f, 0.32f);
    litBox(X0, X1, dropY, CEIL, Z0, Z0 + border);
    litBox(X0, X1, dropY, CEIL, Z1 - border, Z1);
    litBox(X0, X0 + border, dropY, CEIL, Z0 + border, Z1 - border);
    litBox(X1 - border, X1, dropY, CEIL, Z0 + border, Z1 - border);
}

void drawCabinetAndCanopy() {
    glPushMatrix();
    glTranslatef(AQ_X, 0.0f, AQ_Z);

    const float hw = TANK_WIDTH * 0.5f;
    const float hd = TANK_DEPTH * 0.5f;

    // Recessed dark kickplate base
    setColorDayNight(0.12f, 0.09f, 0.06f, 0.06f, 0.04f, 0.03f);
    litBox(-hw - 0.2f, hw + 0.2f, FLOOR, FLOOR + 0.65f, -hd - 0.1f, hd - 0.2f);

    // Main dark walnut cabinet body
    setColorDayNight(0.24f, 0.16f, 0.10f, 0.12f, 0.08f, 0.05f);
    litBox(-hw - 0.6f, hw + 0.6f, FLOOR + 0.65f, -0.55f, -hd - 0.5f, hd + 0.5f);

    // Top walnut counter slab
    setColorDayNight(0.29f, 0.19f, 0.12f, 0.15f, 0.10f, 0.06f);
    litBox(-hw - 0.85f, hw + 0.85f, -0.55f, 0.0f, -hd - 0.75f, hd + 0.75f);

    // Three paneled front cabinet doors
    const float doorY0 = FLOOR + 0.95f;
    const float doorY1 = -0.85f;
    const float doorZ0 = hd + 0.50f;
    const float doorZ1 = hd + 0.65f;
    const float doorX[3][2] = {
        { -10.3f, -3.55f },
        {  -3.35f,  3.35f },
        {   3.55f, 10.3f }
    };
    setColorDayNight(0.28f, 0.18f, 0.11f, 0.14f, 0.09f, 0.06f);
    for (int d = 0; d < 3; d++) {
        litBox(doorX[d][0], doorX[d][1], doorY0, doorY1, doorZ0, doorZ1);
    }

    // Vertical metallic silver handles
    setColorDayNight(0.76f, 0.78f, 0.82f, 0.44f, 0.46f, 0.50f);
    const float handleX[3] = { -4.1f, 2.8f, 4.1f };
    for (int d = 0; d < 3; d++) {
        litBox(handleX[d] - 0.12f, handleX[d] + 0.12f, -3.6f, -1.6f, doorZ1, doorZ1 + 0.22f);
    }

    // Matching dark walnut top canopy frame
    setColorDayNight(0.24f, 0.16f, 0.10f, 0.12f, 0.08f, 0.05f);
    const float cY0 = TANK_HEIGHT - 0.15f;
    const float cY1 = TANK_HEIGHT + 1.05f;
    litBox(-hw - 0.45f, hw + 0.45f, cY0, cY1, -hd - 0.45f, -hd + 0.25f);
    litBox(-hw - 0.45f, hw + 0.45f, cY0, cY1,  hd - 0.25f,  hd + 0.45f);
    litBox(-hw - 0.45f, -hw + 0.25f, cY0, cY1, -hd - 0.45f, hd + 0.45f);
    litBox( hw - 0.25f,  hw + 0.45f, cY0, cY1, -hd - 0.45f, hd + 0.45f);
    litBox(-hw - 0.45f, hw + 0.45f, cY1 - 0.20f, cY1, -hd - 0.45f, hd + 0.45f);

    glPopMatrix();
}

void drawEmissiveAccents() {
    glDisable(GL_LIGHTING);

    // 1) Warm vertical LED accent strips flanking the dark center feature panel
    const float stripY0 = FLOOR + 0.8f;
    const float stripY1 = CEIL - 1.6f;
    glColor3f(1.0f, 0.86f, 0.62f);
    quadN(0, 0, 1, -13.78f, stripY0, Z0 + 0.38f, -13.52f, stripY0, Z0 + 0.38f,
                   -13.52f, stripY1, Z0 + 0.38f, -13.78f, stripY1, Z0 + 0.38f);
    quadN(0, 0, 1,  13.52f, stripY0, Z0 + 0.38f,  13.78f, stripY0, Z0 + 0.38f,
                    13.78f, stripY1, Z0 + 0.38f,  13.52f, stripY1, Z0 + 0.38f);

    // 2) Warm recessed LED under-glow at base of cabinet
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glColor4f(1.0f, 0.78f, 0.45f, mixf(0.42f, 0.24f, dayFactor));
    glPushMatrix();
    glTranslatef(AQ_X, 0.0f, AQ_Z);
    quadN(0, 1, 0,
          -11.8f, FLOOR + 0.03f, -8.8f,
          -11.8f, FLOOR + 0.03f,  9.2f,
           11.8f, FLOOR + 0.03f,  9.2f,
           11.8f, FLOOR + 0.03f, -8.8f);
    glPopMatrix();
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    // 3) Perimeter recessed ceiling pot lights
    const float dropY = CEIL - 1.32f;
    const float potZ[3] = { -14.0f, 0.0f, 14.0f };
    const float potX[4] = { -22.0f, -8.0f, 8.0f, 22.0f };
    float potBright = mixf(0.65f, 1.0f, dayFactor);
    glColor3f(1.0f * potBright, 0.93f * potBright, 0.78f * potBright);

    for (int i = 0; i < 4; i++) {
        for (int s = 0; s < 2; s++) {
            float pz = (s == 0) ? (Z0 + 2.75f) : (Z1 - 2.75f);
            glPushMatrix();
            glTranslatef(potX[i], dropY, pz);
            glScalef(0.85f, 0.08f, 0.85f);
            glutSolidSphere(1.0, 12, 6);
            glPopMatrix();
        }
    }
    for (int j = 0; j < 3; j++) {
        for (int s = 0; s < 2; s++) {
            float px = (s == 0) ? (X0 + 2.75f) : (X1 - 2.75f);
            glPushMatrix();
            glTranslatef(px, dropY, potZ[j]);
            glScalef(0.85f, 0.08f, 0.85f);
            glutSolidSphere(1.0, 12, 6);
            glPopMatrix();
        }
    }

    // 4) Bright overhead cool-white LED bar inside the aquarium canopy
    glPushMatrix();
    glTranslatef(AQ_X, 0.0f, AQ_Z);
    glColor3f(0.85f, 0.96f, 1.0f);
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

    GLfloat matSpec[] = { 0.06f, 0.06f, 0.06f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matSpec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 10.0f);

    drawFloor();
    drawWallsAndFeaturePanel();
    drawTrayCeiling();
    drawCabinetAndCanopy();
    drawEmissiveAccents();

    glDisable(GL_COLOR_MATERIAL);
    glPopAttrib();
}