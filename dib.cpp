#include "dib.h"

 Color v = {60, 163, 112, 255};
Texture2D ninja1, ninja2, ninja3, emo1, emo2, emo3, emo4, slimes, pam, shuri;

int emofr = 0;
int emoant = 0;

void cargene(bool data){
    if(data){
    ninja1 = LoadTexture("assets/ninja1.png");
    ninja2 = LoadTexture("assets/ninja2.png");
    ninja3 = LoadTexture("assets/ninja3.png");
    emo1 = LoadTexture("assets/emo1.png");
    emo2 = LoadTexture("assets/emo2.png");
    emo3 = LoadTexture("assets/emo3.png");
    emo4 = LoadTexture("assets/emo4.png");
    slimes = LoadTexture("assets/slime.png");
    pam = LoadTexture("assets/pan.png");
    shuri = LoadTexture("assets/shuriken.png");

} else {
    UnloadTexture(ninja1);
    UnloadTexture(ninja2);
    UnloadTexture(ninja3);
    UnloadTexture(emo1);
    UnloadTexture(emo2);
    UnloadTexture(emo3);
    UnloadTexture(slimes);
    UnloadTexture(pam);
    UnloadTexture(shuri);
     
}

 }

void platforma(){
    DrawCircle(0,0, 1100, v);
}

void shuriken(Vector2 p){
    DrawTextureEx(shuri, p, 0.0f, 1.0f, WHITE);
}

void keke(Vector2 p){
    DrawTextureEx(pam, p, 0.0f, 1.0f, WHITE);

}

void enemi(Vector2 p, int t, int ti){
    switch(ti){
        case 1:
        DrawTextureEx(ninja1, p, 0.0f, 2.0f * t, WHITE);
        break;
        case 2:
        DrawTextureEx(ninja2, p, 0.0f, 2.0f * t, WHITE);
        break;
        case 3:
        DrawTextureEx(ninja3, p, 0.0f, 1.0f * t, WHITE);
        
        break;
        default:
        DrawTextureEx(ninja1, p, 0.0f, 1.0f * t, WHITE);
        
    }
       
}
Vector2 sli;
void slime(Vector2 p){
    if(p.x == 0&& p.y == 0){
        p = sli;
    }
    else {
        sli = p;
    }
    p.y = p.y - 40;
   
    p.x = p.x + 50;
    DrawTextureEx(slimes, p, 0.0f, 1.0f * 2, WHITE);
}

void emo( int *id, Vector2 p, int t){
    p.y = p.y - 40;
    p.x = p.x + 70;
    
    if(emoant != *id){
        
            emofr = 70;
            
        emoant = *id;
    }
    if(emofr > 0){
        emofr--;
    }
    if(emofr > 1 ){
    switch(*id){
        case 1:
        DrawTextureEx(emo1, p, 0.0f, 1.0f * t, WHITE);
        break;
        case 2:
        DrawTextureEx(emo2, p, 0.0f, 1.0f * t, WHITE);
        break;
        case 3:
        DrawTextureEx(emo3, p, 0.0f, 1.0f * t, WHITE);
        break;
        case 4:
        DrawTextureEx(emo4, p, 0.0f, 1.0f * t, WHITE);
        break;
        default:
        DrawTextureEx(emo1, p, 0.0f, 1.0f * t, WHITE);
    }}
}
