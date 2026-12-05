#include <GL/freeglut.h>
#include <algorithm>
#include <cmath>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "room.h"
#include "decor.h"
#include "common.h"
#include "fish.h"
#include "environment.h"
#include "water.h"
#include "particles.h"

const float MIN_CAM_DIST    = 5.0f;
const float MAX_CAM_DIST    = 24.5f;
const float MIN_CAM_ANGLE_X = -10.0f;
const float MAX_CAM_ANGLE_X = 60.0f;
const float START_CAM_DIST  = 18.5f;

float cameraAngleX   = 10.0f;
float cameraAngleY   = 0.0f;
float cameraDistance = START_CAM_DIST;
int   winW = 1024, winH = 768;

bool  presetActive = false;
float presetAX = 10.0f, presetAY = 0.0f, presetD = START_CAM_DIST;

struct CamPreset { float ax, ay, d; };
const CamPreset PRESETS[7] = {
    { 10.0f,   0.0f, 18.5f},   // 1 front
    { 12.0f, -90.0f, 18.5f},   // 2 left
    { 12.0f,  90.0f, 18.5f},   // 3 right
    { 16.0f,  32.0f, 18.5f},   // 4 three-quarter
    { 60.0f,   0.0f, 19.0f},   // 5 top
    { 10.0f,   0.0f, 24.0f},   // 6 full room overview
    {  6.0f,   0.0f, 10.5f}    // 7 close-up
};

void applyPreset(int i) {
    presetAX = PRESETS[i].ax;
    presetAY = PRESETS[i].ay;
    presetD  = PRESETS[i].d;
    presetActive = true;
}

int lastTime = 0, lastMouseX = 0, lastMouseY = 0;
bool isDraggingCamera = false;

std::vector<Fish> schoolOfFish;

void initFish() {
    schoolOfFish.clear();

    schoolOfFish.push_back(Fish(-3.6f, 7.2f,  1.2f, 0.88f, speciesGoldfish()));
    schoolOfFish.push_back(Fish( 2.8f, 6.8f,  0.5f, 0.85f, speciesAngelfish()));
    schoolOfFish.push_back(Fish( 3.2f, 4.4f,  1.4f, 0.72f, speciesYellowTang()));
    schoolOfFish.push_back(Fish(-6.2f, 4.8f,  2.2f, 0.62f, speciesClownfish()));
    schoolOfFish.push_back(Fish(-4.5f, 3.6f,  3.0f, 0.50f, speciesClownfish()));
    schoolOfFish.push_back(Fish( 5.5f, 6.0f,  1.8f, 0.56f, speciesBlueDamsel()));
    schoolOfFish.push_back(Fish(-1.8f, 5.8f,  1.5f, 0.42f, speciesRedLine()));
    schoolOfFish.push_back(Fish(-1.2f, 5.3f,  2.0f, 0.40f, speciesRedLine()));

    schoolOfFish.push_back(Fish(-0.8f, 7.6f, -0.5f, 0.72f, speciesJellyfish()));
    schoolOfFish.push_back(Fish( 0.6f, 6.9f, -1.2f, 0.55f, speciesJellyfish()));
    schoolOfFish.push_back(Fish( 6.4f, 7.4f,  0.4f, 0.82f, speciesSeaTurtle()));

    schoolOfFish.push_back(Fish( 0.5f, 1.0f,  2.6f, 0.85f, speciesStingray()));
}

void initGL() {
    glClearColor(0.05f, 0.14f, 0.26f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glShadeModel(GL_SMOOTH);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);

    GLfloat lightSpec0[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpec0);

    GLfloat lightSpec1[] = { 0.25f, 0.23f, 0.20f, 1.0f };
    glLightfv(GL_LIGHT1, GL_SPECULAR, lightSpec1);

    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);

    glEnable(GL_FOG);
    GLfloat fogColor[] = { 0.06f, 0.18f, 0.34f, 1.0f };
    glFogfv(GL_FOG_COLOR, fogColor);
    glFogf(GL_FOG_MODE, GL_EXP2);
    glFogf(GL_FOG_DENSITY, 0.018f);
}

// Soft diagonal reflection strip on the front glass pane.
// Alpha fades to 0 at the sides, top and bottom (per-vertex alpha blending).
void glassStrip(float xBottom, float width, float slant, float peakAlpha, float hd, float H) {
    const int rows = 4;
    const float zf = hd + 0.02f;
    for (int r = 0; r < rows; ++r) {
        float t0 = (float)r / rows, t1 = (float)(r + 1) / rows;
        float a0 = peakAlpha * std::sin((float)M_PI * t0);
        float a1 = peakAlpha * std::sin((float)M_PI * t1);
        float y0 = H * (0.06f + 0.88f * t0), y1 = H * (0.06f + 0.88f * t1);
        float x0 = xBottom + slant * t0,     x1 = xBottom + slant * t1;
        float h  = width * 0.5f;
        glBegin(GL_QUADS);
        glColor4f(1.0f, 1.0f, 1.0f, 0.0f); glVertex3f(x0,     y0, zf);
        glColor4f(1.0f, 1.0f, 1.0f, a0);   glVertex3f(x0 + h, y0, zf);
        glColor4f(1.0f, 1.0f, 1.0f, a1);   glVertex3f(x1 + h, y1, zf);
        glColor4f(1.0f, 1.0f, 1.0f, 0.0f); glVertex3f(x1,     y1, zf);
        glColor4f(1.0f, 1.0f, 1.0f, a0);   glVertex3f(x0 + h,     y0, zf);
        glColor4f(1.0f, 1.0f, 1.0f, 0.0f); glVertex3f(x0 + width, y0, zf);
        glColor4f(1.0f, 1.0f, 1.0f, 0.0f); glVertex3f(x1 + width, y1, zf);
        glColor4f(1.0f, 1.0f, 1.0f, a1);   glVertex3f(x1 + h,     y1, zf);
        glEnd();
    }
}

void drawGlassTank() {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT |
                 GL_DEPTH_BUFFER_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    const float hw = TANK_WIDTH / 2.0f, hd = TANK_DEPTH / 2.0f, H = TANK_HEIGHT;

    glBegin(GL_QUADS);
    glColor4f(0.03f, 0.16f, 0.38f, 0.56f);
    glVertex3f(-hw, 0, -hd); glVertex3f(hw, 0, -hd);
    glColor4f(0.06f, 0.36f, 0.62f, 0.46f);
    glVertex3f(hw, H, -hd);  glVertex3f(-hw, H, -hd);
    glEnd();

    glColor4f(0.62f, 0.86f, 1.0f, 0.12f);
    glBegin(GL_QUADS);
    glVertex3f(-hw, 0,  hd); glVertex3f(-hw, 0, -hd); glVertex3f(-hw, H, -hd); glVertex3f(-hw, H,  hd);
    glVertex3f( hw, 0, -hd); glVertex3f( hw, 0,  hd); glVertex3f( hw, H,  hd); glVertex3f( hw, H, -hd);
    glVertex3f( hw, 0,  hd); glVertex3f(-hw, 0,  hd); glVertex3f(-hw, H,  hd); glVertex3f( hw, H,  hd);
    glEnd();

    glDisable(GL_FOG);
    glassStrip(-hw * 0.62f,         1.6f, 2.2f, 0.20f, hd, H);
    glassStrip(-hw * 0.62f + 2.2f,  0.5f, 2.2f, 0.14f, hd, H);
    glassStrip( hw * 0.70f,         0.7f, 1.5f, 0.10f, hd, H);

    const float C[8][3] = {
        {-hw, 0, -hd}, { hw, 0, -hd}, { hw, 0,  hd}, {-hw, 0,  hd},
        {-hw, H, -hd}, { hw, H, -hd}, { hw, H,  hd}, {-hw, H,  hd}
    };
    const int E[12][2] = {
        {0,1},{1,2},{2,3},{3,0}, {4,5},{5,6},{6,7},{7,4}, {0,4},{1,5},{2,6},{3,7}
    };
    glColor4f(0.80f, 0.94f, 1.0f, 0.58f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    for (int e = 0; e < 12; e++) {
        glVertex3fv(C[E[e][0]]);
        glVertex3fv(C[E[e][1]]);
    }
    glEnd();
    glPopAttrib();
}

void drawHudPill(float x, float y, float w, float h, const char* text, float r, float g, float b) {
    glColor4f(0.05f, 0.08f, 0.14f, 0.72f);
    glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x + w, y);
    glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();

    glColor4f(0.45f, 0.75f, 1.0f, 0.45f);
    glLineWidth(1.2f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y); glVertex2f(x + w, y);
    glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();

    glColor3f(r, g, b);
    glRasterPos2f(x + 12.0f, y + h * 0.34f);
    for (const char* c = text; *c; ++c) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
    }
}

void drawHUD() {
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_FOG);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, winW, 0, winH);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    drawHudPill(18, winH - 46, 155, 30, "AquaLife 3D Aquarium", 0.92f, 0.97f, 1.0f);
    drawHudPill(winW - 320, winH - 46, 95, 30, isNight ? "[N] Night" : "[N] Day", 1.0f, 0.92f, 0.65f);
    drawHudPill(winW - 215, winH - 46, 105, 30, isPaused ? "[Spc] Paused" : "[Spc] Play", 0.75f, 0.92f, 1.0f);
    drawHudPill(winW - 100, winH - 46, 82, 30, "[Esc] Exit", 1.0f, 0.65f, 0.65f);
    drawHudPill(18, 16, 165, 30, "Temp: 28 C  |  pH: 7.2", 0.85f, 0.95f, 1.0f);
    drawHudPill(winW - 125, 16, 107, 30, "* Healthy", 0.35f, 0.98f, 0.55f);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopAttrib();
}

void display() {
    GLfloat bg[4] = {
        mixf(0.02f, 0.06f, dayFactor),
        mixf(0.08f, 0.20f, dayFactor),
        mixf(0.18f, 0.36f, dayFactor),
        1.0f
    };
    glClearColor(bg[0], bg[1], bg[2], bg[3]);
    glFogfv(GL_FOG_COLOR, bg);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    float camRadX = cameraAngleX * (float)M_PI / 180.0f;
    float camRadY = cameraAngleY * (float)M_PI / 180.0f;
    float camX = AQ_X + cameraDistance * std::cos(camRadX) * std::sin(camRadY);
    float camY = cameraDistance * std::sin(camRadX) + (TANK_HEIGHT / 2.0f);
    float camZ = AQ_Z + cameraDistance * std::cos(camRadX) * std::cos(camRadY);

    // Camera limits: stay below the ceiling, and outside the cabinet/tank block.
    camY = std::min(camY, 20.0f);
    if (camY < 11.5f) {
        float dx = std::fabs(camX - AQ_X), dz = std::fabs(camZ - AQ_Z);
        if (dx < 11.0f && dz < 8.6f) {
            float k = std::min(11.0f / std::max(dx, 0.001f), 8.6f / std::max(dz, 0.001f));
            camX = AQ_X + (camX - AQ_X) * k;
            camZ = AQ_Z + (camZ - AQ_Z) * k;
        }
    }

    gluLookAt(camX, camY, camZ, AQ_X, TANK_HEIGHT / 2.0f, AQ_Z, 0.0, 1.0, 0.0);

    GLfloat tankLightPos[] = { AQ_X, TANK_HEIGHT + 2.5f, AQ_Z, 1.0f };
    GLfloat tankAmb[] = { mixf(0.24f, 0.36f, dayFactor), mixf(0.32f, 0.46f, dayFactor), mixf(0.42f, 0.56f, dayFactor), 1.0f };
    GLfloat tankDif[] = { mixf(0.75f, 0.98f, dayFactor), mixf(0.86f, 1.00f, dayFactor), mixf(0.96f, 1.00f, dayFactor), 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, tankLightPos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, tankAmb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, tankDif);

    GLfloat roomLightPos[] = { 0.0f, 22.0f, 10.0f, 1.0f };
    GLfloat roomAmb[] = { mixf(0.08f, 0.28f, dayFactor), mixf(0.08f, 0.26f, dayFactor), mixf(0.10f, 0.24f, dayFactor), 1.0f };
    GLfloat roomDif[] = { mixf(0.20f, 0.78f, dayFactor), mixf(0.19f, 0.74f, dayFactor), mixf(0.22f, 0.68f, dayFactor), 1.0f };
    glLightfv(GL_LIGHT1, GL_POSITION, roomLightPos);
    glLightfv(GL_LIGHT1, GL_AMBIENT, roomAmb);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, roomDif);

    glDisable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    drawRoomBackdrop();

    glEnable(GL_LIGHT0);
    glDisable(GL_LIGHT1);
    glPushMatrix();
    glTranslatef(AQ_X, 0.0f, AQ_Z);

    glDepthMask(GL_TRUE);
    drawSandBottom();
    drawRocks();
    drawDecor();
    drawPlants();
    // Opaque fish first (jellyfish are translucent and drawn below).
    for (auto& fish : schoolOfFish) {
        if (fish.style.bodyType != FishBodyType::Jellyfish) fish.draw();
    }

    glDepthMask(GL_FALSE);

    // Translucent jellyfish: depth test on, depth writes off.
    for (auto& fish : schoolOfFish) {
        if (fish.style.bodyType == FishBodyType::Jellyfish) fish.draw();
    }

    drawBubbles();
    drawWaterSurface();
    drawLightRays();
    drawParticles();
    drawGlassTank();

    glPopMatrix();

    glEnable(GL_LIGHT1);
    glDepthMask(GL_TRUE);

    drawHUD();

    glutSwapBuffers();
}

void update(int) {
    int currentTime = glutGet(GLUT_ELAPSED_TIME);
    float dt = std::min((currentTime - lastTime) / 1000.0f, 0.05f);
    lastTime = currentTime;

    float dayTarget = isNight ? 0.0f : 1.0f;
    dayFactor = mixf(dayFactor, dayTarget, std::min(1.5f * dt, 1.0f));

    if (presetActive) {
        float k = std::min(4.0f * dt, 1.0f);
        cameraAngleX   = mixf(cameraAngleX, presetAX, k);
        cameraAngleY   = mixf(cameraAngleY, presetAY, k);
        cameraDistance = mixf(cameraDistance, presetD, k);
    }

    if (!isPaused) {
        globalTime += dt;
        for (auto& fish : schoolOfFish) fish.update(dt);
        updateBubbles(dt);
        updateParticles(dt);
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void keyboard(unsigned char key, int, int) {
    switch (key) {
        case 27: exit(0); break;
        case ' ': isPaused = !isPaused; break;
        case 'n': case 'N': isNight = !isNight; break;
        case 'r': case 'R':
            presetActive = false;
            cameraAngleX = 10.0f; cameraAngleY = 0.0f; cameraDistance = START_CAM_DIST;
            break;
        case '=': case '+':
            presetActive = false;
            cameraDistance = std::max(cameraDistance - 1.0f, MIN_CAM_DIST);
            break;
        case '-': case '_':
            presetActive = false;
            cameraDistance = std::min(cameraDistance + 1.0f, MAX_CAM_DIST);
            break;
        case '1': applyPreset(0); break;
        case '2': applyPreset(1); break;
        case '3': applyPreset(2); break;
        case '4': applyPreset(3); break;
        case '5': applyPreset(4); break;
        case '6': applyPreset(5); break;
        case '7': applyPreset(6); break;
    }
    glutPostRedisplay();
}

void mouseButton(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        isDraggingCamera = (state == GLUT_DOWN);
        lastMouseX = x;
        lastMouseY = y;
        if (state == GLUT_DOWN) presetActive = false;
    }
    glutPostRedisplay();
}

void mouseWheel(int wheel, int direction, int x, int y) {
    (void)wheel; (void)x; (void)y;
    presetActive = false;
    if (direction > 0) cameraDistance = std::max(cameraDistance - 1.0f, MIN_CAM_DIST);
    else               cameraDistance = std::min(cameraDistance + 1.0f, MAX_CAM_DIST);
    glutPostRedisplay();
}

void mouseMotion(int x, int y) {
    if (!isDraggingCamera) return;
    cameraAngleY += (x - lastMouseX) * 0.35f;
    cameraAngleX = std::max(MIN_CAM_ANGLE_X,
                   std::min(cameraAngleX + (y - lastMouseY) * 0.35f, MAX_CAM_ANGLE_X));
    lastMouseX = x;
    lastMouseY = y;
    glutPostRedisplay();
}

void specialKeys(int key, int, int) {
    presetActive = false;
    switch (key) {
        case GLUT_KEY_UP:    cameraAngleX = std::min(cameraAngleX + 2.0f, MAX_CAM_ANGLE_X); break;
        case GLUT_KEY_DOWN:  cameraAngleX = std::max(cameraAngleX - 2.0f, MIN_CAM_ANGLE_X); break;
        case GLUT_KEY_LEFT:  cameraAngleY -= 2.0f; break;
        case GLUT_KEY_RIGHT: cameraAngleY += 2.0f; break;
    }
    glutPostRedisplay();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    winW = w;
    winH = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w / (float)h, 1.0f, 120.0f);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    srand(static_cast<unsigned>(time(0)));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH | GLUT_MULTISAMPLE);
    glutInitWindowSize(winW, winH);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("AquaLife: An Interactive 3D Aquarium Animation Using OpenGL");

    initGL();
    initEnvironment();
    initFish();
    initParticles();
    lastTime = glutGet(GLUT_ELAPSED_TIME);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouseButton);
    glutMouseWheelFunc(mouseWheel);
    glutMotionFunc(mouseMotion);
    glutTimerFunc(16, update, 0);
    glutMainLoop();
    return 0;
}
