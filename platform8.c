#include "raylib.h"

// Struct tanımımız
typedef struct {
    Vector2 position;
    float radius;
    Color color;
} GridCell;

typedef struct {
    bool isActive;
    Color color;
    Vector2 offset;
} HexStack;

#define ROWS 6
#define COLS 6

int main(void)
{
    int screenWidth = 1700;
    int screenHeight = 950;

    //  Anti-aliasing (yumuşak kenarlar)
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screenWidth, screenHeight, "Hexa Sort - Platform");

    float gameAreaHeight = screenHeight * 0.65f;
    float padding = 0.15f;

    float usableWidth = screenWidth * (1.0f - padding);
    float usableHeight = gameAreaHeight * (1.0f - padding);

    float hexRadiusX = usableWidth / (COLS * 1.8f);
    float hexRadiusY = usableHeight / (ROWS * 1.5f);
    float hexRadius = (hexRadiusX < hexRadiusY ? hexRadiusX : hexRadiusY);

    //  YENİ spacing (daha yakın hexler)
    float hexSpacingX = hexRadius * 1.65f;
    float hexSpacingY = hexRadius * 1.4f;

    GridCell platform[ROWS][COLS];

    float gridWidth = COLS * hexSpacingX;
    float gridHeight = ROWS * hexSpacingY;

    float startX = (screenWidth - gridWidth) / 2.0f;
    float startY = ((gameAreaHeight - gridHeight) / 2.0f) + (screenHeight * 0.05f);

    // Grid oluşturma
    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {

            float xOffset = x * hexSpacingX;

            if (y % 2 != 0) {
                xOffset += hexSpacingX / 2.0f;
            }

            float yOffset = y * hexSpacingY;

            platform[y][x].position = (Vector2){ startX + xOffset, startY + yOffset };
            platform[y][x].radius = hexRadius;
            platform[y][x].color = (Color){230, 230, 230, 255}; // 🔥 daha modern renk
        }
    }

    // WAIT SLOTS
    GridCell waitSlots[3];

    float waitSlotGap = hexRadius * 3.0f;
    float totalWidth = 3 * waitSlotGap;

    float waitSlotStartX = (screenWidth - totalWidth) / 2.0f;
    float waitSlotY = screenHeight * 0.82f;

    for (int i = 0; i < 3; i++) {
        waitSlots[i].position = (Vector2){
            waitSlotStartX + (i * waitSlotGap),
            waitSlotY
        };
        waitSlots[i].radius = hexRadius * 1.1f;
        waitSlots[i].color = DARKGRAY;
    }

    HexStack activeHexagons[3];
    Color waitColors[3] = { PURPLE, MAGENTA, VIOLET };

    for (int i = 0; i < 3; i++) {
        activeHexagons[i].isActive = true;
        activeHexagons[i].color = waitColors[i];
        activeHexagons[i].offset = (Vector2){ 0, -hexRadius * 0.2f };
    }

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // GRID
        for (int y = 0; y < ROWS; y++) {
            for (int x = 0; x < COLS; x++) {

                //  2.5D shadow
                Vector2 shadowPos = { platform[y][x].position.x, platform[y][x].position.y + 8.0f };
                DrawPoly(shadowPos, 6, platform[y][x].radius, 90, (Color){180,180,180,255});

                //  main hex (soft look)
                DrawPoly(platform[y][x].position, 6, platform[y][x].radius, 90, platform[y][x].color);

                //  daha ince ve soft outline
                DrawPolyLinesEx(
                    platform[y][x].position,
                    6,
                    platform[y][x].radius,
                    90,
                    1.2f,
                    (Color){80,80,80,180}
                );
            }
        }

        // WAIT AREA
        for (int i = 0; i < 3; i++) {

            Vector2 waitShadowPos = { waitSlots[i].position.x, waitSlots[i].position.y + 8.0f };
            DrawPoly(waitShadowPos, 6, waitSlots[i].radius, 90, BLACK);

            DrawPoly(waitSlots[i].position, 6, waitSlots[i].radius, 90, waitSlots[i].color);
            DrawPolyLinesEx(waitSlots[i].position, 6, waitSlots[i].radius, 90, 3.0f, BLACK);

            if (activeHexagons[i].isActive) {

                Vector2 baseHexPos = {
                    waitSlots[i].position.x + activeHexagons[i].offset.x,
                    waitSlots[i].position.y + activeHexagons[i].offset.y
                };

                int stackSize = 3;

                for (int s = 0; s < stackSize; s++) {

                    Vector2 currentLayerPos = { baseHexPos.x, baseHexPos.y - (s * 6.0f) };

                    Color darkColor = {
                        activeHexagons[i].color.r / 2,
                        activeHexagons[i].color.g / 2,
                        activeHexagons[i].color.b / 2,
                        255
                    };

                    Vector2 layerShadowPos = { currentLayerPos.x, currentLayerPos.y + 4.0f };
                    DrawPoly(layerShadowPos, 6, waitSlots[i].radius - 2.0f, 90, darkColor);

                    DrawPoly(currentLayerPos, 6, waitSlots[i].radius - 2.0f, 90, activeHexagons[i].color);

                    DrawPolyLinesEx(
                        currentLayerPos,
                        6,
                        waitSlots[i].radius - 2.0f,
                        90,
                        1.2f,
                        RAYWHITE
                    );
                }
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}