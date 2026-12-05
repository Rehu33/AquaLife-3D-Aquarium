#include "fish.h"
#include "environment.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

static float lerpf(float a, float b, float t) { return a + (b - a) * t; }
static float smooth(float t) { t = clamp01(t); return t * t * (3.0f - 2.0f * t); }

static void setRGB(float* dst, float r, float g, float b) {
    dst[0] = r; dst[1] = g; dst[2] = b;
}

static FishSpecies baseSpecies() {
    FishSpecies s;
    setRGB(s.body,   0.45f, 0.72f, 1.00f);
    setRGB(s.belly,  0.96f, 0.98f, 1.00f);
    setRGB(s.fin,    0.65f, 0.85f, 1.00f);
    setRGB(s.accent, 1.00f, 1.00f, 1.00f);
    s.heightScale = 1.12f;
    s.widthScale = 1.05f;
    s.backStart = -0.15f;
    s.stripeCount = 0;
    s.stripeHalfWidth = 0.04f;
    s.stripeOpacity = 0.95f;
    s.stripeBorder = false;
    s.lateralLine = false;
    s.paletteMark = false;
    s.dorsalFilament = false;
    s.tailFork = 0.20f;
    s.dorsalHeight = 0.48f;
    s.bodyType = FishBodyType::Standard;
    return s;
}

FishSpecies speciesGoldfish() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   1.00f, 0.48f, 0.08f);
    setRGB(s.belly,  1.00f, 0.84f, 0.45f);
    setRGB(s.fin,    1.00f, 0.65f, 0.15f);
    setRGB(s.accent, 1.00f, 0.96f, 0.80f);
    s.heightScale = 1.22f;
    s.widthScale  = 1.10f;
    s.tailFork    = 0.32f;
    s.dorsalHeight = 0.55f;
    return s;
}

FishSpecies speciesTallStriped() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   0.35f, 0.68f, 0.98f);
    setRGB(s.belly,  0.92f, 0.97f, 1.00f);
    setRGB(s.fin,    0.55f, 0.82f, 1.00f);
    setRGB(s.accent, 0.15f, 0.35f, 0.75f);
    s.heightScale = 1.32f;
    s.widthScale = 0.95f;
    s.stripeCount = 4;
    s.stripeHalfWidth = 0.035f;
    s.tailFork = 0.25f;
    s.dorsalHeight = 0.52f;
    return s;
}

FishSpecies speciesYellow() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   1.00f, 0.88f, 0.14f);
    setRGB(s.belly,  1.00f, 0.97f, 0.65f);
    setRGB(s.fin,    1.00f, 0.78f, 0.10f);
    s.heightScale = 1.05f;
    s.widthScale = 1.02f;
    s.tailFork = 0.22f;
    s.dorsalHeight = 0.45f;
    return s;
}

FishSpecies speciesRedLine() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   0.22f, 0.72f, 1.00f);
    setRGB(s.belly,  0.96f, 0.98f, 1.00f);
    setRGB(s.fin,    0.75f, 0.92f, 1.00f);
    setRGB(s.accent, 1.00f, 0.22f, 0.25f);
    s.heightScale = 0.95f;
    s.widthScale = 0.95f;
    s.lateralLine = true;
    s.tailFork = 0.25f;
    s.dorsalHeight = 0.40f;
    return s;
}

FishSpecies speciesRedBack() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   1.00f, 0.30f, 0.18f);
    setRGB(s.belly,  0.85f, 0.94f, 1.00f);
    setRGB(s.fin,    1.00f, 0.55f, 0.35f);
    s.backStart = 0.10f;
    s.tailFork = 0.25f;
    s.dorsalHeight = 0.50f;
    return s;
}

FishSpecies speciesBlueStriped() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   0.38f, 0.76f, 1.00f);
    setRGB(s.belly,  0.94f, 0.98f, 1.00f);
    setRGB(s.fin,    0.50f, 0.85f, 1.00f);
    setRGB(s.accent, 0.12f, 0.32f, 0.72f);
    s.heightScale = 1.12f;
    s.widthScale = 1.00f;
    s.stripeCount = 3;
    s.stripeHalfWidth = 0.04f;
    s.tailFork = 0.22f;
    s.dorsalHeight = 0.45f;
    return s;
}

FishSpecies speciesBlueYellowTail() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   0.18f, 0.52f, 0.98f);
    setRGB(s.belly,  0.82f, 0.92f, 1.00f);
    setRGB(s.fin,    1.00f, 0.90f, 0.15f);
    s.heightScale = 1.08f;
    s.widthScale = 1.00f;
    s.tailFork = 0.25f;
    s.dorsalHeight = 0.46f;
    return s;
}

FishSpecies speciesClownfish() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   1.00f, 0.45f, 0.06f);
    setRGB(s.belly,  1.00f, 0.62f, 0.20f);
    setRGB(s.fin,    1.00f, 0.52f, 0.10f);
    setRGB(s.accent, 1.00f, 1.00f, 1.00f);
    s.heightScale = 1.14f;
    s.widthScale  = 1.08f;
    s.backStart   = -0.10f;
    s.stripeCount = 3;
    s.stripeHalfWidth = 0.072f;
    s.stripeOpacity = 1.00f;
    s.stripeBorder  = true;
    s.tailFork    = 0.05f;
    s.dorsalHeight = 0.45f;
    return s;
}

FishSpecies speciesBlueTang() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   0.14f, 0.44f, 0.98f);
    setRGB(s.belly,  0.42f, 0.72f, 1.00f);
    setRGB(s.fin,    1.00f, 0.90f, 0.12f);
    setRGB(s.accent, 0.08f, 0.12f, 0.28f);
    s.heightScale = 1.18f;
    s.widthScale  = 0.92f;
    s.backStart   = -0.20f;
    s.paletteMark = true;
    s.tailFork    = 0.22f;
    s.dorsalHeight = 0.46f;
    return s;
}

FishSpecies speciesYellowTang() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   1.00f, 0.90f, 0.14f);
    setRGB(s.belly,  1.00f, 0.97f, 0.58f);
    setRGB(s.fin,    1.00f, 0.80f, 0.10f);
    s.heightScale = 1.24f;
    s.widthScale  = 0.96f;
    s.backStart   = -0.25f;
    s.tailFork    = 0.20f;
    s.dorsalHeight = 0.50f;
    return s;
}

FishSpecies speciesMoorishIdol() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   1.00f, 0.98f, 0.90f);
    setRGB(s.belly,  1.00f, 0.94f, 0.55f);
    setRGB(s.fin,    1.00f, 0.92f, 0.30f);
    setRGB(s.accent, 0.12f, 0.12f, 0.18f);
    s.heightScale = 1.32f;
    s.widthScale  = 0.92f;
    s.backStart   = -0.10f;
    s.stripeCount = 3;
    s.stripeHalfWidth = 0.085f;
    s.stripeOpacity = 0.95f;
    s.dorsalFilament = true;
    s.tailFork    = 0.28f;
    s.dorsalHeight = 0.72f;
    return s;
}

FishSpecies speciesAngelfish() {
    FishSpecies s = speciesMoorishIdol();
    setRGB(s.body,   0.98f, 0.96f, 0.88f);
    setRGB(s.belly,  1.00f, 0.88f, 0.42f);
    s.heightScale = 1.38f;
    s.dorsalHeight = 0.78f;
    return s;
}

FishSpecies speciesPurpleFairy() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   0.72f, 0.35f, 1.00f);
    setRGB(s.belly,  0.90f, 0.75f, 1.00f);
    setRGB(s.fin,    0.85f, 0.55f, 1.00f);
    s.heightScale = 1.02f;
    s.widthScale  = 0.98f;
    s.tailFork    = 0.25f;
    s.dorsalHeight = 0.45f;
    return s;
}

FishSpecies speciesBlueDamsel() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   0.25f, 0.68f, 1.00f);
    setRGB(s.belly,  0.88f, 0.96f, 1.00f);
    setRGB(s.fin,    1.00f, 0.45f, 0.20f);
    setRGB(s.accent, 0.98f, 0.99f, 1.00f);
    s.heightScale = 1.04f;
    s.widthScale  = 0.98f;
    s.tailFork    = 0.16f;
    s.dorsalHeight = 0.42f;
    return s;
}

FishSpecies speciesBlackWhiteStriped() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   0.14f, 0.16f, 0.24f);
    setRGB(s.belly,  0.96f, 0.97f, 1.00f);
    setRGB(s.fin,    0.25f, 0.30f, 0.42f);
    setRGB(s.accent, 1.00f, 1.00f, 1.00f);
    s.heightScale = 1.10f;
    s.widthScale  = 0.96f;
    s.stripeCount = 3;
    s.stripeHalfWidth = 0.05f;
    s.stripeOpacity = 0.95f;
    s.tailFork    = 0.25f;
    s.dorsalHeight = 0.46f;
    return s;
}

FishSpecies speciesPufferfish() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   0.98f, 0.84f, 0.42f);
    setRGB(s.belly,  1.00f, 0.97f, 0.82f);
    setRGB(s.fin,    1.00f, 0.88f, 0.50f);
    setRGB(s.accent, 0.55f, 0.35f, 0.15f);
    s.bodyType = FishBodyType::Pufferfish;
    return s;
}

FishSpecies speciesStingray() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   0.42f, 0.72f, 0.98f);
    setRGB(s.belly,  0.92f, 0.96f, 1.00f);
    setRGB(s.fin,    0.35f, 0.65f, 0.95f);
    setRGB(s.accent, 0.25f, 0.90f, 1.00f);
    s.bodyType = FishBodyType::Stingray;
    return s;
}

FishSpecies speciesJellyfish() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   0.85f, 0.48f, 1.00f);
    setRGB(s.belly,  0.98f, 0.78f, 1.00f);
    setRGB(s.fin,    0.82f, 0.58f, 1.00f);
    setRGB(s.accent, 1.00f, 0.86f, 1.00f);
    s.bodyType = FishBodyType::Jellyfish;
    return s;
}

FishSpecies speciesSeaTurtle() {
    FishSpecies s = baseSpecies();
    setRGB(s.body,   0.26f, 0.72f, 0.42f);
    setRGB(s.belly,  0.95f, 0.90f, 0.68f);
    setRGB(s.fin,    0.38f, 0.84f, 0.52f);
    setRGB(s.accent, 0.18f, 0.52f, 0.30f);
    s.bodyType = FishBodyType::SeaTurtle;
    return s;
}

struct FloorObstacle { float x, z, radius; };

static const FloorObstacle FLOOR_OBSTACLES[] = {
    {  0.0f, -2.5f, 2.8f },
    { -6.5f, -2.0f, 3.3f },
    {  5.4f, -2.0f, 3.0f },
    {  8.8f, -6.4f, 1.6f }
};

float profileR(float u) {
    u = clamp01(u);
    float s = std::sin((float)M_PI * std::pow(u, 0.78f));
    if (s < 0.0f) s = 0.0f;
    return 0.08f + 0.52f * std::pow(s, 0.55f);
}

float lateralOffset(float u, float phase) {
    return (0.03f + 0.16f * u * u) * std::sin(4.2f * u - phase);
}

V3 bodyPoint(float u, float v, float phase, float heightScale, float widthScale) {
    float R = profileR(u);
    float sv = std::sin(v);
    float cv = std::cos(v);

    float x = 1.45f - 2.90f * u;
    float yScale = 1.18f + 0.12f * sv;
    float y = R * yScale * sv * heightScale;
    float z = R * 0.62f * cv * widthScale + lateralOffset(u, phase);
    return { x, y, z };
}

V3 bodyNormal(float u, float v, float phase, float heightScale, float widthScale) {
    const float e = 0.001f;
    float ua = clamp01(u - e), ub = clamp01(u + e);
    float va = v - e, vb = v + e;

    V3 Pu = v3scale(v3sub(bodyPoint(ub, v, phase, heightScale, widthScale),
                          bodyPoint(ua, v, phase, heightScale, widthScale)), 1.0f / (ub - ua));
    V3 Pv = v3scale(v3sub(bodyPoint(u, vb, phase, heightScale, widthScale),
                          bodyPoint(u, va, phase, heightScale, widthScale)), 1.0f / (vb - va));
    V3 n = v3cross(Pu, Pv);

    V3 P = bodyPoint(u, v, phase, heightScale, widthScale);
    float off = lateralOffset(u, phase);
    V3 outward = { 0.0f, P.y, P.z - off };
    if (v3dot(n, outward) < 0.0f) n = v3scale(n, -1.0f);

    float len = std::sqrt(v3dot(n, n));
    if (len < 1e-6f) return { 0.0f, 1.0f, 0.0f };
    return v3scale(n, 1.0f / len);
}

static float tailLength(float a, float fork) {
    float edge = 1.0f - std::fabs(a);
    return 1.15f * (1.0f - fork * edge * edge);
}

static V3 pushOut(V3 p, float u, float phase, float amount) {
    float centre = lateralOffset(u, phase);
    p.z = centre + (p.z - centre) * amount;
    return p;
}

static void drawHeadDetails(float phase, const FishSpecies& st) {
    glPushAttrib(GL_ENABLE_BIT | GL_LINE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glLineWidth(1.6f);

    glColor4f(0.14f, 0.05f, 0.05f, 0.85f);
    for (int s = 0; s < 2; s++) {
        float v = (s == 0) ? -0.10f : (float)M_PI + 0.10f;
        glBegin(GL_LINE_STRIP);
        for (int i = 0; i <= 5; i++) {
            float u = 0.005f + 0.06f * i / 5.0f;
            V3 p = bodyPoint(u, v, phase, st.heightScale, st.widthScale);
            p = pushOut(p, u, phase, 1.03f);
            glVertex3f(p.x, p.y, p.z);
        }
        glEnd();
    }

    glPopAttrib();
}

Fish::Fish(float startX, float startY, float startZ, float scale, const FishSpecies& species) {
    x = startX; y = startY; z = startZ;
    heading = (float)(rand() % 360);
    targetHeading = heading;
    if (species.bodyType == FishBodyType::Jellyfish)       speed = 0.28f;
    else if (species.bodyType == FishBodyType::SeaTurtle)  speed = 0.70f;
    else if (species.bodyType == FishBodyType::Pufferfish) speed = 0.50f;
    else if (species.bodyType == FishBodyType::Stingray)   speed = 0.75f;
    else                                                   speed = 0.90f + (rand() % 10) / 10.0f;

    cruiseY = startY;
    verticalPhase = (rand() % 628) / 100.0f;
    turnTimer = 2.0f + (rand() % 300) / 100.0f;
    sizeScale = scale;
    tailAngle = 0.0f; finAngle = 0.0f; wavePhase = 0.0f;
    style = species;
}

void Fish::update(float dt) {
    wavePhase = globalTime * speed * 6.5f;
    tailAngle = std::sin(wavePhase) * 24.0f;
    finAngle  = std::sin(globalTime * speed * 3.6f) * 26.0f;

    if (style.bodyType == FishBodyType::Stingray) {
        float floorY = sandHeight(x, z);
        y = floorY + 0.62f + std::sin(globalTime * 1.5f + verticalPhase) * 0.15f;
    } else if (style.bodyType == FishBodyType::Jellyfish) {
        y = cruiseY + std::sin(globalTime * 1.8f + verticalPhase) * 0.70f;
        y = std::max(4.5f, std::min(y, WATER_LEVEL - 1.3f));
    } else if (style.bodyType == FishBodyType::SeaTurtle) {
        y = cruiseY + std::sin(globalTime * 1.3f + verticalPhase) * 0.35f;
        y = std::max(5.0f, std::min(y, WATER_LEVEL - 1.4f));
    } else {
        y = cruiseY + std::sin(globalTime * speed * 0.8f + verticalPhase) * 0.42f;
        y = std::max(1.4f, std::min(y, WATER_LEVEL - 1.4f));
    }

    float margin = (style.bodyType == FishBodyType::Stingray) ? 3.2f : 2.8f;
    float limitX = (TANK_WIDTH / 2.0f) - margin;
    float limitZ = (TANK_DEPTH / 2.0f) - margin;

    float forceX = 0.0f, forceZ = 0.0f;
    if (x > limitX)  forceX += limitX - x;
    if (x < -limitX) forceX += -limitX - x;
    if (z > limitZ)  forceZ += limitZ - z;
    if (z < -limitZ) forceZ += -limitZ - z;

    bool checkObstacles = (style.bodyType == FishBodyType::Stingray) || (y < 3.6f);
    if (checkObstacles) {
        float pad = (style.bodyType == FishBodyType::Stingray) ? 1.8f : 0.7f;
        for (const auto& obs : FLOOR_OBSTACLES) {
            float dx = x - obs.x;
            float dz = z - obs.z;
            float dist = std::sqrt(dx * dx + dz * dz);
            float avoidR = obs.radius + pad;
            if (dist < avoidR && dist > 1e-4f) {
                float strength = ((avoidR - dist) / avoidR) * 4.0f;
                forceX += (dx / dist) * strength;
                forceZ += (dz / dist) * strength;
            }
        }
    }

    if (forceX != 0.0f || forceZ != 0.0f) {
        float escapeHeading = std::atan2(-forceZ, forceX) * (180.0f / (float)M_PI);
        targetHeading = escapeHeading;
        turnTimer = 1.5f;
        float diff = targetHeading - heading;
        while (diff > 180.0f) diff -= 360.0f;
        while (diff < -180.0f) diff += 360.0f;
        heading += diff * std::min(4.8f * dt, 1.0f);
    } else {
        turnTimer -= dt;
        if (turnTimer <= 0.0f) {
            targetHeading += (rand() % 81) - 40;
            turnTimer = 2.0f + (rand() % 300) / 100.0f;
        }
        float diff = targetHeading - heading;
        while (diff > 180.0f) diff -= 360.0f;
        while (diff < -180.0f) diff += 360.0f;
        heading += diff * std::min(1.5f * dt, 1.0f);
    }

    float radHeading = heading * ((float)M_PI / 180.0f);
    x += std::cos(radHeading) * speed * dt;
    z -= std::sin(radHeading) * speed * dt;

    if (checkObstacles) {
        float hardPad = (style.bodyType == FishBodyType::Stingray) ? 1.05f : 0.35f;
        for (const auto& obs : FLOOR_OBSTACLES) {
            float dx = x - obs.x;
            float dz = z - obs.z;
            float dist = std::sqrt(dx * dx + dz * dz);
            float minR = obs.radius + hardPad;
            if (dist < minR) {
                if (dist < 1e-4f) { dx = 0.0f; dz = 1.0f; dist = 1.0f; }
                x = obs.x + (dx / dist) * minR;
                z = obs.z + (dz / dist) * minR;
            }
        }
    }

    float wallPad = (style.bodyType == FishBodyType::Stingray) ? 1.8f : 0.7f;
    if (x >  TANK_WIDTH / 2.0f - wallPad) x =  TANK_WIDTH / 2.0f - wallPad;
    if (x < -TANK_WIDTH / 2.0f + wallPad) x = -TANK_WIDTH / 2.0f + wallPad;
    if (z >  TANK_DEPTH / 2.0f - wallPad) z =  TANK_DEPTH / 2.0f - wallPad;
    if (z < -TANK_DEPTH / 2.0f + wallPad) z = -TANK_DEPTH / 2.0f + wallPad;
}

void Fish::applyVertexColor(float u, float v) const {
    float sv = std::sin(v);
    float dorsal = smooth((sv - style.backStart) / 0.45f);

    float c[3];
    for (int k = 0; k < 3; k++) c[k] = lerpf(style.belly[k], style.body[k], dorsal);

    for (int s = 0; s < style.stripeCount; s++) {
        float center = (style.stripeCount == 1)
            ? 0.50f
            : 0.24f + 0.52f * s / (float)(style.stripeCount - 1);
        float dist = std::fabs(u - center);

        if (style.stripeBorder) {
            float borderW = style.stripeHalfWidth + 0.025f;
            if (dist < borderW) {
                float edgeMask = smooth(1.0f - dist / borderW);
                for (int k = 0; k < 3; k++) c[k] = lerpf(c[k], 0.06f, edgeMask * 0.90f);
            }
        }

        float m = 1.0f - dist / style.stripeHalfWidth;
        if (m > 0.0f) {
            m = smooth(m) * style.stripeOpacity;
            for (int k = 0; k < 3; k++) c[k] = lerpf(c[k], style.accent[k], m);
        }
    }

    if (style.paletteMark) {
        float uNorm = (u - 0.50f) / 0.28f;
        float vNorm = (sv - 0.25f) / 0.38f;
        float oval = 1.0f - (uNorm * uNorm + vNorm * vNorm);
        if (oval > 0.0f) {
            float m = smooth(oval * 1.5f) * 0.85f;
            for (int k = 0; k < 3; k++) c[k] = lerpf(c[k], style.accent[k], m);
        }
    }

    if (style.lateralLine) {
        float m = smooth(1.0f - std::fabs(sv) / 0.18f);
        float fade = clamp01(u / 0.15f) * clamp01((0.92f - u) / 0.15f);
        m *= fade * 0.95f;
        for (int k = 0; k < 3; k++) c[k] = lerpf(c[k], style.accent[k], m);
    }

    glColor3f(c[0], c[1], c[2]);
}

void Fish::drawBody(float phase) {
    const int slices = 44;
    const int stacks = 22;

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    for (int i = 0; i < slices; i++) {
        float u1 = (float)i / slices;
        float u2 = (float)(i + 1) / slices;

        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= stacks; j++) {
            float v = (float)j / stacks * 2.0f * (float)M_PI;

            V3 n1 = bodyNormal(u1, v, phase, style.heightScale, style.widthScale);
            V3 p1 = bodyPoint(u1, v, phase, style.heightScale, style.widthScale);
            applyVertexColor(u1, v);
            glNormal3f(n1.x, n1.y, n1.z);
            glVertex3f(p1.x, p1.y, p1.z);

            V3 n2 = bodyNormal(u2, v, phase, style.heightScale, style.widthScale);
            V3 p2 = bodyPoint(u2, v, phase, style.heightScale, style.widthScale);
            applyVertexColor(u2, v);
            glNormal3f(n2.x, n2.y, n2.z);
            glVertex3f(p2.x, p2.y, p2.z);
        }
        glEnd();
    }

    glDisable(GL_COLOR_MATERIAL);
}

void Fish::drawEyes(float phase) {
    GLfloat eyeWhite[]   = { 1.00f, 1.00f, 1.00f, 1.0f };
    GLfloat eyeBlack[]   = { 0.04f, 0.04f, 0.06f, 1.0f };
    GLfloat noSpecular[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, noSpecular);

    V3 eyePos[2] = {
        bodyPoint(0.14f, 0.28f, phase, style.heightScale, style.widthScale),
        bodyPoint(0.14f, (float)M_PI - 0.28f, phase, style.heightScale, style.widthScale)
    };
    float side[2] = { 1.0f, -1.0f };
    float centerLine = lateralOffset(0.14f, phase);

    for (int i = 0; i < 2; i++) {
        float eyeZ = centerLine + (eyePos[i].z - centerLine) * 0.92f;
        glPushMatrix();
        glTranslatef(eyePos[i].x, eyePos[i].y + 0.03f, eyeZ);

        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, eyeWhite);
        glutSolidSphere(0.135, 16, 14);

        glTranslatef(0.03f, 0.0f, 0.085f * side[i]);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, eyeBlack);
        glutSolidSphere(0.085, 14, 12);

        glTranslatef(0.025f, 0.035f, 0.045f * side[i]);
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, eyeWhite);
        glutSolidSphere(0.032, 10, 8);
        glPopMatrix();
    }
}

void Fish::setFinMaterial(float fr, float fg, float fb) {
    GLfloat c[] = { fr, fg, fb, 0.92f };
    GLfloat spec[] = { 0.25f, 0.25f, 0.25f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, c);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
}

void Fish::drawDorsalFin(float phase) {
    const int steps = 16;
    const float uStart = 0.22f, uEnd = 0.78f;

    glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, 1.0f);
    for (int i = 0; i <= steps; i++) {
        float t = (float)i / steps;
        float u = uStart + (uEnd - uStart) * t;
        V3 base = bodyPoint(u, (float)M_PI * 0.5f, phase, style.heightScale, style.widthScale);

        float shape = std::sin((float)M_PI * clamp01(t * 1.15f));
        float h = style.dorsalHeight * shape;

        glVertex3f(base.x, base.y - 0.02f, base.z);
        glVertex3f(base.x - 0.22f * h, base.y + h, base.z);
    }
    glEnd();

    if (style.dorsalFilament) {
        V3 peak = bodyPoint(0.32f, (float)M_PI * 0.5f, phase, style.heightScale, style.widthScale);
        float px = peak.x - 0.20f;
        float py = peak.y + style.dorsalHeight * 0.85f;
        float pz = peak.z;

        glBegin(GL_TRIANGLE_STRIP);
        glNormal3f(0.0f, 0.0f, 1.0f);
        for (int i = 0; i <= 12; i++) {
            float t = (float)i / 12.0f;
            float fx = px - 1.95f * t;
            float fy = py + 0.35f * std::sin(t * 2.0f) - 0.20f * t * t;
            float fz = pz + std::sin(phase - t * 2.8f) * 0.12f * t;
            float w  = 0.13f * (1.0f - t * 0.80f);
            glVertex3f(fx, fy - w, fz);
            glVertex3f(fx, fy + w, fz);
        }
        glEnd();
    }
}

void Fish::drawAnalFin(float phase) {
    const int steps = 10;
    const float uStart = 0.62f, uEnd = 0.80f;

    glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, 1.0f);
    for (int i = 0; i <= steps; i++) {
        float t = (float)i / steps;
        float u = uStart + (uEnd - uStart) * t;
        V3 base = bodyPoint(u, (float)M_PI * 1.5f, phase, style.heightScale, style.widthScale);
        float h = 0.30f * std::sin((float)M_PI * t);

        glVertex3f(base.x, base.y + 0.02f, base.z);
        glVertex3f(base.x - 0.12f * t, base.y - h, base.z);
    }
    glEnd();
}

void Fish::drawCurvedFin(float scaleX, float scaleY, float scaleZ) {
    glPushMatrix();
    glScalef(scaleX, scaleY, scaleZ);

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);

    for (int i = 0; i <= 10; i++) {
        float t = i / 10.0f;
        float px = -1.1f * t - 0.25f * std::sin(t * (float)M_PI);
        float py = 1.15f * std::sin(t * (float)M_PI * 0.75f);
        glVertex3f(px, py, 0.0f);
    }
    glEnd();
    glPopMatrix();
}

void Fish::drawPelvicFins(float phase) {
    V3 belly = bodyPoint(0.28f, (float)M_PI * 1.5f, phase, style.heightScale, style.widthScale);
    float side[2] = { 1.0f, -1.0f };

    for (int i = 0; i < 2; i++) {
        glPushMatrix();
        glTranslatef(belly.x, belly.y + 0.04f, belly.z + 0.22f * style.widthScale * side[i]);
        glRotatef(finAngle * 0.5f * side[i], 1.0f, 0.0f, 0.0f);
        glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
        drawCurvedFin(0.45f, 0.35f, 0.1f);
        glPopMatrix();
    }
}

void Fish::drawPectoralFins(float phase) {
    V3 left  = bodyPoint(0.32f, -0.25f, phase, style.heightScale, style.widthScale);
    V3 right = bodyPoint(0.32f, (float)M_PI + 0.25f, phase, style.heightScale, style.widthScale);

    glPushMatrix();
    glTranslatef(left.x, left.y, left.z);
    glRotatef(finAngle, 1.0f, 0.0f, 0.0f);
    glRotatef(-42.0f, 0.0f, 1.0f, 0.0f);
    drawCurvedFin(0.68f, 0.48f, 0.1f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(right.x, right.y, right.z);
    glRotatef(-finAngle, 1.0f, 0.0f, 0.0f);
    glRotatef(42.0f, 0.0f, 1.0f, 0.0f);
    drawCurvedFin(0.68f, 0.48f, 0.1f);
    glPopMatrix();
}

void Fish::drawTail() {
    const int n = 18;
    const float spread = 0.65f;
    const float lengthScale = 0.85f;

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    for (int i = 0; i <= n; i++) {
        float a = -1.0f + 2.0f * i / n;
        float len = lengthScale * tailLength(a, style.tailFork);
        float ang = a * spread;
        glVertex3f(-len * std::cos(ang), len * std::sin(ang), 0.0f);
    }
    glEnd();
}

void Fish::drawPufferfish(float phase) {
    GLfloat bodyCol[] = { style.body[0], style.body[1], style.body[2], 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, bodyCol);
    glPushMatrix();
    glScalef(1.12f, 1.02f, 1.02f);
    glutSolidSphere(0.95, 22, 18);
    glPopMatrix();

    GLfloat bellyCol[] = { style.belly[0], style.belly[1], style.belly[2], 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, bellyCol);
    glPushMatrix();
    glTranslatef(0.05f, -0.25f, 0.0f);
    glScalef(0.96f, 0.72f, 0.88f);
    glutSolidSphere(0.86, 16, 12);
    glPopMatrix();

    GLfloat spotCol[] = { style.accent[0], style.accent[1], style.accent[2], 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, spotCol);
    const float spots[8][3] = {
        { 0.35f,  0.65f,  0.35f}, { 0.35f,  0.65f, -0.35f},
        {-0.15f,  0.75f,  0.42f}, {-0.15f,  0.75f, -0.42f},
        {-0.55f,  0.55f,  0.45f}, {-0.55f,  0.55f, -0.45f},
        { 0.00f,  0.88f,  0.00f}, {-0.45f,  0.82f,  0.00f}
    };
    for (int i = 0; i < 8; i++) {
        glPushMatrix();
        glTranslatef(spots[i][0], spots[i][1], spots[i][2]);
        glutSolidSphere(0.10, 8, 6);
        glPopMatrix();
    }

    GLfloat whiteCol[] = { 1.00f, 1.00f, 1.00f, 1.0f };
    GLfloat blackCol[] = { 0.04f, 0.04f, 0.06f, 1.0f };
    for (int s = -1; s <= 1; s += 2) {
        glPushMatrix();
        glTranslatef(0.72f, 0.25f, 0.56f * s);
        glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, whiteCol);
        glutSolidSphere(0.21, 14, 12);
        glTranslatef(0.08f, 0.0f, 0.11f * s);
        glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, blackCol);
        glutSolidSphere(0.13, 12, 10);
        glTranslatef(0.03f, 0.04f, 0.06f * s);
        glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, whiteCol);
        glutSolidSphere(0.045, 8, 6);
        glPopMatrix();
    }

    setFinMaterial(style.fin[0], style.fin[1], style.fin[2]);
    float flap = std::sin(phase * 1.4f) * 24.0f;
    for (int s = -1; s <= 1; s += 2) {
        glPushMatrix();
        glTranslatef(0.10f, -0.05f, 0.88f * s);
        glRotatef(flap * s, 1.0f, 0.0f, 0.0f);
        glRotatef(-40.0f * s, 0.0f, 1.0f, 0.0f);
        drawCurvedFin(0.45f, 0.35f, 0.08f);
        glPopMatrix();
    }
    glPushMatrix();
    glTranslatef(-1.02f, 0.0f, 0.0f);
    glRotatef(tailAngle * 0.8f, 0.0f, 1.0f, 0.0f);
    glScalef(0.62f, 0.58f, 1.0f);
    drawTail();
    glPopMatrix();
}

void Fish::drawStingray(float phase) {
    GLfloat bodyCol[] = { style.body[0], style.body[1], style.body[2], 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, bodyCol);
    const int segs = 28;
    const float R = 1.42f;

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.15f, 0.22f, 0.0f);
    for (int i = 0; i <= segs; i++) {
        float a = (float)i / segs * 2.0f * (float)M_PI;
        float px = std::cos(a) * R * 0.92f;
        float pz = std::sin(a) * R * 1.18f;
        float wingWave = std::sin(phase * 0.85f - px * 1.4f) * 0.22f * std::fabs(std::sin(a));
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(px, wingWave, pz);
    }
    glEnd();

    GLfloat bellyCol[] = { style.belly[0], style.belly[1], style.belly[2], 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, bellyCol);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(0.15f, -0.06f, 0.0f);
    for (int i = segs; i >= 0; i--) {
        float a = (float)i / segs * 2.0f * (float)M_PI;
        float px = std::cos(a) * R * 0.92f;
        float pz = std::sin(a) * R * 1.18f;
        float wingWave = std::sin(phase * 0.85f - px * 1.4f) * 0.22f * std::fabs(std::sin(a));
        glVertex3f(px, wingWave - 0.02f, pz);
    }
    glEnd();

    GLfloat spotCol[] = { style.accent[0], style.accent[1], style.accent[2], 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, spotCol);
    const float raySpots[8][2] = {
        { 0.30f,  0.45f}, { 0.30f, -0.45f}, {-0.15f,  0.75f}, {-0.15f, -0.75f},
        {-0.55f,  0.45f}, {-0.55f, -0.45f}, { 0.65f,  0.22f}, { 0.65f, -0.22f}
    };
    for (int i = 0; i < 8; i++) {
        glPushMatrix();
        glTranslatef(raySpots[i][0], 0.16f, raySpots[i][1]);
        glScalef(1.0f, 0.35f, 1.0f);
        glutSolidSphere(0.11, 8, 6);
        glPopMatrix();
    }

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, bodyCol);
    glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int i = 0; i <= 12; i++) {
        float t = (float)i / 12.0f;
        float tx = -1.15f - 2.25f * t;
        float tz = std::sin(phase * 0.7f - t * 2.5f) * 0.28f * t;
        float w  = 0.12f * (1.0f - t * 0.85f);
        glVertex3f(tx, 0.02f, tz - w);
        glVertex3f(tx, 0.02f, tz + w);
    }
    glEnd();
}

void Fish::drawJellyfish(float phase) {
    (void)phase;
    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    float pulse = 1.0f + 0.15f * std::sin(globalTime * 2.8f + verticalPhase);

    GLfloat bellCol[]  = { style.body[0], style.body[1], style.body[2], 0.78f };
    GLfloat bellEmit[] = { 0.45f, 0.20f, 0.70f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, bellCol);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, bellEmit);

    glPushMatrix();
    glScalef(1.05f * pulse, 0.75f / pulse, 1.05f * pulse);
    glutSolidSphere(0.75, 18, 12);
    glPopMatrix();

    glDisable(GL_LIGHTING);
    glLineWidth(2.2f);
    glColor4f(0.92f, 0.70f, 1.0f, 0.82f);
    for (int t = 0; t < 8; t++) {
        float a = t * (2.0f * (float)M_PI / 8.0f);
        float rx = 0.36f * std::cos(a);
        float rz = 0.36f * std::sin(a);
        glBegin(GL_LINE_STRIP);
        for (int i = 0; i <= 10; i++) {
            float f = (float)i / 10.0f;
            float swayX = std::sin(globalTime * 2.8f + verticalPhase + t + f * 3.5f) * 0.22f * f;
            float swayZ = std::cos(globalTime * 2.4f + verticalPhase + t + f * 3.0f) * 0.22f * f;
            glVertex3f(rx + swayX, -0.25f - f * 2.0f, rz + swayZ);
        }
        glEnd();
    }
    glPopAttrib();
}

void Fish::drawSeaTurtle(float phase) {
    (void)phase;
    GLfloat shellCol[] = { style.body[0], style.body[1], style.body[2], 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, shellCol);
    glPushMatrix();
    glScalef(1.30f, 0.62f, 1.05f);
    glutSolidSphere(0.90, 18, 12);
    glPopMatrix();

    GLfloat bellyCol[] = { style.belly[0], style.belly[1], style.belly[2], 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, bellyCol);
    glPushMatrix();
    glTranslatef(0.0f, -0.18f, 0.0f);
    glScalef(1.12f, 0.25f, 0.88f);
    glutSolidSphere(0.85, 14, 10);
    glPopMatrix();

    GLfloat skinCol[] = { style.fin[0], style.fin[1], style.fin[2], 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, skinCol);
    glPushMatrix();
    glTranslatef(1.22f, 0.10f, 0.0f);
    glScalef(0.52f, 0.40f, 0.42f);
    glutSolidSphere(0.85, 12, 10);
    glPopMatrix();

    GLfloat whiteCol[] = { 1.00f, 1.00f, 1.00f, 1.0f };
    GLfloat eyeCol[]   = { 0.04f, 0.04f, 0.06f, 1.0f };
    for (int s = -1; s <= 1; s += 2) {
        glPushMatrix();
        glTranslatef(1.42f, 0.20f, 0.26f * s);
        glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, whiteCol);
        glutSolidSphere(0.11, 10, 8);
        glTranslatef(0.03f, 0.0f, 0.06f * s);
        glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, eyeCol);
        glutSolidSphere(0.065, 8, 6);
        glPopMatrix();
    }

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, skinCol);
    float flap = std::sin(globalTime * 2.8f + verticalPhase) * 26.0f;
    for (int s = -1; s <= 1; s += 2) {
        glPushMatrix();
        glTranslatef(0.45f, -0.05f, 0.85f * s);
        glRotatef(flap * s, 1.0f, 0.0f, 0.0f);
        glRotatef(-25.0f * s, 0.0f, 1.0f, 0.0f);
        glScalef(0.45f, 0.12f, 1.05f);
        glutSolidSphere(0.85, 10, 8);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(-0.95f, -0.08f, 0.55f * s);
        glRotatef(-flap * 0.4f * s, 1.0f, 0.0f, 0.0f);
        glScalef(0.35f, 0.10f, 0.55f);
        glutSolidSphere(0.75, 8, 6);
        glPopMatrix();
    }
}

void Fish::draw() {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(heading, 0.0f, 1.0f, 0.0f);
    glScalef(sizeScale, sizeScale, sizeScale);

    GLfloat matSpecular[] = { 0.35f, 0.35f, 0.35f, 1.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, matSpecular);
    glMaterialf(GL_FRONT, GL_SHININESS, 32.0f);

    if (style.bodyType == FishBodyType::Pufferfish) {
        drawPufferfish(wavePhase);
    } else if (style.bodyType == FishBodyType::Stingray) {
        drawStingray(wavePhase);
    } else if (style.bodyType == FishBodyType::Jellyfish) {
        drawJellyfish(wavePhase);
    } else if (style.bodyType == FishBodyType::SeaTurtle) {
        drawSeaTurtle(wavePhase);
    } else {
        drawBody(wavePhase);
        drawEyes(wavePhase);
        drawHeadDetails(wavePhase, style);

        setFinMaterial(style.fin[0], style.fin[1], style.fin[2]);
        drawDorsalFin(wavePhase);
        drawAnalFin(wavePhase);
        drawPelvicFins(wavePhase);
        drawPectoralFins(wavePhase);

        float dTail = lateralOffset(1.0f, wavePhase);
        glPushMatrix();
        glTranslatef(-1.42f, 0.0f, dTail);
        glRotatef(tailAngle, 0.0f, 1.0f, 0.0f);
        drawTail();
        glPopMatrix();
    }

    glPopMatrix();
}
