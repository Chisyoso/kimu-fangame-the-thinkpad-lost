#include "code.h"
#include "func.h"
#include "dib.h"
Vector2 ki;
Vector2 shu[5] = {{-1500, -1500}, {-1500, -1500}, {-1500, -1500}, {-1500, -1500}, {-1500, -1500}};
int shum[5] = {10, 10, 10, 10, 10};
Vector2 pan = {999.0, 999.0};
bool init = false;
int framep = 0;
int frameor = 60;
int emt = 0;
class enemic {
    public:
    Vector2 pos;
    int speed, v, t, ti;
    bool d;
    int di;
    int b = 30;
    enemic(Vector2 pos2,int sp,int vi,bool di, int ta, int tipe){
        pos = pos2;
        speed = sp;
        v = vi;
        d = di;
        t = ta;
        ti = tipe;
        b = b / ti; 
    }
    
    void apuntar(){
        if(d && b >  (30 / ti) - 1){
            if(pos.x < ki.x - 10){
                pos.x += speed;
            }
            else if(pos.x > ki.x + 10){
                pos.x -= speed;
            }
            else if(b == 30 / ti) {
                b = 0;
                if(pos.y < ki.y ){
                    atack(1);
                }
                else{
                    atack(2);
                }
            }
        }
        else if(b > (30 / ti) -1){
            if(pos.y < ki.y - 10){
                pos.y += speed;
            }
            else if(pos.y > ki.y + 10){
                pos.y -= speed;
            }
            else if(b == 30 / ti){
                b = 0;
                if(pos.x < ki.x){
                    atack(3);
                }
                else{
                    atack(4);
                }
            }
        }
        else{
            atack(di);
        }
        
    }
    
    void atack(int disq){
        di = disq;
        if(b < 30){
            b++;
            switch(di){
                case 1:
                pos.y += speed * 2;
                break;
                case 2:
                pos.y -= speed * 2;
                break;
                case 3:
                pos.x += speed * 2;
                break;
                case 4:
                pos.x -= speed * 2;
                break;
            }
            
        }
            
        
    }
};

std::vector<enemic> ene;

void selec(Vector2 pla, int di){
    if(shum[di] == 0 && shum[di] != 10){
        shum[di] = random(1, 4);
        switch(shum[di]){
            case 1:
            shu[di] = {-1200, pla.y};
            break;
            case 2:
            shu[di] = { 1200 , pla.y};
            break;
            case 3:
            shu[di] = { pla.x, -1200};
            break;
            default:
            shu[di] = { pla.x,1200};
            
        }
    } else if(shum[di] != 10){
        switch(shum[di]){
            case 1:
            shu[di].x += 12; if(shu[di].x > 1200) shum[di] = 0;
            break;
            case 2:
            shu[di].x -= 12; if(shu[di].x < -1200) shum[di] = 0;
            break;
            case 3:
            shu[di].y += 12; if(shu[di].y > 1200) shum[di] = 0;
            break;
            default:
            shu[di].y -= 12; if(shu[di].y < -1200) shum[di] = 0;
        
        
    }
}}
void gene(int t){
    
    ene.push_back({(Vector2){static_cast<float>(random(- 600 , 600)), static_cast<float>(random(- 600, 600))}, 2 + (t * 2), 1, static_cast<bool>(random(0,1)), 1, t});
    
}

void codigp(Vector2 p, int *id){
    ki = p;
    
    
    if(framep > 0) framep--;
    
    
        
    if(dis(static_cast<int>(p.x + 30 ), static_cast<int>(p.y + 40 ), 0, 0) > 1100){
        
    *id = 1;
   
    }
    
    for(int i = 0; i < static_cast<int>(ene.size()); i++){
        enemi(ene[i].pos, ene[i].t, ene[i].ti);
        ene[i].apuntar();
        if(dis(static_cast<int>(ene[i].pos.x + 30 ), static_cast<int>(ene[i].pos.y + 40), 0, 0) > 1100){
            emt = 1;
            ene.erase(ene.begin() + i);
            
        }
        if(ene[i].pos.x + 50 < p.x + 30 + 40 && ene[i].pos.x + 50 > p.x + 30  - 30  && ene[i].pos.y + 55 < p.y + 40 + 60  && ene[i].pos.y + 55 > p.y + 40  - 60){
            emt = 2;
            *id = 2;
        
            
        }
        
        if(ene[i].pos.x + 50 < p.x + 30 + 280 && ene[i].pos.x + 50 > p.x + 30  - 280  && ene[i].pos.y + 55 < p.y + 40 + 280  && ene[i].pos.y + 55 > p.y + 40 - 280 && click2() && framep == 0){
            framep = 60;
            emt = 1;
            slime(ene[i].pos);
            ene.erase(ene.begin() + i);
        }
        
        
    }
    
    if(pan.x + 50 < p.x + 30 + 100 && pan.x + 50 > p.x + 30  - 100  && pan.y + 55 < p.y + 40 + 100  && pan.y + 55 > p.y + 40  - 100 ){
            *id = 3;
            emt = 4;
            pan.x = 999.0;
            pan.y = 999.0;
        }
    
        
        
    if(dis(static_cast<int>(p.x + 30 ), static_cast<int>(p.y  + 40),0 + 20,0 + 20) < 100){
        init = true;
        
    }
    if(framep > 1){
        slime((Vector2){0.0, 0.0});
    }
    else{
        slime((Vector2){p.x , p.y + 50});
    }
    emo(&emt, p, 1);
    keke(pan);
    for(int i = 0; i < 5; i++){
        selec(p, i);    
        shuriken(shu[i]);
        
        if(shu[i].x + 50 < p.x + 30 + 40 && shu[i].x + 50 > p.x + 30  - 30  && shu[i].y + 55 < p.y + 40 + 60  && shu[i].y + 55 > p.y + 40  - 60){
            emt = 2;
            *id = 2;
        
            
        }
    }
    
    
    
}

void recargar(){
    ene.clear();
    init = false;
    pan.x = 999.0;
            pan.y = 999.0;
            for(int i = 0; i < 5; i++){
                shum[i] = 10;
                shu[i].y = -1500;
                shu[i].x = -1500;
            }
}

int ult = 0;

void next(int *var){
    if(*var > 5 && shum[1] == 10){
        shum[1] = 0;
    }
    if(*var > 15 && shum[2] == 10){
        shum[2] = 0;
    }   
    if(*var > 20 && shum[3] == 10){
        shum[3] = 0;
    }   
    if(*var > 30 && shum[4] == 10){
        shum[4] = 0;
    }   
    
    if( *var > 2){
        if(ult != *var){
            ult = *var;
    for(int i = 0; i < *var / 2 ; i++){
        gene(random(1, 3));
        frameor = 60;
    }
    }

    if(ene.size() == 0){
        emt = 3;
        if(frameor > 0)frameor--;
        if(frameor < 1){
          pan = {static_cast<float>(random(- 300 , 300)), static_cast<float>(random(- 300, 300))};
        *var = *var + 1;    
        }
    }
    
}
}
void variar(int *var){
    
    if(*var == 0 && init){
        
        *var = 1;
        emt = 3;
        gene(1);
        
    }
    if(ene.size() == 0 && *var == 1){
            *var = 2;
            gene(1);
            gene(2);
            emt = 3;
        
        }
        if(ene.size() == 0 && *var == 2){
        *var = 3;
    emt = 3;
shum[0] = 0;}
        next(var);    
        
        
}