#pragma once

#include "common.h"

enum class FishBodyType {
    Standard,
    Pufferfish,
    Stingray,
    Jellyfish,
    SeaTurtle
};

struct FishSpecies {
    float body[3];
    float belly[3];
    float fin[3];
    float accent[3];

    float heightScale;
    float widthScale;
    float backStart;

    int   stripeCount;
    float stripeHalfWidth;
    float stripeOpacity;
    bool  stripeBorder;
    bool  lateralLine;
    bool  paletteMark;
    bool  dorsalFilament;

    float tailFork;
    float dorsalHeight;

    FishBodyType bodyType;
};

FishSpecies speciesGoldfish();
FishSpecies speciesTallStriped();
FishSpecies speciesYellow();
FishSpecies speciesRedLine();
FishSpecies speciesRedBack();
FishSpecies speciesBlueStriped();
FishSpecies speciesBlueYellowTail();
FishSpecies speciesClownfish();
FishSpecies speciesPurpleFairy();
FishSpecies speciesBlueTang();
FishSpecies speciesYellowTang();
FishSpecies speciesMoorishIdol();
FishSpecies speciesBlueDamsel();
FishSpecies speciesBlackWhiteStriped();
FishSpecies speciesPufferfish();
FishSpecies speciesStingray();
FishSpecies speciesJellyfish();
FishSpecies speciesSeaTurtle();
FishSpecies speciesAngelfish();

float profileR(float u);
float lateralOffset(float u, float phase);
V3 bodyPoint(float u, float v, float phase, float heightScale = 1.0f, float widthScale = 1.0f);
V3 bodyNormal(float u, float v, float phase, float heightScale = 1.0f, float widthScale = 1.0f);

class Fish {
public:
    float x, y, z;
    float heading, targetHeading;
    float speed;
    float cruiseY, verticalPhase, turnTimer;
    float tailAngle, finAngle;
    float wavePhase;
    float sizeScale;
    FishSpecies style;

    Fish(float startX, float startY, float startZ, float scale, const FishSpecies& species);

    void update(float dt);
    void draw();

private:
    void applyVertexColor(float u, float v) const;
    void drawBody(float phase);
    void drawEyes(float phase);
    void drawDorsalFin(float phase);
    void drawAnalFin(float phase);
    void drawPelvicFins(float phase);
    void drawPectoralFins(float phase);
    void drawCurvedFin(float scaleX, float scaleY, float scaleZ);
    void drawTail();
    void drawPufferfish(float phase);
    void drawStingray(float phase);
    void drawJellyfish(float phase);
    void drawSeaTurtle(float phase);
    void setFinMaterial(float fr, float fg, float fb);
};
