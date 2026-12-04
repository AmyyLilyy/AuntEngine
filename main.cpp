/*******************************************************************************************
*
*   raylib [core] example - Basic window (adapted for HTML5 platform)
*
*   This example is prepared to compile for PLATFORM_WEB and PLATFORM_DESKTOP
*   As you will notice, code structure is slightly different to the other examples...
*   To compile it for PLATFORM_WEB just uncomment #define PLATFORM_WEB at beginning
*
*   This example has been created using raylib 1.3 (www.raylib.com)
*   raylib is licensed under an unmodified zlib/libpng license (View raylib.h for details)
*
*   Copyright (c) 2015 Ramon Santamaria (@raysan5)
*
********************************************************************************************/

#include "AuntEngine.h"
#include "AuntPalette.h"
#include "GameObject.h"
#include "SpacialComponent.h"
#include "TextureComponent.h"
#include "box2d/box2d.h"
#include "box2d/id.h"
#include "box2d/types.h"
#include "raylib.h"

#include "GameManager.h"

#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>
#endif

#define GAME_WIDTH (426)
#define GAME_HEIGHT (240)
// Retro games typically never accounted for different frame rates, unadd this if you want
#define CONST_FRAMERATE (60)
#define B2D_SUBSTEPS (4)

//----------------------------------------------------------------------------------
// Global Variables Definition
//----------------------------------------------------------------------------------
RenderTexture2D gameTexture;
Camera2D camera;
Shader paletteShader;
// If you don't want to use box2D either simply do not create objects and tie them to box2D or omit box2D from your project completely
const float b2TimeStep = 1.0f/CONST_FRAMERATE;
b2WorldDef world;
b2WorldId worldID;

//----------------------------------------------------------------------------------
// Module Functions Declaration
//----------------------------------------------------------------------------------
void UpdateDrawFrame(void);     // Update and Draw one frame

//----------------------------------------------------------------------------------
// Program main entry point
//----------------------------------------------------------------------------------
int main()
{
    // Initialization
    //--------------------------------------------------------------------------------------
    InitWindow(GAME_WIDTH, GAME_HEIGHT, "Aunt Engine Game");
    ToggleFullscreen();

    camera = (Camera2D){};
    camera.offset = (Vector2){0, 0};
    camera.rotation = 0.0f;
    camera.target = (Vector2){0, 0};
    camera.zoom = 1.0f;

    gameTexture = LoadRenderTexture(GAME_WIDTH, GAME_HEIGHT);

    paletteShader = AuntEngine::LoadFragmentShader("apply-palette.frag");

    world = b2DefaultWorldDef();
    // Earth's gravitational constant, change it if you'd like
    world.gravity = (b2Vec2){0.0f, -9.8f};
    worldID = b2CreateWorld(&world);

    AuntPalette::SetPaletteArrayLocation(GetShaderLocation(paletteShader, "palette"));

    GameObject testObj = GameObject();
    SpacialComponent spacial = SpacialComponent(testObj, Vector2{10,10}, 0.0f, Vector2{16,16});
    testObj.GiveComponent(spacial);
    TextureComponent textureComponent = TextureComponent(testObj, "testtexture.png", false);
    testObj.GiveComponent(textureComponent);

    GameManager::AddObject(testObj);

#if defined(PLATFORM_WEB)
    emscripten_set_main_loop(UpdateDrawFrame, 0, 1);
#else
    SetTargetFPS(CONST_FRAMERATE);   // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        UpdateDrawFrame();
    }
#endif

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    UnloadRenderTexture(gameTexture);
    UnloadShader(paletteShader);
    //--------------------------------------------------------------------------------------

    return 0;
}

//----------------------------------------------------------------------------------
// Module Functions Definition
//----------------------------------------------------------------------------------
void UpdateDrawFrame(void)
{
    // Update
    //----------------------------------------------------------------------------------
    // TODO: Update your variables here
    //----------------------------------------------------------------------------------
    b2World_Step(worldID, b2TimeStep, B2D_SUBSTEPS);
    GameManager::Update();
    palette &shaderPalette = AuntPalette::GetPaletteColors();
    SetShaderValueV(paletteShader, AuntPalette::GetPaletteArrayLocation(), shaderPalette, SHADER_UNIFORM_IVEC3, MAIN_COLORS*SHADES);

    // Draw
    //----------------------------------------------------------------------------------
    BeginTextureMode(gameTexture);
        // TODO: Rendering logic and palette shader
        ClearBackground((Color){16,16,16});
        BeginMode2D(camera);
            GameManager::Draw();
        EndMode2D();
    EndTextureMode();
    BeginDrawing();
        ClearBackground(WHITE);
        BeginShaderMode(paletteShader);
            DrawTexturePro(gameTexture.texture, (Rectangle){0,0,GAME_WIDTH,-GAME_HEIGHT}, (Rectangle){0,0,(float)GetRenderWidth(),(float)GetRenderHeight()}, (Vector2){0,0}, 0.0f, WHITE);
        EndShaderMode();
    EndDrawing();
    //----------------------------------------------------------------------------------
}
