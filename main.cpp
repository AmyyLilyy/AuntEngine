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
#include "PhysicsComponent.h"
#include "box2d/box2d.h"
#include "box2d/collision.h"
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
    InitAudioDevice();
    ToggleFullscreen();

    camera = (Camera2D){};
    camera.offset = (Vector2){0, 0};
    camera.rotation = 0.0f;
    camera.target = (Vector2){0, 0};
    camera.zoom = 1.0f;

    gameTexture = LoadRenderTexture(GAME_WIDTH, GAME_HEIGHT);

    paletteShader = AuntEngine::LoadFragmentShader("apply-palette.frag");

    b2SetLengthUnitsPerMeter(PPM);
    world = b2DefaultWorldDef();
    // Earth's gravitational constant, with my magical number multiplying it because why not, change it if you'd like
    world.gravity = (b2Vec2){0.0f, 9.8f*PPM};
    worldID = b2CreateWorld(&world);

    AuntPalette::SetPaletteArrayLocation(GetShaderLocation(paletteShader, "palette"));

    GameObject testObj = GameObject();
    SpacialComponent spacial = SpacialComponent(testObj, Vector2{80,30}, 0.0f, Vector2{16,16});
    testObj.GiveComponent(spacial);
    TextureComponent textureComponent = TextureComponent(testObj, "testtexture.png");
    testObj.GiveComponent(textureComponent);

    b2BodyDef bodyDef = b2DefaultBodyDef();
    bodyDef.type = b2_dynamicBody;
    bodyDef.position = (b2Pos){spacial.GetPosition().x, spacial.GetPosition().y};
    b2BodyId bodyId = b2CreateBody(worldID, &bodyDef);
    PhysicsComponent physics = PhysicsComponent(testObj, bodyId);
    testObj.GiveComponent(physics);
    b2Polygon dynamicBox = b2MakeBox((textureComponent.GetTexture().width * spacial.GetScale().x)/2.0f, (textureComponent.GetTexture().height*spacial.GetScale().y)/2.0f);
    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.density = 1.0f;
    shapeDef.material.friction = 0.3f;
    b2CreatePolygonShape(bodyId, &shapeDef, &dynamicBox);

    GameManager::AddObject(testObj);

    GameObject testObj2 = GameObject();
    SpacialComponent spacial2 = SpacialComponent(testObj2, Vector2{10,215}, 0.0f, Vector2{16,16});
    testObj2.GiveComponent(spacial2);
    TextureComponent textureComponent2 = TextureComponent(testObj2, "testtexture.png");
    testObj2.GiveComponent(textureComponent2);

    b2BodyDef bodyDef2 = b2DefaultBodyDef();
    bodyDef2.type = b2_staticBody;
    bodyDef2.position = (b2Pos){spacial2.GetPosition().x, spacial2.GetPosition().y};
    b2BodyId bodyId2 = b2CreateBody(worldID, &bodyDef2);
    PhysicsComponent physics2 = PhysicsComponent(testObj2, bodyId2);
    testObj2.GiveComponent(physics2);
    b2Polygon dynamicBox2 = b2MakeBox((textureComponent2.GetTexture().width * spacial2.GetScale().x)/2.0f, (textureComponent2.GetTexture().height*spacial2.GetScale().y)/2.0f);
    b2ShapeDef shapeDef2 = b2DefaultShapeDef();
    b2CreatePolygonShape(bodyId2, &shapeDef2, &dynamicBox2);

    GameManager::AddObject(testObj2);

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
    CloseAudioDevice();
    CloseWindow();        // Close window and OpenGL context
    UnloadRenderTexture(gameTexture);
    UnloadShader(paletteShader);
    b2DestroyWorld(worldID);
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
