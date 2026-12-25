#include <iostream>

#include "rlImGui.h"
#include "imgui.h"
#include <string>
#include <vector>
#include "raymath.h"

#include "types.hpp"

void DrawVersion(const int W, const int H) {
    std::string game_version = "NeoChess v1.0";
    DrawText(game_version.c_str(), W - (MeasureText(game_version.c_str(), 15)+5), H - 20, 15, RED);
}

void ShowMessageDialog(const char* title, const char* msg) {
    rlImGuiBegin();
        if (ImGui::Begin(title))
        {
            ImGui::Text(msg);
        }
        ImGui::End();
    rlImGuiEnd();
}

std::vector<Town> towns;
void MakeTown(Circle c, std::string name) {
    towns.push_back(Town(c,name));
}
std::vector<Town>* getTowns() {
    return &towns;
}
void SystemPlotTown() {
    std::vector<Town>* list = getTowns();
    for (Town& town : *list) {
        DrawCircleLinesEx(town.sprite.pos, town.sprite.r, 2.0f, RAYWHITE);
    }
}

Player player(
    "Player",
    Circle(Vector2(400,280), 20)
);
Player* getPlayer() {
    return &player;
}
void SystemPlotPlayer() {
    Player player = *getPlayer();
    DrawCircleV(player.sprite.pos, player.sprite.r, RAYWHITE);
}
void SystemMovimentPlayer() {
    Player& player = *getPlayer();
    float dt = GetFrameTime();

    Vector2 target = {0.0f, 0.0f};
    if (IsKeyDown(KEY_A)) target.x -= 1;
    if (IsKeyDown(KEY_D)) target.x += 1;
    if (IsKeyDown(KEY_W)) target.y -= 1;
    if (IsKeyDown(KEY_S)) target.y += 1;

    if (Vector2Length(target) > 0.0f) target = Vector2Normalize(target);

    target.x *= player.SPEED;
    target.y *= player.SPEED;

    const float smooth = 10.0f;
    player.a.x = (target.x - player.vel.x) * smooth;
    player.a.y = (target.y - player.vel.y) * smooth;

    player.vel.x += player.a.x * dt;
    player.vel.y += player.a.y * dt;

    player.sprite.pos.x += player.vel.x * dt;
    player.sprite.pos.y += player.vel.y * dt;
}


// std::vector<Player> humans;
// void MakeHuman(std::string n, Circle c, int vel, Authority auth) {
//     humans.push_back(Player(n,c,vel, auth));
// }
// std::vector<Player>* getHumans() {
//     return &humans;
// }
// void SystemPlotHumans() {
//     std::vector<Player>* list = getHumans();
//     for (Player& human : *list) {
//         DrawCircleV(human.sprite.pos, human.sprite.r, RAYWHITE);
//     }
// }
// void SystemMovimentHumans() {
//     for (Player& player : *getHumans()) {
//         if (player.auth != Authority::MY) continue;
//         if (IsKeyDown(KEY_A)) player.sprite.pos.x -= 1 * SPEED;
//         if (IsKeyDown(KEY_D)) player.sprite.pos.x += 1 * SPEED;
//         if (IsKeyDown(KEY_W)) player.sprite.pos.y -= 1 * SPEED;
//         if (IsKeyDown(KEY_S)) player.sprite.pos.y += 1 * SPEED;
//     }
// }

void SystemImGUICheck() {
    Player player = *getPlayer();
    std::vector<Town> list = *getTowns();
    for (auto& town : list) {
        if (CheckCollisionPointCircle(player.sprite.pos, town.sprite.pos, town.sprite.r)) {
            ShowMessageDialog("Cidade The Moon","Bom dia, jogador! Você está na cidade The Moon!");
        }
    }
}






void InitSystemCursor() {
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
}

void SystemCursor() {
    Vector2 cursor = GetMousePosition();
    DrawCircleV(cursor, 2.0f, RED);
}

void SystemAngularPlayerMoviment() {
    Vector2 center(400, 280);
    Vector2 mouse = GetMousePosition();
    Vector2 vetdir(mouse.x - center.x, mouse.y - center.y);

    float offset = 25.0f;
    float length = 15.0f;
    float thickness = 3.0f;

    Vector2 norm = Vector2Normalize(vetdir);

    Vector2 start = {
        center.x + norm.x * offset,
        center.y + norm.y * offset
    };
    Vector2 end = {
        center.x + norm.x * (offset + length),
        center.y + norm.y * (offset + length)
    };
    DrawLineEx(start, end, thickness, RAYWHITE);
}