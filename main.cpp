#include "raylib.h"
#include "render.h"
#include "code.h"
#include "func.h"
#include "menu.h"

Vector2 k = {600, 335};
Vector2 p = {600, 335};
Vector2 di = {600, 335};

bool bloq = false;

int dire = 1;

int vida = 8;
int stade = 0;
int speed = 10;
int modo = 0;
int frame = 60;

const int VIRTUAL_WIDTH = 1200;
const int VIRTUAL_HEIGHT = 670;

void foc(int a){
    switch(a){
        case 1:
            if(p.x < k.x + 80)
                p.x += speed;
            break;

        case 2:
            if(p.x > k.x - 20)
                p.x -= speed;
            break;

        case 3:
            if(p.y > k.y - 20)
                p.y -= speed;
            break;

        case 4:
            if(p.y < k.y + 80)
                p.y += speed;
            break;
    }
}

void bloqued(){
    if(bloq){

        if(di.x > k.x)
            k.x += speed * 2;

        if(di.x < k.x)
            k.x -= speed * 2;

        if(di.y > k.y)
            k.y += speed * 2;

        if(di.y < k.y)
            k.y -= speed * 2;

        if(dis(static_cast<int>(di.x),
               static_cast<int>(di.y), k.x, k.y) < 30){
            bloq = false;
        }

        p = {k.x, k.y};

    } else {
        di.x = k.x;
        di.y = k.y;
    }
}

void cod(){
    switch(stade){

        case 1:
            k = {0, 400};
            p = {0, 400};
            vida -= 5;
            stade = 0;
            bloq = false;
            break;

        case 2:
            if(!bloq){
                bloq = true;

                if(random(0, 100) < 50){
                    if(random(0, 100) < 50)
                        di.x -= random(100, 300);
                    else
                        di.y -= random(100, 300);
                } else {
                    if(random(0, 100) < 50)
                        di.x += random(100, 300);
                    else
                        di.y += random(100, 300);
                }

                vida -= 1;
                stade = 0;
            }
            break;

        case 3:
            if(vida < 18)
                vida += 3;
            else
                vida = 20;

            stade = 0;
            break;
    }
}

int main(){

    Vector2 ms;

    k.y = 2.5;

    Rectangle sprite[3][3] = {
        {
            {6, 5, 37 * k.y - 4, 40 * k.y},
            {39 * k.y, 5, 37 * k.y - 7, 40 * k.y},
            {73 * k.y, 5, 37 * k.y - 4, 40 * k.y}
        },
        {
            {6, 43 * k.y, 37 * k.y - 4, 40 * k.y},
            {39 * k.y, 43 * k.y, 37 * k.y - 7, 40 * k.y},
            {73 * k.y, 43 * k.y, 37 * k.y - 4, 40 * k.y}
        },
        {
            {6, 81 * k.y, 37 * k.y - 4, 40 * k.y},
            {39 * k.y, 81 * k.y, 37 * k.y - 7, 40 * k.y},
            {73 * k.y, 81 * k.y, 37 * k.y - 4, 40 * k.y}
        }
    };

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);

    InitWindow(1200, 670, "kimu lost tinkpad");

    SetWindowMinSize(600, 335);

    // RESOLUCION VIRTUAL
    RenderTexture2D virtualScreen =
        LoadRenderTexture(VIRTUAL_WIDTH, VIRTUAL_HEIGHT);

    SetTextureFilter(virtualScreen.texture, TEXTURE_FILTER_BILINEAR);

    Color ocean = {10, 100, 255, 255};

    Camera2D c = {0};

    c.target = p;

    // Centro de la resolucion virtual
    c.offset = {
        VIRTUAL_WIDTH / 2.0f,
        VIRTUAL_HEIGHT / 2.0f
    };

    c.rotation = 0.0f;
    c.zoom = 1.0f;

    Image decor = LoadImage("assets/kimu.png");

    ImageResizeNN(
        &decor,
        decor.width * 2.5,
        decor.height * 2.5
    );

    Texture2D kimu1 = LoadTextureFromImage(decor);

    UnloadImage(decor);

    Texture2D kimu2 = LoadTexture("assets/kimu1.png");
    Texture2D kimu = LoadTexture("kimu.png");
    Texture2D kimu3 = LoadTexture("assets/kimu3.png");
    Texture2D consola = LoadTexture("assets/consola.png");
    Texture2D tp = LoadTexture("assets/tp.png");

    cargTex();

    SetTargetFPS(60);

    k = {0, 400};
    p = {0, 400};

    while(!WindowShouldClose()){

        // ACTUALIZAR JUEGO

        if(vida < 1){
            modo = 2;

            k = {0, 400};
            p = {0, 400};

            vida = 8;
            bloq = false;

            recargar();
        }

        if(modo == 1){

            if(IsKeyDown(KEY_D)){
                p.x += speed;
                k.x += speed;
                foc(1);
                dire = 2;
            }

            if(IsKeyDown(KEY_A)){
                p.x -= speed;
                k.x -= speed;
                foc(2);
                dire = 0;
            }

            if(IsKeyDown(KEY_W)){
                p.y -= speed;
                k.y -= speed;
                foc(3);
                dire = 1;
            }

            if(IsKeyDown(KEY_S)){
                p.y += speed;
                k.y += speed;
                foc(4);
                dire = 1;
            }

            if(frame > 0){
                frame--;
            }

            if(!IsKeyDown(KEY_D) &&
               !IsKeyDown(KEY_A) &&
               !IsKeyDown(KEY_W) &&
               !IsKeyDown(KEY_S)){

                foc(0);
            }

            c.target = p;
        }

        if(modo == 1){
            cod();
            bloqued();
        }

        // CALCULAR ESCALADO VIRTUAL

        float scale = (float)GetScreenWidth() / VIRTUAL_WIDTH;

        float scaleY = (float)GetScreenHeight() / VIRTUAL_HEIGHT;

        if(scaleY < scale)
            scale = scaleY;

        float offsetX = (GetScreenWidth() - VIRTUAL_WIDTH * scale) / 2.0f;
        float offsetY = (GetScreenHeight() - VIRTUAL_HEIGHT * scale) / 2.0f;

        // CONVERTIR MOUSE A COORDENADAS VIRTUALES

        Vector2 mouse = GetMousePosition();

        bool mouseInside =
            mouse.x >= offsetX &&
            mouse.x <= offsetX + VIRTUAL_WIDTH * scale &&
            mouse.y >= offsetY &&
            mouse.y <= offsetY + VIRTUAL_HEIGHT * scale;

        Vector2 mouseVirtual = {
            (mouse.x - offsetX) / scale,
            (mouse.y - offsetY) / scale
        };

        // TELETRANSPORTE

        if(click() && frame == 0 && modo == 1 && mouseInside){

            frame = 60;
            bloq = false;

            ms = GetScreenToWorld2D(mouseVirtual, c);

            ms = {ms.x - 40, ms.y - 40};

            p = ms;
            k = p;
        }

        // DIBUJAR EN RESOLUCION VIRTUAL

        BeginTextureMode(virtualScreen);

            ClearBackground(ocean);

            if(modo == 0){
                static Color cf = {234, 103, 142, 255};
                ClearBackground(cf);
            }

            if(modo == 1){

                BeginMode2D(c);

                    rendm();

                    codigp(k, &stade);

                    if(bloq){
                        DrawTextureRec(kimu1, sprite[2][dire], k, WHITE);
                    } else {
                        DrawTextureRec(kimu1, sprite[0][dire], k, WHITE);
                    }

                    if(frame == 0){
                        DrawTextureEx(
                            consola,
                            (Vector2){k.x - 20, k.y - 20},
                            0.0f,
                            1.0f,
                            WHITE
                        );
                    }

                    if(frame > 30){
                        DrawTextureEx(
                            tp,
                            (Vector2){
                                k.x,
                                k.y - static_cast<float>(frame) + 15.0f
                            },
                            0.0f,
                            1.5f,
                            WHITE
                        );
                    }

                EndMode2D();

                // HUD FUERA DE LA CAMARA
                rends(vida);

            } else if(modo == 0){

                menu(kimu, &modo);

            } else if(modo == 2){

                gameover();
            }

        EndTextureMode();

        // MOSTRAR EN LA VENTANA REAL

        BeginDrawing();

            ClearBackground(BLACK);

            DrawTexturePro(
                virtualScreen.texture,

                (Rectangle){
                    0,
                    0,
                    (float)VIRTUAL_WIDTH,
                    -(float)VIRTUAL_HEIGHT
                },

                (Rectangle){
                    offsetX,
                    offsetY,
                    VIRTUAL_WIDTH * scale,
                    VIRTUAL_HEIGHT * scale
                },

                (Vector2){0, 0},

                0.0f,
                WHITE
            );

        EndDrawing();
    }

    UnloadRenderTexture(virtualScreen);

    UnloadTexture(kimu1);
    UnloadTexture(kimu2);
    UnloadTexture(kimu3);
    UnloadTexture(kimu);
    UnloadTexture(tp);
    UnloadTexture(consola);

    decar();

    CloseWindow();

    return 0;
}