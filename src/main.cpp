#include <iostream>
#include <string>
#include "raylib.h"
#include <vector>

#include "imgui.h"
#include "rlImGui.h"

#include <ecs.hpp/ecs.hpp>

#include "functions.hpp"
#include "types.hpp"

const Color MARROM_DESERTO = { 184, 158, 146, 255 };

int main(int argc, char **argv) {
    const int W = 800;
    const int H = W - W*0.3;

    InitWindow(W, H, "NeoChess 1.0");
    rlImGuiSetup(true);
    InitSystemCursor(); // <<< precisa ficar abaixo de "rlImGuiSetup(true);" que reativa o cursor;
    HideCursor();
    SetTargetFPS(60);

    Camera2D camera = { 0 };
    camera.offset = { W / 2.0f, H / 2.0f };
    camera.zoom = 1.0f;

    MakeTown(
        Circle(Vector2(400, 280), 25),
        "The Moon"
    );
    // MakeHuman(
    //     "Player",
    //     Circle(Vector2(400,280), 20),
    //     5,
    //     Authority::MY
    // );


    while (!WindowShouldClose()) {
        // Systems
        SystemMovimentPlayer();
        camera.target = getPlayer()->sprite.pos;
        
        BeginDrawing();
        BeginMode2D(camera);
            ClearBackground(MARROM_DESERTO);

            SystemPlotTown();
            SystemPlotPlayer();
        EndMode2D();


        DrawVersion(W,H);
        SystemImGUICheck();
        SystemAngularPlayerMoviment();
        SystemCursor();
        // ShowMessageDialog("Bom dia", "Teste de tela!");
        
        EndDrawing();
    }

    rlImGuiShutdown();
    CloseWindow();
    return 0;
}
