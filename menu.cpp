#include "menu.h"
#include "func.h"
#include "render.h"
#include "code.h"

int *sadas;
void menu(Texture2D kimu, int *mode){
    DrawRectangle( 100, 100, 800, 400, GRAY);
    DrawText("KIMU GAME", 150, 150, 20, BLACK);
    DrawTextureEx(kimu, (Vector2){ 600.0, 300.0}, 0.0f, 0.5f, WHITE);
    
    if(chekm(150, 300, 300, 70)){
        DrawRectangle(150, 300, 300, 70, RED);
        if(click()){
            sadas = mode;
            *mode = 1;
        }
    } else{
     DrawRectangle(150, 300, 300, 70, WHITE);
    }
    
   DrawText("NUEVA PARTIDA",190, 325, 20, BLACK );
}
int abc = 0;
void gameover(){
    
    DrawText("PERDISTE, CIERRA Y VUELVE A ENTRAR",190, 100, 40, RED );
     
    int abs = obtainorda();
     if(abs != 0){
         abc = abs;
     }
    DrawText(TextFormat("ORDAS: %d",abc), 250, 500, 40, RED);
    if(chekm(150, 300, 300, 70)){
        DrawRectangle(150, 300, 300, 70, RED);
        if(click()){
            recargar();
            *sadas = 1;
        }
    } else{
     DrawRectangle(150, 300, 300, 70, WHITE);
    }
    
   DrawText("NUEVA PARTIDA",190, 325, 20, BLACK );
}