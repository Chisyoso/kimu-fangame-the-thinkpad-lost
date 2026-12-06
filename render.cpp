#include "render.h"
#include "dib.h"
#include "func.h"
#include "code.h"


Image decor;

     Texture2D hoja, pc, past, decort; 
std::vector<Vector2> pasto;

struct dec{
    int x,y,o,t;
};
int orda = 0;
std::vector<dec> deco;
int fak = 0;
Rectangle decorec[6] = {{0, 0, 100, 100},
{44*4, 40, 70,70}, {26*4, 22*4, 70,70}, {6*4, 36*4, 70, 70},
{42*4, 48*4, 80, 80}};



void cargTex(){
    cargene(true);
     past = LoadTexture("assets/pasto.png");
     hoja = LoadTexture("assets/hoja.png");
     pc = LoadTexture("assets/pc.png");
     decor = LoadImage("assets/flores.png");
     ImageResizeNN(&decor, decor.width * 4,  decor.height * 4);
     decort = LoadTextureFromImage(decor);
     
 }
 void decar(){
     cargene(false);
     UnloadTexture(past);
     
     UnloadTexture(hoja);
 }
     void creart(){
         int yuyu = random(15, 20); // NOSE QUE NOMBRE PONER Y ESCUCHE ESTO A LO RANDOM
        for(int i = 0; i < yuyu; i++){
            pasto.push_back({static_cast<float>(random(- 950 , 950)), static_cast<float>(random(- 950, 950))});
            if(dis(static_cast<int>(pasto[i].x), static_cast<int>(pasto[i].y), 0, 0) > 1000){
                pasto[i] = {static_cast<float>(random(- 450 , 450)), static_cast<float>(random(- 450, 450))};
            }
        }
        
        yuyu = random(15, 20);
        for(int i = 0; i < yuyu; i++){
            deco.push_back({random(- 950 , 950), random(- 950, 950), random(0, 4), random(1, 3)});
            if(dis(deco[i].x, deco[i].y, 0, 0) > 1000){
                deco[i] = {random(- 500 , 500), random(- 500, 500), random(0, 4), random(1, 3)};
            }
        }
    }
    
void rendm(){
    
    platforma();
    
    if(fak == 0){
    creart();
    fak = 19;    
    }
    
    
    for(int i = 0; i < pasto.size(); i++){
        DrawTextureEx(past, pasto[i],0.0f , 2.0f, GREEN);
    }
    
    for(int i = 0; i < deco.size(); i++){
        DrawTextureRec(decort , decorec[deco[i].o], (Vector2){static_cast<float>(deco[i].x),static_cast<float>( deco[i].y)} , WHITE);
    }
     if(orda == 0) DrawTextureEx(pc, (Vector2){0.0, 0.0}, 0.0f, 2.0f, WHITE);
}
int obtainorda(){
    pasto.clear();
    deco.clear();
     creart();
    int ordata = orda;
    orda = 0;
    return ordata;
    
}

void rends(int v){
    variar(&orda);
    if(orda == 0) DrawText("VE AL CENTRO POR LA TINKPAD", 400, 400, 20, RED);
    if(orda == 1){
        DrawText("NO TE CAIGAS Y HAZ CAER AL ENEMIGO", 400, 400, 20, RED);
    }
    DrawText(TextFormat("orda numero : %d ", orda), 40, 120, 20,  GREEN);
    for(int i = 0; i < v; i++){
        if(i >= 10){
             DrawTextureEx(hoja, (Vector2){static_cast<float>(40 + ((i % 10) * 30 )), static_cast<float>( 50)}, 0.0f, 0.9f, WHITE);
        }
        else{
             DrawTextureEx(hoja, (Vector2){static_cast<float>(40 + (i * 30)),static_cast<float>( 20)}, 0.0f, 0.9f, WHITE);
        }
    }
   
    
}

