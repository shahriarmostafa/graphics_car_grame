// NEW CODE: This file is the revised game. All code is new or adapted unless
// a block is explicitly marked REUSED; see NEW_SYNTAX.txt for provenance.
#include <windows.h> // Windows/GLUT setup from the usable repository.
#include <GL/glut.h>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <vector>

// NEW CODE: A compact state-driven game loop replaces the prototype's
// separate cover-page and scattered update functions.

const int WIDTH = 800;
const int HEIGHT = 600;
const float PI = 3.14159265358979323846f;

struct Entity {
    float x;
    float y;
    float speed;
    float size;
    int kind;
    bool active;
};

static float boatOffset = 0.0f;
static float turbineAngle = 0.0f;
static float rainOffset = 0.0f;
static float worldProgress = 0.0f;
static float carX = 400.0f;
static float carY = 100.0f;
static const float regularSpeed = 6.0f;
static float carSpeed = regularSpeed;
static float distanceTravelled = 0.0f;
static int score = 0;
static int bonusScore = 0;
static int lives = 3;
static bool gameOver = false;
static bool paused = false;
static bool nightMode = false;
static bool spacePressed = false;
static bool nightKeyPressed = false;
static bool leftPressed = false;
static bool rightPressed = false;
static bool upPressed = false;
static bool downPressed = false;
static int invulnerableFrames = 0;
static int rainFrames = 0;
static int nitroFrames = 0;
static const float maxFuel = 100.0f;
static const float baseFuelDrain = 0.0267f;
static const float fuelRefill = 30.0f;
static float fuel = maxFuel;
static bool outOfFuel = false;
static float obstacleTravel = 0.0f, lifeTravel = 0.0f, nitroTravel = 0.0f, fuelTravel = 0.0f;
static std::vector<Entity> obstacles;
static std::vector<Entity> livesItems;
static std::vector<Entity> nitroItems;
static std::vector<Entity> fuelItems;

static float randomFloat(float low, float high)
{
    return low + static_cast<float>(rand()) / static_cast<float>(RAND_MAX) * (high - low);
}

static void drawQuad(float x1, float y1, float x2, float y2)
{
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

static void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3)
{
    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glEnd();
}

static void drawCircle(float cx, float cy, float radius)
{
    // NEW SYNTAX: GL_POLYGON loop is a small addition to draw polished wheels,
    // rocks, boats and collectible circles.
    glBegin(GL_POLYGON);
    for (int i = 0; i < 36; ++i) {
        float angle = 2.0f * PI * i / 36.0f;
        glVertex2f(cx + radius * cos(angle), cy + radius * sin(angle));
    }
    glEnd();
}

static void drawText(float x, float y, void *font, const char *text, const float color[3])
{
    glColor3f(color[0], color[1], color[2]);
    glRasterPos2f(x, y);
    for (const char *c = text; *c; ++c)
        glutBitmapCharacter(font, *c);
}

static void drawTextf(float x, float y, void *font, const float color[3],
                      const char *format, ...)
{
    char buffer[128];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    drawText(x, y, font, buffer, color);
}

static void drawHeart(float cx, float cy, float size)
{
    glPushMatrix();
    glTranslatef(cx, cy, 0.0f);
    glScalef(size, size, 1.0f); // NEW: scale the original heart for this projection.
    // REUSED: the two heart halves and their vertices come from health() in
    // usable_repo/main.cpp; the color is supplied by the caller.
    glBegin(GL_POLYGON);
    glVertex2f(0,0.5f); glVertex2f(0.1248f,0.5541f);
    glVertex2f(0.2434f,0.5333f); glVertex2f(0.3162f,0.4397f);
    glVertex2f(0.3162f,0.3273f); glVertex2f(0.2704f,0.2296f);
    glVertex2f(0.1914f,0.1318f); glVertex2f(0.1144f,0.0444f);
    glVertex2f(0,-0.0388f);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(0,0.5f); glVertex2f(-0.1248f,0.5541f);
    glVertex2f(-0.2434f,0.5333f); glVertex2f(-0.3162f,0.4397f);
    glVertex2f(-0.3162f,0.3273f); glVertex2f(-0.2704f,0.2296f);
    glVertex2f(-0.1914f,0.1318f); glVertex2f(-0.1144f,0.0444f);
    glVertex2f(0,-0.0388f);
    glEnd();
    glPopMatrix();
}

static void drawHouse(float x, float y, float scale)
{
    // NEW: Map the original normalized house coordinates into world pixels.
    glPushMatrix();
    glTranslatef(x + 430.0f * scale, y + 230.0f * scale, 0.0f);
    glScalef(500.0f * scale, 500.0f * scale, 1.0f);
    // REUSED: house faces, roof, door and window from Home() in usable_repo.
    //// Building

    //1ST HOUSE
    //1st
    glPushMatrix();
    glBegin(GL_QUADS);
    glColor3f(0.501f,0.0f,.0f);
    glVertex2f(-.9f,-0.32f);
    glVertex2f(-.88f,-0.38f);
    glVertex2f(-.78f,-.38f);
    glVertex2f(-.82f,-.32f);
    glEnd();


    glBegin(GL_QUADS);//2nd with door
    glColor3f(0.556f,0.737f,.556f);
    glVertex2f(-.8f,-.46f);
    glVertex2f(-.88f,-0.46f);
    glVertex2f(-.88f,-.38f);
    glVertex2f(-.8f,-.38f);
    glEnd();


    glBegin(GL_POLYGON);//3rd with window
    glColor3f(0.180f,0.542f,.341f);
    glVertex2f(-.88f,-0.38f);
    glVertex2f(-.94f,-.38f);
    glVertex2f(-.94f,-.46f);
    glVertex2f(-.88f,-.48f);
    glEnd();


    glBegin(GL_QUADS);//4 th
    glColor3f(0.501f,0.0f,.0f);
    glVertex2f(-.92f,-0.32f);
    glVertex2f(-.96f,-.38f);
    glVertex2f(-.94f,-.38f);
    glVertex2f(-.9f,-.32f);
    glEnd();


    glBegin(GL_QUADS);//5 th
    glColor3f(0.0f,0.0f,0.0f);
    glVertex2f(-.88f,-0.48f);
    glVertex2f(-.8f,-.48f);
    glVertex2f(-.8f,-.46f);
    glVertex2f(-.88f,-.46f);
    glEnd();


    glBegin(GL_QUADS); //6th
    glColor3f(0.0f,0.0f,0.0f);
    glVertex2f(-.94f,-0.44f);
    glVertex2f(-.94f,-.46f);
    glVertex2f(-.88f,-.48f);
    glVertex2f(-.88f,-.46f);
    glEnd();

    glBegin(GL_QUADS);//DOOR
    glColor3f(1.f,1.f,1.f);
    glVertex2f(-.845f,-0.41f);
    glVertex2f(-.845f,-.46f);
    glVertex2f(-.825f,-.46f);
    glVertex2f(-.825f,-.41f);
    glEnd();


    glBegin(GL_QUADS);//window
    glColor3f(0.0f,0.0f,1.0f);
    glVertex2f(-.9f,-0.4f);
    glVertex2f(-.92f,-.4f);
    glVertex2f(-.92f,-.42f);
    glVertex2f(-.9f,-.42f);
    glEnd();


    glBegin(GL_TRIANGLES);
    glColor3f(0.180f,0.542f,.341f);
    glVertex2f(-.88f,-0.38f);
    glVertex2f(-.94f,-.38f);
    glVertex2f(-.9f,-.32f);

    glEnd();
	glPopMatrix();
    // NEW: restore the world transformation for subsequent objects.
    glPopMatrix();
}

static void drawTree(float x, float y, float scale)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    glColor3f(0.36f, 0.20f, 0.08f);
    drawQuad(-5.0f, 0.0f, 5.0f, 28.0f);
    glColor3f(0.11f, 0.48f, 0.20f);
    drawCircle(0.0f, 40.0f, 20.0f);
    glColor3f(0.16f, 0.60f, 0.24f);
    drawCircle(-14.0f, 34.0f, 15.0f);
    drawCircle(14.0f, 34.0f, 15.0f);
    glPopMatrix();
}

static void drawMountain(float x, float baseY, float height, float width)
{
    glColor3f(0.43f, 0.52f, 0.56f);
    drawTriangle(x - width, baseY, x + width, baseY, x, baseY + height);
    glColor3f(0.92f, 0.94f, 0.95f);
    drawTriangle(x - width * 0.30f, baseY + height * 0.63f,
                 x + width * 0.30f, baseY + height * 0.63f,
                 x, baseY + height);
}

static void drawLake(float x, float y, float scale)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(1.65f * scale, 0.58f * scale, 1.0f);
    glColor3f(0.68f, 0.66f, 0.39f);
    drawCircle(0.0f, 0.0f, 44.0f);
    glColor3f(0.10f, 0.48f, 0.72f);
    drawCircle(0.0f, 0.0f, 36.0f);
    glColor3f(0.60f, 0.87f, 0.91f);
    drawQuad(-26.0f, 1.0f, -8.0f, 3.0f);
    drawQuad(8.0f, -5.0f, 23.0f, -3.0f);
    glPopMatrix();
}

static void drawTurbine(float x, float baseY, float scale)
{
    const float towerHeight = 125.0f * scale;
    const float bladeLength = 29.0f * scale;

    glPushMatrix();
    glTranslatef(x, baseY, 0.0f);
    glColor3f(0.62f, 0.65f, 0.66f);
    glBegin(GL_QUADS);
    glVertex2f(-5.0f * scale, 0.0f);
    glVertex2f(5.0f * scale, 0.0f);
    glVertex2f(2.0f * scale, towerHeight);
    glVertex2f(-2.0f * scale, towerHeight);
    glEnd();

    glPushMatrix();
    glTranslatef(0.0f, towerHeight, 0.0f);
    glRotatef(turbineAngle, 0.0f, 0.0f, 1.0f);
    glColor3f(0.92f, 0.94f, 0.92f);
    glLineWidth(4.0f * scale);
    glBegin(GL_LINES);
    glVertex2f(-bladeLength, 0.0f); glVertex2f(bladeLength, 0.0f);
    glVertex2f(0.0f, -bladeLength); glVertex2f(0.0f, bladeLength);
    glEnd();
    glLineWidth(1.0f);
    glColor3f(0.35f, 0.39f, 0.40f);
    drawCircle(0.0f, 0.0f, 5.0f * scale);
    glPopMatrix();
    glPopMatrix();
}

static void drawStreetLight(float x, float baseY, bool facesRight, bool lit)
{
    const float topY = baseY + 76.0f;
    const float lampX = x + (facesRight ? 14.0f : -14.0f);

    glColor3f(0.48f, 0.53f, 0.64f);
    drawQuad(x - 2.0f, baseY, x + 2.0f, topY);
    drawQuad(facesRight ? x : lampX, topY - 4.0f,
             facesRight ? lampX : x, topY);

    if (lit) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(1.0f, 0.82f, 0.31f, 0.22f);
        drawCircle(lampX, topY - 5.0f, 19.0f);
        glDisable(GL_BLEND);
        glColor3f(1.0f, 0.88f, 0.42f);
    } else {
        glColor3f(0.52f, 0.58f, 0.60f);
    }
    drawQuad(lampX - 5.0f, topY - 8.0f, lampX + 5.0f, topY - 3.0f);
}

static void drawRain()
{
    if (rainFrames <= 0)
        return;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.72f, 0.84f, 1.0f, 0.68f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    for (int x = 12; x < WIDTH; x += 43) {
        for (int row = 0; row < 12; ++row) {
            const float y = fmod(row * 55.0f - rainOffset + 660.0f, 660.0f);
            if (y < 548.0f) {
                glVertex2f(static_cast<float>(x), y);
                glVertex2f(static_cast<float>(x - 6), y - 16.0f);
            }
        }
    }
    glEnd();
    glLineWidth(1.0f);
    glDisable(GL_BLEND);
}

// NEW CODE: The world is divided into continuous 1100-unit sections. Drawing
// the visible parts of adjacent sections makes transitions scroll past the car.
static void drawShop(float x, float y)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glColor3f(0.94f, 0.62f, 0.22f); drawQuad(-42, 0, 42, 50);
    glColor3f(0.16f, 0.58f, 0.62f); drawQuad(-33, 5, 33, 31);
    glColor3f(0.88f, 0.24f, 0.20f); drawQuad(-47, 38, 47, 49);
    glColor3f(0.98f, 0.76f, 0.28f);
    for (int x1 = -42; x1 < 42; x1 += 24) drawQuad(x1, 38, x1 + 12, 49);
    glColor3f(0.25f, 0.48f, 0.38f); drawQuad(-43, 0, -38, 38); drawQuad(38, 0, 43, 38);
    glPopMatrix();
}

static void drawCityStreet(float y)
{
    glColor3f(0.78f, 0.77f, 0.72f);
    drawQuad(0.0f, y - 5.0f, 260.0f, y);
    drawQuad(540.0f, y - 5.0f, 800.0f, y);
    drawQuad(0.0f, y + 30.0f, 260.0f, y + 35.0f);
    drawQuad(540.0f, y + 30.0f, 800.0f, y + 35.0f);
    glColor3f(0.25f, 0.26f, 0.28f);
    drawQuad(0.0f, y, 260.0f, y + 30.0f);
    drawQuad(540.0f, y, 800.0f, y + 30.0f);
}

static void drawBuilding(float x, float y, float width, float height, int style)
{
    static const float wallColors[5][3] = {
        {0.88f, 0.35f, 0.25f},
        {0.96f, 0.66f, 0.22f},
        {0.23f, 0.64f, 0.47f},
        {0.27f, 0.54f, 0.81f},
        {0.72f, 0.39f, 0.68f}
    };
    static const float roofColors[5][3] = {
        {0.60f, 0.18f, 0.16f},
        {0.68f, 0.37f, 0.10f},
        {0.12f, 0.42f, 0.29f},
        {0.13f, 0.30f, 0.55f},
        {0.46f, 0.20f, 0.47f}
    };
    const int color = style % 5;

    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glColor3f(wallColors[color][0], wallColors[color][1], wallColors[color][2]);
    drawQuad(-width * 0.5f, 0.0f, width * 0.5f, height);

    glColor3f(roofColors[color][0], roofColors[color][1], roofColors[color][2]);
    if (style % 3 == 1) {
        drawQuad(-width * 0.5f - 4.0f, height - 5.0f,
                 width * 0.5f + 4.0f, height + 5.0f);
    } else if (style % 3 == 2) {
        drawTriangle(-width * 0.5f - 4.0f, height - 3.0f,
                     width * 0.5f + 4.0f, height - 3.0f,
                     0.0f, height + 19.0f);
    } else {
        drawQuad(-width * 0.5f - 3.0f, height - 5.0f,
                 width * 0.5f + 3.0f, height + 3.0f);
    }

    const int columns = width > 85.0f ? 3 : 2;
    const int floors = height > 105.0f ? 3 : 2;
    const float windowWidth = 12.0f;
    const float windowHeight = 16.0f;
    glColor3f(0.28f, 0.81f, 0.88f);
    for (int floor = 0; floor < floors; ++floor) {
        const float windowY = 20.0f + floor * 31.0f;
        for (int column = 0; column < columns; ++column) {
            const float windowX = -width * 0.5f +
                (column + 1) * width / (columns + 1);
            drawQuad(windowX - windowWidth * 0.5f, windowY,
                     windowX + windowWidth * 0.5f, windowY + windowHeight);
        }
    }

    glPopMatrix();
}

static void drawRoad()
{
    if (nightMode)
        glClearColor(0.025f, 0.04f, 0.10f, 1.0f);
    else
        glClearColor(0.43f, 0.68f, 0.32f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    const float sectionLength = 1100.0f;
    int first = static_cast<int>(worldProgress / sectionLength);
    // Each section is positioned in world space, not reset at zone changes.
    for (int section = first; section <= first + 1; ++section) {
        int zone = section % 5;
        float base = section * sectionLength - worldProgress;
        float top = base + sectionLength;
        const bool cityZone = zone == 0 || zone == 2;
        if (cityZone)
            glColor3f(0.48f, 0.49f, 0.50f);
        else
            glColor3f(zone == 1 ? 0.22f : 0.43f,
                      zone == 1 ? 0.47f : 0.68f,
                      zone == 1 ? 0.22f : 0.32f);
        drawQuad(0, base, 800, top);
        if (cityZone) {
            glColor3f(0.63f, 0.62f, 0.59f);
            drawQuad(0, base, 250, top);
            drawQuad(550, base, 800, top);
            glColor3f(0.80f, 0.78f, 0.72f);
            drawQuad(250, base, 269, top);
            drawQuad(531, base, 550, top);
        }
        // A river/lake passes under the bridge, including water on both sides.
        if (zone == 4) {
            glColor3f(0.13f, 0.48f, 0.68f); drawQuad(0, base + 200, 800, base + 720);
            glColor3f(0.38f, 0.72f, 0.80f);
            for (int row = 240; row < 700; row += 65) {
                drawQuad(35, base + row, 135, base + row + 3);
                drawQuad(620, base + row + 25, 750, base + row + 28);
            }
            float bx = 120.0f + 55.0f * sin(boatOffset * 0.012f);
            float by = base + 430;
            glColor3f(0.40f, 0.20f, 0.10f);
            drawTriangle(bx - 35, by, bx + 35, by, bx + 20, by - 14);
            glColor3f(0.95f, 0.92f, 0.79f);
            drawTriangle(bx, by + 4, bx, by + 48, bx + 30, by + 8);
        }
        glColor3f(0.31f, 0.32f, 0.34f); drawQuad(270, base, 530, top);
        glColor3f(0.91f, 0.91f, 0.84f); drawQuad(270, base, 278, top); drawQuad(522, base, 530, top);
        if (zone == 4) {
            glColor3f(0.56f, 0.53f, 0.46f);
            drawQuad(251, base + 200, 269, base + 720); drawQuad(531, base + 200, 549, base + 720);
            glColor3f(0.87f, 0.82f, 0.70f);
            for (int y = 205; y < 720; y += 55) {
                drawQuad(249, base + y, 270, base + y + 6);
                drawQuad(530, base + y, 551, base + y + 6);
            }
        }
        if (cityZone) {
            for (int street = 0; street < 3; ++street)
                drawCityStreet(base + 245.0f + street * 275.0f);
        }
        // Objects use the same world coordinates as their section.
        const int rowCount = cityZone ? 4 : 5;
        const float rowSpacing = cityZone ? 275.0f : 220.0f;
        for (int row = 0; row < rowCount; ++row) {
            float y = base + row * rowSpacing + 35.0f;
            if (zone == 0) {
                drawBuilding(45, y, 64, 82, row + section);
                drawBuilding(125, y, 78, 100, row + section + 1);
                drawBuilding(205, y, 52, 86, row + section + 2);
                drawBuilding(595, y, 52, 86, row + section + 2);
                drawBuilding(675, y, 78, 100, row + section + 1);
                drawBuilding(755, y, 64, 82, row + section);
            } else if (zone == 1) {
                drawTree(65, y, 1.1f); drawTree(160, y + 55, 1.0f);
                drawTree(225, y - 30, 0.8f); drawTree(585, y + 30, 0.9f);
                drawTree(675, y - 10, 1.1f); drawTree(750, y + 65, 0.85f);
                if (row == 2) {
                    drawHouse(110, y + 100, 0.75f);
                    drawHouse(690, y + 100, 0.75f);
                }
            } else if (zone == 2) {
                if (row == 2) {
                    drawBuilding(45, y, 64, 90, row + section);
                    drawShop(125, y);
                    drawBuilding(205, y, 52, 82, row + section + 2);
                    drawBuilding(595, y, 52, 82, row + section + 2);
                    drawShop(675, y);
                    drawBuilding(755, y, 64, 90, row + section);
                } else {
                    drawBuilding(45, y, 64, 90, row + section);
                    drawBuilding(125, y, 78, 110, row + section + 1);
                    drawBuilding(205, y, 52, 82, row + section + 2);
                    drawBuilding(595, y, 52, 82, row + section + 2);
                    drawBuilding(675, y, 78, 110, row + section + 1);
                    drawBuilding(755, y, 64, 90, row + section);
                }
            } else if (zone == 3) {
                if (row == 0 || row == 3) {
                    const bool lakeOnLeft = (row + section) % 2 == 0;
                    drawLake(lakeOnLeft ? 120.0f : 680.0f, y + 18.0f,
                             row == 0 ? 1.35f : 1.45f);
                    if (lakeOnLeft) {
                        drawTree(35, y + 5, 0.65f);
                        drawTree(235, y + 5, 0.65f);
                    } else {
                        drawTree(565, y + 5, 0.65f);
                        drawTree(765, y + 5, 0.65f);
                    }
                } else {
                    const int leftMountainCount = (row + section) % 3 + 1;
                    const int rightMountainCount = (row + section + 1) % 3 + 1;
                    if (leftMountainCount == 1) {
                        drawMountain(130, y + 18, 68, 60);
                    } else {
                        drawMountain(55, y, 45, 45);
                        drawMountain(130, y + 18, 68, 60);
                        if (leftMountainCount == 3)
                            drawMountain(215, y + 5, 42, 35);
                    }
                    if (rightMountainCount == 1) {
                        drawMountain(670, y + 18, 68, 60);
                    } else {
                        drawMountain(670, y + 18, 68, 60);
                        drawMountain(745, y, 45, 45);
                        if (rightMountainCount == 3)
                            drawMountain(585, y + 5, 42, 35);
                    }
                }
                if (row == 1)
                    drawTurbine(180, y, 0.9f);
                else if (row == 4)
                    drawTurbine(620, y, 1.05f);
            } else if (row == 0 || row == 4) {
                drawTree(120, y, 0.9f); drawTree(670, y, 0.9f);
            }
        }
    }
    glColor3f(1.0f, 0.82f, 0.20f);
    float stripeOffset = fmod(110.0f - fmod(worldProgress, 110.0f), 110.0f);
    for (float y = -110.0f + stripeOffset; y < 600.0f; y += 110.0f)
        drawQuad(396, y, 404, y + 55);
    if (nightMode || rainFrames > 0) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        if (nightMode)
            glColor4f(0.025f, 0.035f, 0.12f, 0.62f);
        else
            glColor4f(0.22f, 0.30f, 0.42f, 0.13f);
        drawQuad(0.0f, 0.0f, 800.0f, 548.0f);
        glDisable(GL_BLEND);
    }
    const float lightOffset = fmod(220.0f - fmod(worldProgress, 220.0f), 220.0f);
    for (float y = -220.0f + lightOffset; y < 650.0f; y += 220.0f) {
        drawStreetLight(258.0f, y, true, nightMode);
        drawStreetLight(542.0f, y, false, nightMode);
    }
    const float zoneColor[] = {1.0f, 0.95f, 0.76f};
    int zone = static_cast<int>((worldProgress + 100.0f) / sectionLength) % 5;
    const char *name = zone == 0 ? "SMALL TOWN" : zone == 1 ? "FOREST ROAD" :
                       zone == 2 ? "CITY BLOCKS" : zone == 3 ? "MOUNTAIN GRASSLAND" :
                       "RIVER CROSSING";
    drawText(18, 525, GLUT_BITMAP_HELVETICA_12, name, zoneColor);
}

static void drawPlayerCar()
{
    glPushMatrix();
    glTranslatef(carX, carY, 0.0f);

    if (nightMode) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(1.0f, 0.88f, 0.48f, 0.20f);
        glBegin(GL_TRIANGLES);
        glVertex2f(-20.0f, 42.0f); glVertex2f(-10.0f, 42.0f); glVertex2f(-28.0f, 205.0f);
        glVertex2f(-20.0f, 42.0f); glVertex2f(-28.0f, 205.0f); glVertex2f(-65.0f, 205.0f);
        glVertex2f(10.0f, 42.0f); glVertex2f(20.0f, 42.0f); glVertex2f(28.0f, 205.0f);
        glVertex2f(20.0f, 42.0f); glVertex2f(65.0f, 205.0f); glVertex2f(28.0f, 205.0f);
        glEnd();
        glDisable(GL_BLEND);
    }

    // Simple wheels.
    glColor3f(0.025f, 0.027f, 0.03f);
    drawQuad(-34,-16,-25,3); drawQuad(25,-16,34,3);
    drawQuad(-34,26,-25,43); drawQuad(25,26,34,43);

    // Simple rectangular body.
    glColor3f(0.055f, 0.18f, 0.48f);
    drawQuad(-24,-25,24,43);

    // Simple roof and windows.
    glColor3f(0.12f, 0.31f, 0.68f);
    drawQuad(-18,-12,18,28);
    glColor3f(0.38f, 0.68f, 0.78f);
    drawQuad(-14,14,14,27); drawQuad(-14,-8,14,-1);

    // Simple lights.
    glColor3f(1.0f, 0.98f, nightMode ? 0.76f : 0.64f);
    drawQuad(-20,36,-10,42); drawQuad(10,36,20,42);
    glColor3f(0.90f, 0.08f, 0.06f);
    drawQuad(-23,-24,-11,-20); drawQuad(11,-24,23,-20);
    glPopMatrix();
}

static void drawObstacle(const Entity &e)
{
    glPushMatrix();
    glTranslatef(e.x, e.y, 0.0f);
    if (e.kind == 0) {
        // Simple traffic-car body.
        if (e.x < 350.0f) {
            glColor3f(0.72f, 0.08f, 0.07f);
        } else if (e.x > 450.0f) {
            glColor3f(0.10f, 0.44f, 0.18f);
        } else {
            glColor3f(0.72f, 0.46f, 0.08f);
        }
        drawQuad(-24,-25,24,43);

        glColor3f(0.025f, 0.027f, 0.03f);
        drawQuad(-34,-15,-25,-1); drawQuad(25,-15,34,-1);
        drawQuad(-34,25,-25,39); drawQuad(25,25,34,39);

        glColor3f(0.10f, 0.22f, 0.28f);
        drawQuad(-16,-10,16,28);
        glColor3f(0.38f, 0.68f, 0.78f);
        drawQuad(-12,12,12,24); drawQuad(-12,-7,12,0);

        glColor3f(1.0f, 0.92f, 0.58f);
        drawQuad(-22,36,-11,41); drawQuad(11,36,22,41);
        glColor3f(0.90f, 0.05f, 0.04f);
        drawQuad(-22,-23,-12,-19); drawQuad(12,-23,22,-19);
    } else {
        glColor3f(0.95f, 0.35f, 0.08f);
        drawQuad(-30.0f, -10.0f, 30.0f, 10.0f);
        glColor3f(0.92f, 0.92f, 0.92f);
        drawQuad(-24.0f, -8.0f, -10.0f, 8.0f);
        drawQuad(10.0f, -8.0f, 24.0f, 8.0f);
    }
    glPopMatrix();
}

static void drawNitroItem(const Entity &e)
{
    glPushMatrix();
    glTranslatef(e.x, e.y, 0.0f);
    glColor3f(0.10f, 0.32f, 0.82f);
    drawCircle(0.0f, 0.0f, 22.0f);
    glColor3f(0.12f, 0.72f, 0.95f);
    drawCircle(0.0f, 0.0f, 17.0f);
    glColor3f(1.0f, 0.88f, 0.22f);
    glBegin(GL_POLYGON);
    glVertex2f(2.0f, 14.0f); glVertex2f(-8.0f, -1.0f);
    glVertex2f(-1.0f, -1.0f); glVertex2f(-4.0f, -14.0f);
    glVertex2f(9.0f, 3.0f); glVertex2f(2.0f, 3.0f);
    glEnd();
    glPopMatrix();
}

static void drawFuelItem(const Entity &e)
{
    glPushMatrix();
    glTranslatef(e.x, e.y, 0.0f);
    glColor3f(0.78f, 0.10f, 0.08f);
    drawQuad(-14.0f, -18.0f, 14.0f, 14.0f);
    glColor3f(0.52f, 0.05f, 0.04f);
    drawQuad(-14.0f, -18.0f, 14.0f, -13.0f);
    glColor3f(0.20f, 0.20f, 0.22f);
    drawQuad(-9.0f, 14.0f, -3.0f, 22.0f);
    drawQuad(-9.0f, 18.0f, 10.0f, 22.0f);
    glColor3f(0.96f, 0.80f, 0.18f);
    drawCircle(0.0f, -2.0f, 8.0f);
    glColor3f(0.78f, 0.10f, 0.08f);
    drawCircle(0.0f, -2.0f, 4.5f);
    glPopMatrix();
}

static void spawnObstacle()
{
    float lanes[] = {330.0f, 400.0f, 470.0f};
    Entity e;
    e.x = lanes[rand() % 3];
    e.y = 650.0f;
    e.speed = randomFloat(0.9f, 1.8f);
    e.size = 30.0f;
    e.kind = rand() % 2;
    e.active = true;
    obstacles.push_back(e);
}

static void spawnLifeItem()
{
    float lanes[] = {330.0f, 400.0f, 470.0f};
    Entity e;
    e.x = lanes[rand() % 3];
    e.y = 680.0f;
    e.speed = 1.2f;
    e.size = 20.0f;
    e.kind = 2;
    e.active = true;
    livesItems.push_back(e);
}

static void spawnNitroItem()
{
    float lanes[] = {330.0f, 400.0f, 470.0f};
    Entity e;
    e.x = lanes[rand() % 3];
    e.y = 680.0f;
    e.speed = 1.2f;
    e.size = 22.0f;
    e.kind = 3;
    e.active = true;
    nitroItems.push_back(e);
}

static void spawnFuelItem()
{
    float lanes[] = {330.0f, 400.0f, 470.0f};
    Entity e;
    e.x = lanes[rand() % 3];
    e.y = 700.0f;
    e.speed = 1.2f;
    e.size = 22.0f;
    e.kind = 4;
    e.active = true;
    fuelItems.push_back(e);
}

static bool overlaps(const Entity &e, float cx, float cy)
{
    return fabs(e.x - cx) < e.size + 24.0f &&
           fabs(e.y - cy) < e.size + 30.0f;
}

static void resetGame()
{
    carX = 400.0f;
    carY = 100.0f;
    carSpeed = regularSpeed;
    distanceTravelled = 0.0f;
    worldProgress = 0.0f;
    boatOffset = 0.0f;
    turbineAngle = 0.0f;
    score = 0;
    bonusScore = 0;
    lives = 3;
    gameOver = false;
    paused = false;
    spacePressed = false;
    nightKeyPressed = false;
    leftPressed = rightPressed = upPressed = downPressed = false;
    invulnerableFrames = 0;
    nitroFrames = 0;
    fuel = maxFuel;
    outOfFuel = false;
    obstacleTravel = lifeTravel = nitroTravel = fuelTravel = 0.0f;
    obstacles.clear();
    livesItems.clear();
    nitroItems.clear();
    fuelItems.clear();
}

static void drawUI()
{
    glColor3f(0.10f, 0.12f, 0.18f);
    drawQuad(0.0f, 548.0f, 800.0f, 600.0f);
    glColor3f(0.25f, 0.29f, 0.38f);
    drawQuad(0.0f, 548.0f, 800.0f, 552.0f);

    const float white[] = {1.0f, 1.0f, 1.0f};
    const float yellow[] = {1.0f, 0.82f, 0.20f};
    const float red[] = {1.0f, 0.30f, 0.26f};
    drawTextf(20.0f, 568.0f, GLUT_BITMAP_8_BY_13, white,
              "SCORE: %d", score);
    drawTextf(170.0f, 568.0f, GLUT_BITMAP_8_BY_13, white,
              "DISTANCE: %.0f m", distanceTravelled);
    drawTextf(350.0f, 568.0f, GLUT_BITMAP_8_BY_13, white,
              "SPEED: %.0f km/h", carSpeed * 15.0f);
    if (nitroFrames > 0) {
        const float cyan[] = {0.35f, 0.88f, 1.0f};
        drawTextf(350.0f, 553.0f, GLUT_BITMAP_8_BY_13, cyan,
                  "NITRO: %.1f s", nitroFrames / 60.0f);
    }

    drawText(20.0f, 553.0f, GLUT_BITMAP_8_BY_13, "FUEL", white);
    const float fuelFraction = fuel / maxFuel;
    glColor3f(0.04f, 0.05f, 0.09f);
    drawQuad(62.0f, 552.0f, 170.0f, 564.0f);
    if (fuelFraction > 0.5f)
        glColor3f(0.25f, 0.80f, 0.30f);
    else if (fuelFraction > 0.25f)
        glColor3f(0.95f, 0.78f, 0.20f);
    else
        glColor3f(0.90f, 0.15f, 0.15f);
    drawQuad(64.0f, 554.0f, 64.0f + 104.0f * fuelFraction, 562.0f);
    if (fuelFraction <= 0.25f && !gameOver)
        drawText(180.0f, 553.0f, GLUT_BITMAP_8_BY_13, "LOW FUEL", red);

    glColor3f(0.90f, 0.16f, 0.20f);
    for (int i = 0; i < lives && i < 5; ++i)
        drawHeart(510.0f + i * 18.0f, 563.0f, 20.0f);

    drawText(610.0f, 568.0f, GLUT_BITMAP_8_BY_13,
             "ARROWS: move", yellow);
    drawText(610.0f, 553.0f, GLUT_BITMAP_8_BY_13,
             "N: day/night", yellow);
    drawText(610.0f, 538.0f, GLUT_BITMAP_8_BY_13,
             "SPACE: pause/resume", yellow);
}

static void drawPaused()
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.03f, 0.05f, 0.10f, 0.82f);
    drawQuad(220.0f, 210.0f, 580.0f, 390.0f);
    glDisable(GL_BLEND);

    const float white[] = {1.0f, 1.0f, 1.0f};
    const float yellow[] = {1.0f, 0.82f, 0.20f};
    drawText(350.0f, 340.0f, GLUT_BITMAP_TIMES_ROMAN_24, "PAUSED", white);
    drawText(290.0f, 285.0f, GLUT_BITMAP_HELVETICA_18, "Press SPACE to resume", yellow);
}

static void drawGameOver()
{
    glColor4f(0.08f, 0.10f, 0.16f, 0.92f);
    drawQuad(220.0f, 170.0f, 580.0f, 430.0f);
    const float white[] = {1.0f, 1.0f, 1.0f};
    const float yellow[] = {1.0f, 0.82f, 0.20f};
    const float red[] = {1.0f, 0.30f, 0.26f};
    drawText(330.0f, 380.0f, GLUT_BITMAP_TIMES_ROMAN_24,
             "GAME OVER", white);
    drawTextf(300.0f, 330.0f, GLUT_BITMAP_HELVETICA_18, yellow,
              "Final score: %d", score);
    drawTextf(300.0f, 300.0f, GLUT_BITMAP_HELVETICA_18, yellow,
              "Distance: %.0f m", distanceTravelled);
    if (outOfFuel)
        drawText(300.0f, 265.0f, GLUT_BITMAP_HELVETICA_18,
                 "Reason: out of fuel", red);
    else
        drawText(300.0f, 265.0f, GLUT_BITMAP_HELVETICA_18,
                 "Reason: no lives left", red);
    drawText(285.0f, 225.0f, GLUT_BITMAP_HELVETICA_18,
             "Press R to restart or ESC to exit", white);
}

static void display()
{
    drawRoad();

    for (size_t i = 0; i < obstacles.size(); ++i)
        if (obstacles[i].active)
            drawObstacle(obstacles[i]);

    for (size_t i = 0; i < livesItems.size(); ++i)
        if (livesItems[i].active) {
            glColor3f(0.95f, 0.13f, 0.20f);
            drawHeart(livesItems[i].x, livesItems[i].y - 8.0f, 38.0f);
        }

    for (size_t i = 0; i < nitroItems.size(); ++i)
        if (nitroItems[i].active)
            drawNitroItem(nitroItems[i]);

    for (size_t i = 0; i < fuelItems.size(); ++i)
        if (fuelItems[i].active)
            drawFuelItem(fuelItems[i]);

    if (!gameOver)
        drawPlayerCar();

    drawRain();
    drawUI();
    if (paused)
        drawPaused();
    else if (gameOver)
        drawGameOver();

    glutSwapBuffers();
}

static void update(int)
{
    if (!paused) {
        turbineAngle += 2.0f;
        if (turbineAngle >= 360.0f) turbineAngle -= 360.0f;

        if (rainFrames > 0) {
            rainFrames--;
            rainOffset += 8.0f;
            if (rainOffset >= 55.0f) rainOffset -= 55.0f;
        } else if (rand() % 2200 == 0) {
            rainFrames = 480;
        }
    }

    if (!gameOver && !paused) {
        if (upPressed) {
            carSpeed = 9.0f;
            carY += 2.5f;
        } else if (downPressed) {
            carSpeed = 3.0f;
            carY -= 2.5f;
        } else {
            carSpeed = regularSpeed;
        }
        if (nitroFrames > 0) {
            if (!downPressed) carSpeed += 3.0f;
            nitroFrames--;
        }

        if (carY < 100.0f) carY = 100.0f;
        if (carY > 500.0f) carY = 500.0f;

        if (leftPressed) carX -= 4.72f;
        if (rightPressed) carX += 4.72f;
        if (carX < 300.0f) carX = 300.0f;
        if (carX > 500.0f) carX = 500.0f;

        float progress = carSpeed * 0.45f;
        worldProgress += progress;
        boatOffset += 1.5f;
        if (boatOffset >= 2.0f * PI / 0.012f) boatOffset -= 2.0f * PI / 0.012f;

        // 16 ms timer; displayed speed is km/h, distance is metres.
        distanceTravelled += carSpeed * 15.0f * 0.016f / 3.6f;
        score = static_cast<int>(distanceTravelled) + bonusScore;

        for (size_t i = 0; i < obstacles.size(); ++i) {
            if (!obstacles[i].active) continue;
            obstacles[i].y -= progress * obstacles[i].speed;
            if (obstacles[i].y < -50.0f)
                obstacles[i].active = false;
            if (invulnerableFrames == 0 && overlaps(obstacles[i], carX, carY)) {
                obstacles[i].active = false;
                lives--;
                invulnerableFrames = 90;
                if (lives <= 0) {
                    lives = 0;
                    gameOver = true;
                }
            }
        }

        for (size_t i = 0; i < livesItems.size(); ++i) {
            if (!livesItems[i].active) continue;
            livesItems[i].y -= progress * livesItems[i].speed;
            if (livesItems[i].y < -40.0f)
                livesItems[i].active = false;
            if (!gameOver && overlaps(livesItems[i], carX, carY)) {
                livesItems[i].active = false;
                if (lives < 5) lives++;
                bonusScore += 250;
                score += 250;
            }
        }

        for (size_t i = 0; i < nitroItems.size(); ++i) {
            if (!nitroItems[i].active) continue;
            nitroItems[i].y -= progress * nitroItems[i].speed;
            if (nitroItems[i].y < -40.0f)
                nitroItems[i].active = false;
            if (!gameOver && overlaps(nitroItems[i], carX, carY)) {
                nitroItems[i].active = false;
                nitroFrames = 360;
            }
        }

        for (size_t i = 0; i < fuelItems.size(); ++i) {
            if (!fuelItems[i].active) continue;
            fuelItems[i].y -= progress * fuelItems[i].speed;
            if (fuelItems[i].y < -40.0f)
                fuelItems[i].active = false;
            if (!gameOver && overlaps(fuelItems[i], carX, carY)) {
                fuelItems[i].active = false;
                fuel += fuelRefill;
                if (fuel > maxFuel) fuel = maxFuel;
                bonusScore += 50;
                score += 50;
            }
        }

        if (!gameOver) {
            float drain = baseFuelDrain;
            if (upPressed) drain *= 1.5f;
            else if (downPressed) drain *= 0.6f;
            if (nitroFrames > 0) drain *= 1.8f;
            fuel -= drain;
            if (fuel <= 0.0f) {
                fuel = 0.0f;
                outOfFuel = true;
                gameOver = true;
            }
        }

        if (invulnerableFrames > 0) invulnerableFrames--;

        // Reclaim expired objects rather than keeping every object ever spawned.
        for (size_t i = 0; i < obstacles.size(); ) {
            if (!obstacles[i].active) obstacles.erase(obstacles.begin() + i);
            else ++i;
        }
        for (size_t i = 0; i < livesItems.size(); ) {
            if (!livesItems[i].active) livesItems.erase(livesItems.begin() + i);
            else ++i;
        }
        for (size_t i = 0; i < nitroItems.size(); ) {
            if (!nitroItems[i].active) nitroItems.erase(nitroItems.begin() + i);
            else ++i;
        }
        for (size_t i = 0; i < fuelItems.size(); ) {
            if (!fuelItems[i].active) fuelItems.erase(fuelItems.begin() + i);
            else ++i;
        }
        obstacleTravel += progress;
        lifeTravel += progress;
        nitroTravel += progress;
        fuelTravel += progress;
        if (obstacleTravel >= 400.0f) {
            spawnObstacle();
            obstacleTravel = 0.0f;
        }
        if (lifeTravel >= 1500.0f) {
            spawnLifeItem();
            lifeTravel = 0.0f;
        }
        if (nitroTravel >= 1800.0f) {
            spawnNitroItem();
            nitroTravel = 0.0f;
        }
        if (fuelTravel >= 2600.0f) {
            spawnFuelItem();
            fuelTravel = 0.0f;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

static void keyboardDown(unsigned char key, int, int)
{
    if (key == ' ') {
        if (!spacePressed) {
            spacePressed = true;
            if (!gameOver) {
                paused = !paused;
                leftPressed = rightPressed = upPressed = downPressed = false;
            }
        }
        return;
    }
    if (key == 'n' || key == 'N') {
        if (!nightKeyPressed) {
            nightKeyPressed = true;
            nightMode = !nightMode;
        }
    }
    if ((key == 'r' || key == 'R') && gameOver)
        resetGame();
    if (key == 27)
        exit(0);
}

static void keyboardUp(unsigned char key, int, int)
{
    if (key == ' ') spacePressed = false;
    if (key == 'n' || key == 'N') nightKeyPressed = false;
}

static void specialDown(int key, int, int)
{
    if (key == GLUT_KEY_LEFT) leftPressed = true;
    if (key == GLUT_KEY_RIGHT) rightPressed = true;
    if (key == GLUT_KEY_UP) upPressed = true;
    if (key == GLUT_KEY_DOWN) downPressed = true;
}

static void specialUp(int key, int, int)
{
    if (key == GLUT_KEY_LEFT) leftPressed = false;
    if (key == GLUT_KEY_RIGHT) rightPressed = false;
    if (key == GLUT_KEY_UP) upPressed = false;
    if (key == GLUT_KEY_DOWN) downPressed = false;
}

static void init()
{
    srand(static_cast<unsigned>(time(NULL)));
    glClearColor(0.45f, 0.78f, 0.36f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, WIDTH, 0.0, HEIGHT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Rural Road Racer");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboardDown);
    glutKeyboardUpFunc(keyboardUp);
    glutSpecialFunc(specialDown);
    glutSpecialUpFunc(specialUp);
    glutTimerFunc(16, update, 0);
    glutMainLoop();
    return 0;
}