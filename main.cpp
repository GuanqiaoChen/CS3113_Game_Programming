/**
* Author: Guanqiao Chen
* Assignment: Simple 2D Scene
* Date due: 2025-09-27, 11:59pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "CS3113/cs3113.h"
#include <math.h>

enum Direction { LEFT, RIGHT };

// Global Constants
constexpr int   SCREEN_WIDTH  = 3200 / 2,
                SCREEN_HEIGHT = 1600 / 2,
                FPS           = 60,
                SIZE          = 200,
                FRAME_LIMIT   = 100;
constexpr float MAX_AMP       = 150.0f,
                RADIUS        = 300.0f,
                ORBIT_SPEED   = 0.005f,
                leftTop       = 1.5f * 3.14159f,
                leftBottom    = 0.5f * 3.14159f,
                rightTop      = -0.5f * 3.14159f,
                rightBottom   = 0.5f * 3.14159f,
                LIMIT_ANGLE   = 20.0f;

constexpr Vector2 ORIGIN      = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };
constexpr Vector2 BASE_SIZE   = { (float) SIZE, (float) SIZE };

// Images
constexpr char Yae_Miko[] = "assets/Yae_Miko.png";
constexpr char Candace[] = "assets/Candace.png";
constexpr char Kinich[] = "assets/Kinich.png";

// Global Variables
AppStatus gAppStatus     = RUNNING;
float     gScaleFactor   = SIZE,
          gAngle1        = 0.0f,
          gAngle2        = 0.0f,
          gAngle3        = 0.0f,
          gPulseTime     = 0.0f,
          gOrbitLocation2= leftTop,
          gOrbitLocation3= rightTop,
          gPreviousTicks = 0.0f;
Vector2   gPosition1     = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 3 },
          gPosition2     = ORIGIN,
          gPosition3     = ORIGIN;
Vector2   gScale1        = BASE_SIZE,
          gScale2        = BASE_SIZE,
          gScale3        = BASE_SIZE;
Direction gDirection2 = LEFT; 
Direction gDirection3 = RIGHT; 
Direction gDirRotate = RIGHT; 

Texture2D gTexture1;
Texture2D gTexture2;
Texture2D gTexture3;

Color gBackground = { 143, 204, 191, 255 }; 

// Function Declarations
void initialise();
void processInput();
void update();
void render();
void shutdown();

// Function Definitions
void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Textures");

    gTexture1 = LoadTexture(Yae_Miko);
    gTexture2 = LoadTexture(Candace);
    gTexture3 = LoadTexture(Kinich);

    SetTargetFPS(FPS);
}

void processInput() 
{
    if (WindowShouldClose()) gAppStatus = TERMINATED;
}

void update() 
{
    // Calculate the Delta Time
    float ticks = (float) GetTime();          
    float deltaTime = ticks - gPreviousTicks; 
    gPreviousTicks = ticks;                   

    // Yae Mika
    gPulseTime += 1.0f * deltaTime;

    gScale1 = {
        BASE_SIZE.x + MAX_AMP * cosf(gPulseTime),
        BASE_SIZE.y + MAX_AMP * cosf(gPulseTime)
    };

    gAngle1 += 1.0f;

    // Candace
    gOrbitLocation2 += (gDirection2 == LEFT ? -ORBIT_SPEED : +ORBIT_SPEED);
    
    if (gOrbitLocation2 >= leftTop) gDirection2 = LEFT; 
    if (gOrbitLocation2 <= leftBottom)  gDirection2 = RIGHT;   

    gPosition2.x = ORIGIN.x + RADIUS * cosf(gOrbitLocation2);
    gPosition2.y = ORIGIN.y + RADIUS * sinf(gOrbitLocation2);

    // Kinich
    gOrbitLocation3 += (gDirection3 == LEFT ? -ORBIT_SPEED : +ORBIT_SPEED);

    if (gOrbitLocation3 >= 0.5f * 3.14159f) gDirection3 = LEFT; 
    if (gOrbitLocation3 <= -0.5f * 3.14159f) gDirection3 = RIGHT;

    gPosition3.x = ORIGIN.x + RADIUS * cosf(gOrbitLocation3);
    gPosition3.y = ORIGIN.y + RADIUS * sinf(gOrbitLocation3);

    // Kinich Metronomic rotation
    gAngle3 += (gDirRotate == RIGHT ? +1.0f : -1.0f);

    if      (gAngle3 >  LIMIT_ANGLE) gDirRotate = LEFT;
    else if (gAngle3 < -LIMIT_ANGLE) gDirRotate = RIGHT;

    // Background colour setting
    float bgValue = 0.5f * (sinf(gPulseTime) + 1.0f); 

    unsigned char red   = (unsigned char)(100 + 100 * bgValue);
    unsigned char green = (unsigned char)(200 - 100  * bgValue);
    unsigned char blue  = (unsigned char)(250 - 100 * bgValue);
    
    gBackground = { red, green, blue, 255 };
}

void render()
{
    BeginDrawing();
    ClearBackground(gBackground);

    // Yae Miko
    Rectangle textureArea1 = {
        // top-left corner
        0.0f, 0.0f,

        // bottom-right corner (of texture)
        static_cast<float>(gTexture1.width),
        static_cast<float>(gTexture1.height)
    };

    // Candace
    Rectangle textureArea2 = {
        // top-left corner
        0.0f, 0.0f,

        // bottom-right corner (of texture)
        static_cast<float>(gTexture2.width),
        static_cast<float>(gTexture2.height)
    };

    // Kinich
    Rectangle textureArea3 = {
        // top-left corner
        0.0f, 0.0f,

        // bottom-right corner (of texture)
        static_cast<float>(gTexture3.width),
        static_cast<float>(gTexture3.height)
    };
    

    // Destination rectangle – centred on gPosition
    // Yae Miko
    Rectangle destinationArea1 = {
        gPosition1.x,
        gPosition1.y,
        static_cast<float>(gScale1.x),
        static_cast<float>(gScale1.y)
    };

    // Candace
    Rectangle destinationArea2 = {
        gPosition2.x,
        gPosition2.y,
        static_cast<float>(gScale2.x),
        static_cast<float>(gScale2.y)
    };

    // Kinich
    Rectangle destinationArea3 = {
        gPosition3.x,
        gPosition3.y,
        static_cast<float>(gScale3.x),
        static_cast<float>(gScale3.y)
    };

    // Origin inside the source texture (centre of the texture)
    // Yae Miko
    Vector2 objectOrigin1 = {
        static_cast<float>(gScale1.x) / 2.0f,
        static_cast<float>(gScale1.y) / 2.0f
    };

    // Candace
    Vector2 objectOrigin2 = {
        static_cast<float>(gScale2.x) / 2.0f,
        static_cast<float>(gScale2.y) / 2.0f
    };

    // Kinich
    Vector2 objectOrigin3 = {
        static_cast<float>(gScale3.x) / 2.0f,
        static_cast<float>(gScale3.y) / 2.0f
    };

    // Render the texture on screen
    // Yae Miko
    DrawTexturePro(
        gTexture1, 
        textureArea1, 
        destinationArea1, 
        objectOrigin1, 
        gAngle1, 
        WHITE
    );

    // Candace
    DrawTexturePro(
        gTexture2, 
        textureArea2, 
        destinationArea2, 
        objectOrigin2, 
        gAngle2, 
        WHITE
    );

    // Kinich
    DrawTexturePro(
        gTexture3, 
        textureArea3, 
        destinationArea3, 
        objectOrigin3, 
        gAngle3, 
        WHITE
    );

    EndDrawing();
}

void shutdown() { CloseWindow(); }

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        render();
    }

    shutdown();

    return 0;
}
