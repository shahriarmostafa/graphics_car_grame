#include <windows.h> // NEW: Available in the usable repository for Windows builds.
#include <GL/glut.h>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>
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

static float roadOffset = 0.0f;
static float sceneryOffset = 0.0f;
static float boatOffset = 0.0f;
static float worldProgress = 0.0f;
static float carX = 400.0f;
static float carSpeed = 0.0f;
static float distanceTravelled = 0.0f;
static int score = 0;
static int lives = 3;
static bool gameOver = false;
static bool leftPressed = false;
static bool rightPressed = false;
static bool accelerating = false;
static bool braking = false;
static int invulnerableFrames = 0;
static std::vector<Entity> obstacles;
static std::vector<Entity> livesItems;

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
    glScalef(size, size, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, -0.35f);
    glVertex2f(-0.45f, 0.05f);
    glVertex2f(-0.30f, 0.40f);
    glVertex2f(0.0f, 0.22f);
    glVertex2f(0.30f, 0.40f);
    glVertex2f(0.45f, 0.05f);
    glEnd();
    glPopMatrix();
}

static void drawHouse(float x, float y, float scale)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);
    glColor3f(0.82f, 0.65f, 0.38f);
    drawQuad(-34.0f, 0.0f, 34.0f, 50.0f);
    glColor3f(0.62f, 0.19f, 0.16f);
    drawTriangle(-42.0f, 50.0f, 42.0f, 50.0f, 0.0f, 86.0f);
    glColor3f(0.31f, 0.16f, 0.10f);
    drawQuad(-8.0f, 0.0f, 8.0f, 28.0f);
    glColor3f(0.45f, 0.82f, 1.0f);
    drawQuad(-26.0f, 30.0f, -12.0f, 44.0f);
    drawQuad(12.0f, 30.0f, 26.0f, 44.0f);
    glPopMatrix();
}

static void drawCityBuilding(float x, float y, float width, float height,
                             float red, float green, float blue, int style)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);

    // NEW CODE: Facade colors, side faces, window grids, balconies and roof
    // details create several recognizable town-building silhouettes.
    glColor3f(red * 0.72f, green * 0.72f, blue * 0.72f);
    drawQuad(-width * 0.5f, 0.0f, -width * 0.5f + 12.0f, height);
    glColor3f(red, green, blue);
    drawQuad(-width * 0.5f + 12.0f, 0.0f, width * 0.5f, height);

    if (style == 0) {
        glColor3f(0.55f, 0.18f, 0.13f);
        drawQuad(-width * 0.5f + 7.0f, height, width * 0.5f, height + 12.0f);
    } else if (style == 1) {
        glColor3f(0.78f, 0.68f, 0.46f);
        drawQuad(-width * 0.5f + 12.0f, height, width * 0.5f, height + 7.0f);
        glColor3f(0.40f, 0.35f, 0.30f);
        drawQuad(-5.0f, height + 7.0f, 5.0f, height + 20.0f);
    } else {
        glColor3f(0.34f, 0.38f, 0.48f);
        drawQuad(-width * 0.5f + 12.0f, height, width * 0.5f, height + 9.0f);
        glColor3f(0.72f, 0.30f, 0.12f);
        drawQuad(-width * 0.5f + 12.0f, height * 0.28f,
                 width * 0.5f, height * 0.40f);
    }

    int rows = static_cast<int>(height / 28.0f);
    int columns = static_cast<int>(width / 22.0f);
    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            float wx = -width * 0.5f + 18.0f + column * 22.0f;
            float wy = 14.0f + row * 28.0f;
            glColor3f(0.17f, 0.27f, 0.34f);
            drawQuad(wx - 1.0f, wy - 1.0f, wx + 12.0f, wy + 15.0f);
            glColor3f(0.94f, 0.79f, 0.43f);
            drawQuad(wx, wy, wx + 10.0f, wy + 13.0f);
            if (style == 1) {
                glColor3f(red * 0.70f, green * 0.70f, blue * 0.70f);
                drawQuad(wx - 3.0f, wy - 3.0f, wx + 13.0f, wy);
            }
        }
    }
    glPopMatrix();
}

static void drawBridge(float phase)
{
    // The river is behind the road; the roadway itself stays unobstructed.
    glColor3f(0.10f, 0.47f, 0.70f);
    drawQuad(0.0f, 285.0f, 800.0f, 455.0f);
    glColor3f(0.16f, 0.59f, 0.77f);
    for (float y = 295.0f; y < 455.0f; y += 24.0f) {
        float shift = fmod(phase * 2.0f + y, 95.0f);
        drawQuad(18.0f + shift, y, 65.0f + shift, y + 3.0f);
        drawQuad(480.0f + shift, y + 9.0f, 535.0f + shift, y + 12.0f);
    }

    glColor3f(0.32f, 0.33f, 0.35f);
    drawQuad(270.0f, 285.0f, 530.0f, 455.0f);
    glColor3f(0.96f, 0.79f, 0.20f);
    for (float y = 285.0f + fmod(phase, 110.0f); y < 455.0f; y += 110.0f)
        drawQuad(396.0f, y, 404.0f, y + 55.0f);

    // Stone abutments and metal side rails frame the crossing.
    glColor3f(0.47f, 0.43f, 0.37f);
    drawQuad(248.0f, 285.0f, 270.0f, 455.0f);
    drawQuad(530.0f, 285.0f, 552.0f, 455.0f);
    glColor3f(0.78f, 0.72f, 0.59f);
    drawQuad(258.0f, 285.0f, 263.0f, 455.0f);
    drawQuad(537.0f, 285.0f, 542.0f, 455.0f);

    glColor3f(0.86f, 0.82f, 0.72f);
    for (float y = 295.0f + fmod(phase, 36.0f); y < 455.0f; y += 36.0f) {
        drawQuad(253.0f, y, 267.0f, y + 5.0f);
        drawQuad(533.0f, y, 547.0f, y + 5.0f);
    }

    glColor3f(0.91f, 0.91f, 0.86f);
    drawQuad(270.0f, 285.0f, 278.0f, 455.0f);
    drawQuad(522.0f, 285.0f, 530.0f, 455.0f);

    glPushMatrix();
    glTranslatef(155.0f + boatOffset, 365.0f, 0.0f);
    glColor3f(0.40f, 0.20f, 0.10f);
    drawTriangle(-40.0f, 0.0f, 42.0f, 0.0f, 27.0f, -17.0f);
    glColor3f(0.55f, 0.27f, 0.10f);
    drawQuad(-32.0f, -4.0f, 32.0f, 8.0f);
    glColor3f(0.94f, 0.91f, 0.76f);
    drawTriangle(-3.0f, 8.0f, -3.0f, 47.0f, 29.0f, 15.0f);
    glColor3f(0.34f, 0.22f, 0.13f);
    glBegin(GL_LINES);
    glVertex2f(-3.0f, 8.0f);
    glVertex2f(-3.0f, 49.0f);
    glEnd();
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

static void drawRoad()
{
    glClearColor(0.45f, 0.78f, 0.36f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // Distant mountains and sky.
    glColor3f(0.72f, 0.88f, 0.95f);
    drawQuad(0.0f, 430.0f, 800.0f, 600.0f);
    drawMountain(105.0f, 420.0f, 150.0f, 135.0f);
    drawMountain(260.0f, 420.0f, 185.0f, 145.0f);
    drawMountain(470.0f, 420.0f, 165.0f, 130.0f);
    drawMountain(685.0f, 420.0f, 190.0f, 155.0f);

    // Scene zones repeat in a clear order: town, village, forest, riverside.
    const int zone = static_cast<int>(worldProgress / 2200.0f) % 4;
    glColor3f(zone == 2 ? 0.25f : 0.36f,
              zone == 2 ? 0.54f : 0.68f,
              zone == 2 ? 0.24f : 0.29f);
    drawQuad(0.0f, 0.0f, 270.0f, 600.0f);
    drawQuad(530.0f, 0.0f, 800.0f, 600.0f);

    // Continuous roadway with a distinct surface in the bridge district.
    glColor3f(0.34f, 0.34f, 0.37f);
    drawQuad(270.0f, 0.0f, 530.0f, 600.0f);
    glColor3f(0.91f, 0.91f, 0.86f);
    drawQuad(270.0f, 0.0f, 278.0f, 600.0f);
    drawQuad(522.0f, 0.0f, 530.0f, 600.0f);

    glColor3f(1.0f, 0.82f, 0.20f);
    for (float y = -80.0f + roadOffset; y < 620.0f; y += 110.0f)
        drawQuad(396.0f, y, 404.0f, y + 55.0f);

    // Far urban skyline appears as a continuous row on the outskirts of town.
    if (zone == 0) {
        glColor3f(0.55f, 0.62f, 0.65f);
        drawQuad(0.0f, 425.0f, 800.0f, 500.0f);
        drawCityBuilding(62.0f, 415.0f, 90.0f, 138.0f, 0.73f, 0.69f, 0.58f, 0);
        drawCityBuilding(160.0f, 405.0f, 86.0f, 175.0f, 0.70f, 0.76f, 0.78f, 2);
        drawCityBuilding(640.0f, 410.0f, 94.0f, 160.0f, 0.79f, 0.65f, 0.48f, 1);
        drawCityBuilding(746.0f, 400.0f, 88.0f, 190.0f, 0.68f, 0.73f, 0.76f, 2);

        for (float y = -180.0f + sceneryOffset; y < 620.0f; y += 240.0f) {
            drawCityBuilding(75.0f, y, 100.0f, 145.0f, 0.77f, 0.69f, 0.53f, 0);
            drawCityBuilding(170.0f, y + 70.0f, 80.0f, 116.0f, 0.76f, 0.78f, 0.70f, 1);
            drawCityBuilding(625.0f, y + 20.0f, 96.0f, 157.0f, 0.69f, 0.76f, 0.79f, 2);
            drawCityBuilding(730.0f, y + 95.0f, 86.0f, 126.0f, 0.79f, 0.62f, 0.48f, 0);
        }
    } else if (zone == 1) {
        for (float y = -100.0f + sceneryOffset; y < 650.0f; y += 170.0f) {
            drawHouse(205.0f, y, 0.72f);
            drawHouse(595.0f, y + 55.0f, 0.68f);
            drawTree(105.0f, y + 25.0f, 0.75f);
            drawTree(690.0f, y - 15.0f, 0.82f);
            drawTree(735.0f, y + 65.0f, 0.62f);
        }
        glColor3f(0.76f, 0.25f, 0.18f);
        drawQuad(35.0f, 320.0f + sceneryOffset * 0.1f,
                 145.0f, 328.0f + sceneryOffset * 0.1f);
        glColor3f(0.95f, 0.75f, 0.20f);
        drawQuad(45.0f, 328.0f + sceneryOffset * 0.1f,
                 135.0f, 370.0f + sceneryOffset * 0.1f);
    } else if (zone == 2) {
        for (float y = -100.0f + sceneryOffset; y < 650.0f; y += 105.0f) {
            drawTree(72.0f, y, 1.18f);
            drawTree(145.0f, y + 45.0f, 1.0f);
            drawTree(218.0f, y - 18.0f, 0.88f);
            drawTree(575.0f, y + 25.0f, 1.02f);
            drawTree(660.0f, y - 35.0f, 1.18f);
            drawTree(745.0f, y + 50.0f, 0.96f);
        }
    } else {
        drawBridge(worldProgress);
    }

    const float zoneColor[] = {1.0f, 0.95f, 0.76f};
    const char *zoneName = zone == 0 ? "TOWN DISTRICT" :
                           zone == 1 ? "VILLAGE ROAD" :
                           zone == 2 ? "PINE FOREST" : "RIVER BRIDGE";
    drawText(18.0f, 525.0f, GLUT_BITMAP_HELVETICA_12, zoneName, zoneColor);
}

static void drawPlayerCar()
{
    glPushMatrix();
    glTranslatef(carX, 100.0f, 0.0f);

    glColor3f(0.08f, 0.20f, 0.62f);
    drawQuad(-29.0f, -22.0f, 29.0f, 30.0f);
    glColor3f(0.18f, 0.50f, 0.95f);
    drawQuad(-24.0f, 28.0f, 24.0f, 48.0f);
    glColor3f(0.12f, 0.12f, 0.15f);
    drawQuad(-19.0f, 31.0f, 19.0f, 42.0f);
    glColor3f(1.0f, 0.95f, 0.65f);
    drawQuad(-22.0f, -18.0f, -12.0f, -10.0f);
    drawQuad(12.0f, -18.0f, 22.0f, -10.0f);

    glColor3f(0.04f, 0.04f, 0.04f);
    drawCircle(-31.0f, -12.0f, 9.0f);
    drawCircle(31.0f, -12.0f, 9.0f);
    glPopMatrix();
}

static void drawObstacle(const Entity &e)
{
    glPushMatrix();
    glTranslatef(e.x, e.y, 0.0f);
    if (e.kind == 0) {
        glColor3f(0.75f, 0.12f, 0.10f);
        drawQuad(-24.0f, -18.0f, 24.0f, 24.0f);
        glColor3f(0.95f, 0.30f, 0.20f);
        drawQuad(-18.0f, 22.0f, 18.0f, 38.0f);
        glColor3f(0.05f, 0.05f, 0.05f);
        drawCircle(-20.0f, -18.0f, 7.0f);
        drawCircle(20.0f, -18.0f, 7.0f);
    } else {
        glColor3f(0.95f, 0.35f, 0.08f);
        drawQuad(-30.0f, -10.0f, 30.0f, 10.0f);
        glColor3f(0.92f, 0.92f, 0.92f);
        drawQuad(-24.0f, -8.0f, -10.0f, 8.0f);
        drawQuad(10.0f, -8.0f, 24.0f, 8.0f);
    }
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

static bool overlaps(const Entity &e, float cx, float cy)
{
    return fabs(e.x - cx) < e.size + 24.0f &&
           fabs(e.y - cy) < e.size + 30.0f;
}

static void resetGame()
{
    carX = 400.0f;
    carSpeed = 0.0f;
    distanceTravelled = 0.0f;
    worldProgress = 0.0f;
    roadOffset = 0.0f;
    sceneryOffset = 0.0f;
    boatOffset = 0.0f;
    score = 0;
    lives = 3;
    gameOver = false;
    obstacles.clear();
    livesItems.clear();
}

static void drawUI()
{
    glColor3f(0.10f, 0.12f, 0.18f);
    drawQuad(0.0f, 548.0f, 800.0f, 600.0f);
    glColor3f(0.25f, 0.29f, 0.38f);
    drawQuad(0.0f, 548.0f, 800.0f, 552.0f);

    const float white[] = {1.0f, 1.0f, 1.0f};
    const float yellow[] = {1.0f, 0.82f, 0.20f};
    drawTextf(20.0f, 568.0f, GLUT_BITMAP_8_BY_13, white,
              "SCORE: %d", score);
    drawTextf(170.0f, 568.0f, GLUT_BITMAP_8_BY_13, white,
              "DISTANCE: %.0f m", distanceTravelled);
    drawTextf(350.0f, 568.0f, GLUT_BITMAP_8_BY_13, white,
              "SPEED: %.0f km/h", carSpeed * 75.0f);

    glColor3f(0.90f, 0.16f, 0.20f);
    for (int i = 0; i < lives && i < 5; ++i)
        drawHeart(510.0f + i * 24.0f, 565.0f, 10.0f);

    drawText(610.0f, 568.0f, GLUT_BITMAP_8_BY_13,
             "W / UP: accelerate", yellow);
    drawText(610.0f, 553.0f, GLUT_BITMAP_8_BY_13,
             "LEFT/RIGHT: steer", yellow);

    // NEW SYNTAX: Simple meter built from rectangles.
    glColor3f(0.26f, 0.28f, 0.34f);
    drawQuad(690.0f, 574.0f, 790.0f, 586.0f);
    glColor3f(0.20f, 0.78f, 0.36f);
    int meter = static_cast<int>(carSpeed / 8.0f * 100.0f);
    if (meter > 100) meter = 100;
    drawQuad(690.0f, 574.0f, 690.0f + meter, 586.0f);
}

static void drawGameOver()
{
    glColor4f(0.08f, 0.10f, 0.16f, 0.92f);
    drawQuad(220.0f, 170.0f, 580.0f, 430.0f);
    const float white[] = {1.0f, 1.0f, 1.0f};
    const float yellow[] = {1.0f, 0.82f, 0.20f};
    drawText(330.0f, 380.0f, GLUT_BITMAP_TIMES_ROMAN_24,
             "GAME OVER", white);
    drawTextf(300.0f, 330.0f, GLUT_BITMAP_HELVETICA_18, yellow,
              "Final score: %d", score);
    drawTextf(300.0f, 300.0f, GLUT_BITMAP_HELVETICA_18, yellow,
              "Distance: %.0f m", distanceTravelled);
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
            drawHeart(livesItems[i].x, livesItems[i].y, 18.0f);
        }

    if (!gameOver)
        drawPlayerCar();

    drawUI();
    if (gameOver)
        drawGameOver();

    glutSwapBuffers();
}

static void update(int value)
{
    if (!gameOver) {
        if (accelerating)
            carSpeed += 0.12f;
        else
            carSpeed -= 0.035f;
        if (braking)
            carSpeed -= 0.20f;

        if (carSpeed < 0.0f) carSpeed = 0.0f;
        if (carSpeed > 8.0f) carSpeed = 8.0f;

        if (leftPressed) carX -= 4.0f + carSpeed * 0.12f;
        if (rightPressed) carX += 4.0f + carSpeed * 0.12f;
        if (carX < 300.0f) carX = 300.0f;
        if (carX > 500.0f) carX = 500.0f;

        float progress = 1.0f + carSpeed * 0.45f;
        worldProgress += progress;
        roadOffset += progress;
        sceneryOffset += progress;
        boatOffset += 1.5f;
        if (roadOffset >= 110.0f) roadOffset -= 110.0f;
        if (sceneryOffset >= 170.0f) sceneryOffset -= 170.0f;
        if (boatOffset > 800.0f) boatOffset = -220.0f;

        distanceTravelled += carSpeed * 0.018f;
        score += carSpeed > 0.2f ? 1 : 0;

        for (size_t i = 0; i < obstacles.size(); ++i) {
            if (!obstacles[i].active) continue;
            obstacles[i].y -= progress * obstacles[i].speed;
            if (obstacles[i].y < -50.0f)
                obstacles[i].active = false;
            if (invulnerableFrames == 0 && overlaps(obstacles[i], carX, 100.0f)) {
                obstacles[i].active = false;
                lives--;
                invulnerableFrames = 90;
                carSpeed *= 0.35f;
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
            if (overlaps(livesItems[i], carX, 100.0f)) {
                livesItems[i].active = false;
                if (lives < 5) lives++;
                score += 250;
            }
        }

        if (invulnerableFrames > 0) invulnerableFrames--;

        static int obstacleTick = 0;
        static int lifeTick = 0;
        obstacleTick++;
        lifeTick++;
        if (obstacleTick > 85) {
            spawnObstacle();
            obstacleTick = 0;
        }
        if (lifeTick > 420) {
            spawnLifeItem();
            lifeTick = 0;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

static void keyboardDown(unsigned char key, int, int)
{
    if (key == 'w' || key == 'W')
        accelerating = true;
    if (key == 's' || key == 'S')
        braking = true;
    if ((key == 'r' || key == 'R') && gameOver)
        resetGame();
    if (key == 27)
        exit(0);
}

static void keyboardUp(unsigned char key, int, int)
{
    if (key == 'w' || key == 'W')
        accelerating = false;
    if (key == 's' || key == 'S')
        braking = false;
}

static void specialDown(int key, int, int)
{
    if (key == GLUT_KEY_LEFT) leftPressed = true;
    if (key == GLUT_KEY_RIGHT) rightPressed = true;
    if (key == GLUT_KEY_UP) accelerating = true;
    if (key == GLUT_KEY_DOWN) braking = true;
}

static void specialUp(int key, int, int)
{
    if (key == GLUT_KEY_LEFT) leftPressed = false;
    if (key == GLUT_KEY_RIGHT) rightPressed = false;
    if (key == GLUT_KEY_UP) accelerating = false;
    if (key == GLUT_KEY_DOWN) braking = false;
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
