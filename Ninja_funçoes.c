#include<stdio.h>
#include<allegro.h>
#include<time.h>
#include<math.h>
#include<stdlib.h>
#include<conio.h>
#include<locale.h>

int exit_program = FALSE;
//CONTADORES
volatile int andar = 0, ticks, gravi = 0, gravi_chu = -15, cooldown_chu = 0, giro = 0, historia = 0, javali_ia = 120, quant_inim = -1, hi = 0;
//POSICÕES
volatile int ultima_pos = 1, ultima_pos_c = 1, numero_fase = 1;
volatile int posicao_mapa = 0, pos_churiken_x = 0, pos_churiken_y = 0, pos_oglof_x = 20, pos_oglof_y = 428;
//VETORES
volatile int anim = 0, anim_chu = 0;
//SWICHS
volatile int ine_x = 0, chu = 0, caindo = 0, escolha = 0, imprimi = 0;

FILE *intro;
FILE *ranking;

typedef struct penalidades{
     float e_g_anda;
     float e_g_pula;
     float multiplicador_dano;
     float max_energia;
}Penalidades;

typedef struct personagem{
    float vida;
    double energia;
    int nivel;
    int pos_x;
    int pos_y;
    int ia;
    int caind;
    int ultima_posicao;
    int xp;
    int gravit;
    int anima;
    int passo;
    int kills;
    int vivo;
    Penalidades *status;
}Personagem;

int Menu(BITMAP* buffer, BITMAP* menu, SAMPLE* efeito, BITMAP* cursor, SAMPLE* efeito2){
    draw_sprite(buffer, menu, 0, 0);
    ///           x1  y1    x2   y2
    if(mouse_x > 100 && mouse_x < 250 && mouse_y >200 && mouse_y <250){
        rectfill(buffer, 100, 250, 250, 255, makecol(181, 123, 73));
        if(mouse_b == 1){
            mouse_b = 0;
            rectfill(buffer, 100, 250, 250, 255, makecol(182, 5, 5));
            play_sample(efeito, 255, 128, 2000, FALSE);
            return 1;
        }
    }
    if(mouse_x > 85 && mouse_x < 250 &&
        mouse_y >265 && mouse_y <310)
    {
        rectfill(buffer, 85, 305, 240, 310, makecol(181, 123, 73));
        if(mouse_b == 1){
            mouse_b = 0;
            rectfill(buffer, 85, 305, 240, 310, makecol(182, 5, 5));
            play_sample(efeito, 255, 128, 2000, FALSE);
            return 2;
        }
    }
    if(mouse_x > 110 && mouse_x < 200 &&
        mouse_y >325 && mouse_y <375)
    {
        rectfill(buffer, 110, 360, 200, 365, makecol(181, 123, 73));\
        if(mouse_b == 1){
            // mouse_b=0;
            rectfill(buffer, 110, 360, 200, 365, makecol(182, 5, 5));
            play_sample(efeito, 255, 128, 2000, FALSE);
            fechar_programa();
        }
    }
    draw_sprite(buffer, cursor, mouse_x, mouse_y);
    return 0;
    //show_mouse(buffer);
}
END_OF_FUNCTION(Menu);

void Historia(BITMAP* buffer, BITMAP *quadrinho[4]){
    if (key[KEY_T]){
        historia = 5;
    }
    if (hi == 0 && (readkey() & 0xFF) == '\r'){
        hi = 120;
        historia++;
    }
    hi--;
    draw_sprite(buffer,quadrinho[historia-1],0,0);
}
END_OF_FUNCTION(Historia);

void escolha_personagem(BITMAP *buffer, BITMAP *escolha, BITMAP *cursor, SAMPLE *efeito, Personagem *heroi){
    if (historia == 5){
        draw_sprite(buffer, escolha,0,0);
        if(mouse_x > 0 && mouse_x < 227 && mouse_y >0 && mouse_y <413){
            rect(buffer, 0, 0, 227 , 413, makecol(181, 123, 73));
            if(mouse_b == 1){
                mouse_b = 0;
                play_sample(efeito, 255, 128, 2000, FALSE);
                heroi->energia = 300;
                heroi->vida = 200;
                heroi->status = (Penalidades*) malloc(sizeof(Penalidades));
                heroi->status->multiplicador_dano = 0.5;
                heroi->status->e_g_anda = 0.35;
                heroi->status->e_g_pula = 1;
                heroi->status->max_energia = 600;
                historia++;
            }
        }
        if(mouse_x > 577 && mouse_x < 800 && mouse_y >0 && mouse_y <418){
            rect(buffer, 577, 1, 799, 418, makecol(181, 123, 73));
            if(mouse_b == 1){
                mouse_b = 0;
                play_sample(efeito, 255, 128, 2000, FALSE);
                heroi->vida = 100;
                heroi->energia = 600;
                heroi->status = (Penalidades*) malloc(sizeof(Penalidades));
                heroi->status->multiplicador_dano = 1;
                heroi->status->e_g_anda = 0.03;
                heroi->status->e_g_pula = 0.5;
                heroi->status->max_energia = 1000;
                historia++;
            }
         }
         draw_sprite(buffer,cursor,mouse_x,mouse_y);
    }
}
END_OF_FUNCTION(escolha_personagem);

void fechar_programa(){
    exit_program = TRUE;
}
END_OF_FUNCTION(fechar_programa);

void tick_counter(){
    ticks++;
}
END_OF_FUNCTION(tick_counter);

int max(int a, int b){
  if(a >= b)
   return a;
  else
   return b;
}
END_OF_FUNCTION(max);

int min(int a, int b){

  if(a <= b)
   return a;
  else
   return b;
}
END_OF_FUNCTION(min);

int funcao_colisao(int x1, int y1, BITMAP* obj1, int x2, int y2, BITMAP* obj2){
    int colisao = FALSE;
    int i, j;
    if(!( (x1 > x2 + obj2->w) || (y1 > y2 + obj2->h) || (x2 > x1 + obj1->w) || (y2 > y1 + obj1->h) )){
        int cima = max(y1, y2);
        int baixo = min(y1 + obj1->h, y2 + obj2->h);
        int esquerda = max(x1, x2);
        int direita = min(x1 + obj1->w, x2 + obj2->w);
        for(i=cima;i<baixo&&!colisao;i++){
            for(j=esquerda;j<direita&&!colisao;j++){
            if(getpixel(obj1, j-x1, i-y1) != makecol(255,0,255) && getpixel(obj2, j-x2, i-y2) != makecol(255,0,255))
                colisao = TRUE;
            }
        }
    }
   return colisao;
}
END_OF_FUNCTION(funcao_colisao);

void draw_mapa(BITMAP *buffer, BITMAP *fundo, BITMAP *chao[3]){
    draw_sprite(buffer,fundo,posicao_mapa,0);
    draw_sprite(buffer,chao[1],posicao_mapa,0);
    draw_sprite(buffer,chao[2],posicao_mapa,0);
}
END_OF_FUNCTION(draw_mapa);

void animacao(int x, int balanceio){
    if (andar>8){
        if (anim == x){
            anim = x+1;
            andar = 0;
        }else
        if (anim == x+1){
            anim = x+2;
            andar = 0;
        }else
        if (anim == x+2){
            anim = x+3;
            pos_oglof_x += balanceio;
            andar = 0;
        }else
        if (anim == x+3){
            anim = x+4;
            andar = 0;
        }else
        if (anim == x+4){
            anim = x+5;
            andar = 0;
        }else
        if (anim == x+5){
            anim = x;
            pos_oglof_x += balanceio;
            andar = 0;
        }
    }
    if (anim == x+6)
        anim = x;
}
END_OF_FUNCTION(animacao);

void animacao_inimigos(Personagem *p, int x, int balanceio){
    if (p->passo>10){
        if (p->anima == x){
            p->anima = x+1;
            p->passo = 0;
        }else
        if (p->anima == x+1){
            p->anima = x+2;
            p->passo = 0;
        }else
        if (p->anima == x+2){
            p->anima = x+3;
            p->pos_x += balanceio;
            p->passo = 0;
        }else
        if (p->anima == x+3){
            p->anima = x+4;
            p->passo = 0;
        }else
        if (p->anima == x+4){
            p->anima = x+5;
            p->passo = 0;
        }else
        if (p->anima == x+5){
            p->anima = x;
            p->pos_x += balanceio;
            p->passo = 0;
        }
    }
    if (p->anima == x+6)
        p->anima = x;
}
END_OF_FUNCTION(animacao_inimigos);

void draw_jogador(BITMAP *buffer, BITMAP *oglof[14]){
    if (ultima_pos == 0 ){
        animacao(8,-4);
        if(!key[KEY_LEFT]&&!key[KEY_RIGHT])
            anim = 14;
        if (caindo == 1)
            anim = 15;
    }
    else if (ultima_pos == 1){
        animacao(0,4);
        if(!key[KEY_LEFT]&&!key[KEY_RIGHT])
            anim = 6;
        if (caindo == 1)
            anim = 7;
    }
    draw_sprite(buffer,oglof[anim],pos_oglof_x, pos_oglof_y);
}
END_OF_FUNCTION(draw_jogador);

void controles(BITMAP *buffer, BITMAP *chao[3], BITMAP *hitbox,Personagem *heroi){
    if(key[KEY_LEFT]&&!key[KEY_RIGHT]&&heroi->energia>0){
        if (pos_oglof_x > 0 && !funcao_colisao(posicao_mapa, 0, chao[2],pos_oglof_x-3,pos_oglof_y,hitbox)){
            pos_oglof_x -= 3;
            andar++;
            heroi->energia -= heroi->status->e_g_anda;
            ultima_pos = 0;
            if (chu == 0){
                ultima_pos_c = 0;
            }
            if (anim < 8 || anim == 15)
                    anim = 8;
        }
    }
    if(key[KEY_RIGHT]&&!key[KEY_LEFT]&&heroi->energia>0){
        if (!funcao_colisao(posicao_mapa, 0, chao[2],pos_oglof_x+3,pos_oglof_y,hitbox)){
            pos_oglof_x += 3;
            andar++;
            heroi->energia -= heroi->status->e_g_anda;
            ultima_pos = 1;
            if (chu == 0)
                ultima_pos_c = 1;
            if (anim >= 8 || anim == 7)
                    anim = 0;
        }
    }
    if(key[KEY_UP] && caindo == 0 && heroi->energia > 18 *heroi->status->e_g_pula){
        pos_oglof_y--;
        heroi->energia -= 18 *heroi->status->e_g_pula;
        gravi = -25;
        caindo = 1;
    }
    if (key[KEY_C] && chu == 0 && cooldown_chu == 0 && heroi->energia>=30){
        chu = 1;
        gravi_chu=-15;
        heroi->energia-=30;
        cooldown_chu = 60;
        pos_churiken_x = pos_oglof_x +15;
        pos_churiken_y = pos_oglof_y +20;
    }
}
END_OF_FUNCTION(controles);

void gravidade(BITMAP *hitbox, BITMAP *chao){
    if(!funcao_colisao(posicao_mapa,0,chao, pos_oglof_x, pos_oglof_y-1,hitbox)&&funcao_colisao(posicao_mapa,0,chao, pos_oglof_x, pos_oglof_y+1,hitbox)){
        caindo = 0;
        gravi = 0;
    }
    else{
        if (!funcao_colisao(posicao_mapa,0,chao,pos_oglof_x, pos_oglof_y,hitbox)){
            caindo = 1;
            pos_oglof_y += (1+gravi)/3;
            gravi++;
        }
        else{
            while (funcao_colisao(posicao_mapa,0,chao, pos_oglof_x, pos_oglof_y,hitbox)){
                pos_oglof_y--;
            }
        }
    }
}
END_OF_FUNCTION(gravidade);

void gravidade_inimigos(BITMAP *hitbox, BITMAP *chao[3], Personagem **p){
     int i;
     for(i=0;i<quant_inim;i++){
        if(!funcao_colisao(posicao_mapa,0,chao[1], p[i]->pos_x,  p[i]->pos_y-1,hitbox)&&funcao_colisao(posicao_mapa,0,chao[1],  p[i]->pos_x,  p[i]->pos_y+1,hitbox)){
            p[i]->caind = 0;
            p[i]->gravit = 0;
        }
        else{
            if (!funcao_colisao(posicao_mapa,0,chao[1], p[i]->pos_x,  p[i]->pos_y,hitbox)){
                p[i]->caind = 1;
                 p[i]->pos_y += (1+p[i]->gravit)/3;
                p[i]->gravit++;
            }
            else{
                while (funcao_colisao(posicao_mapa,0,chao[1],  p[i]->pos_x,  p[i]->pos_y,hitbox)){
                     p[i]->pos_y--;
                }
            }
        }
     }
}
END_OF_FUNCTION(gravidade);

void draw_churiken(BITMAP *buffer, BITMAP *chao, BITMAP *churiken[2], BITMAP *lancar[3]){
    if (cooldown_chu > 0)
        cooldown_chu--;
    if (chu == 1){
        if (ultima_pos_c == 0){
            pos_churiken_x -= 15;
        }
        else{
            pos_churiken_x += 15;
        }
        pos_churiken_y += (1+gravi_chu)/10;
        gravi_chu++;
        giro++;
        if (giro > 7)
            anim_chu = 1;
        if (giro > 14){
            anim_chu = 0;
            giro = 0;
        }
        if (pos_churiken_x>800 || funcao_colisao(posicao_mapa,0,chao,pos_churiken_x,pos_churiken_y,churiken[anim_chu]) || pos_churiken_x <0){
            chu = 0;
            gravi_chu = -15;
        }
        if (cooldown_chu > 0){
            if (ultima_pos == 0){
                draw_sprite(buffer,lancar[1],pos_oglof_x-6,pos_oglof_y+22);
            }
            else{
                draw_sprite(buffer,lancar[0],pos_oglof_x+34,pos_oglof_y+22);
            }
        }
        draw_sprite(buffer,churiken[anim_chu],pos_churiken_x,pos_churiken_y);
    }
}
END_OF_FUNCTION(churiken);

void mapa_pass(){
    if (pos_oglof_x < 0 && quant_inim == 0){
        posicao_mapa += 800;
        pos_oglof_x += 800;
        numero_fase--;
        }
    if (pos_oglof_x > 800 && quant_inim == 0){
        posicao_mapa -= 800;
        pos_oglof_x -= 800;
        quant_inim = -1;
        numero_fase++;
    }
}
END_OF_FUNCTION(mapa_pass);

void dano(BITMAP* churiken, BITMAP *hitbox, Personagem **p,Personagem *heroi){
    int i;
    if (chu == 1){
        for(i=0;i<quant_inim;i++){
            if (funcao_colisao(pos_churiken_x,pos_churiken_y,churiken,p[i]->pos_x,p[i]->pos_y,hitbox)){
                p[i]->vida -= 90;
                chu = 0;
            }
        }
    }
    for(i=0;i<quant_inim;i++){
        if (funcao_colisao(pos_oglof_x,pos_oglof_y,hitbox,p[i]->pos_x,p[i]->pos_y,hitbox)){
            heroi->vida -=3;
        }
    }
}
END_OF_FUNCTION(dano);

void draw_inimigos(BITMAP *buffer, BITMAP* capangas[16], Personagem **p){
    int i;
    for(i=0;i<quant_inim;i++){
        if (p[i]->ultima_posicao == 0){
            if (p[i]->anima < 8)
                p[i]->anima = 8;
            animacao_inimigos(p[i],8,-4);
        }
        else{
            if (p[i]->anima >= 8)
                p[i]->anima = 0;
            animacao_inimigos(p[i],0,4);
        }
        if (p[i]->vida > 0)
            draw_sprite(buffer, capangas[p[i]->anima], p[i]->pos_x, p[i]->pos_y);
    }
}
END_OF_FUNCTION(draw_inimigos);

void draw_hud(BITMAP *buffer,Personagem *heroi){
    textprintf_ex(buffer,font,50,50,makecol(255,255,255),-1,"HP: %.0f",heroi->vida);
    textprintf_ex(buffer,font,450,50,makecol(255,255,255),-1,"XP: %d",heroi->xp);
    textprintf_ex(buffer,font,700,50,makecol(255,255,255),-1,"Nivel: %d",heroi->nivel);
    textprintf_ex(buffer,font,200,50,makecol(255,255,255),-1,"Energia: %.3g",heroi->energia);
    textprintf_ex(buffer,font,100,100,makecol(255,255,255),-1,"mapa: %d",numero_fase);
}
END_OF_FUNCTION(draw_hud);

void inimigo_movimento(int velo, Personagem **p, BITMAP* chao[3], BITMAP *hitbox){
    int i;
    for(i=0;i<quant_inim;i++){
        if (p[i]->ia > 0)
            p[i]->ia--;
        else{
            p[i]->ultima_posicao = rand()%2;
            p[i]->ia = 60*(rand()%4)+1;
        }
        if (p[i]->ultima_posicao == 0 && !funcao_colisao(posicao_mapa, 0, chao[2],p[i]->pos_x,p[i]->pos_y,hitbox) && p[i]-> pos_x > 0){
            p[i]->pos_x -= velo;
            p[i]->passo++;
        }
        if (p[i]->ultima_posicao == 1 && p[i]->pos_x < 750 && !funcao_colisao(posicao_mapa, 0, chao[2],p[i]->pos_x,p[i]->pos_y,hitbox)){
            p[i]->pos_x += velo;
            p[i]->passo++;
        }
    }
}
END_OF_FUNCTION(inimigo_movimento);

Personagem **inimigo_retira(Personagem **p, Personagem *heroi){
    int i;
    Personagem **t = p;
    for(i=0;i<quant_inim;i++){
        if (p[i]->vida <= 0){
            if (numero_fase == 4){
                numero_fase++;
            }
            heroi->xp += p[i]->nivel * (p[i]->energia)/10;
            heroi->kills++;
            if (i == quant_inim-1){
                free(t[i]);
            }
            else{
                int j;
                for(j=i;j<quant_inim;j++){
                    t[j] = t[j+1];
                }
                free(t[j]);
            }
            quant_inim--;
            break;
        }
    }
    return t;
}
END_OF_FUNCTION(inimigo_retira);

Personagem **cria_inimigos(int quantidade, Personagem *heroi){
    quant_inim = quantidade;
    Personagem **p = (Personagem**) malloc(quantidade*sizeof(Personagem*));
    int i;
    for(i=0;i<quantidade;i++){
        p[i] = (Personagem*) malloc(sizeof(Personagem));
        p[i]->nivel = heroi->nivel;
        p[i]->vida = (p[i]->nivel *30)+((rand()%4)+1)*40;
        p[i]->energia = p[i]->vida;
        p[i]->pos_x = 400+rand()%200;
        p[i]->pos_y = 350;
        p[i]->ia = 120;
        p[i]->ultima_posicao = 0;
        p[i]->gravit = 0;
        p[i]->anima = 14;
        p[i]->vivo = -1;
    }
    return p;
}
END_OF_FUNCTION(cria_inimigos);

Personagem **cria_chefao(Personagem *heroi){
    quant_inim = 1;
    Personagem **p = (Personagem**) malloc(sizeof(Personagem*));
    int i;
    for(i=0;i<1;i++){
        p[i] = (Personagem*) malloc(sizeof(Personagem));
        p[i]->nivel = heroi->nivel;
        p[i]->vida = (p[i]->nivel *60)+((rand()%4)+1)*100;
        p[i]->energia = p[i]->vida;
        p[i]->pos_x = 400+rand()%200;
        p[i]->pos_y = 300;
        p[i]->ia = 120;
        p[i]->ultima_posicao = 0;
        p[i]->gravit = 0;
        p[i]->anima = 14;
        p[i]->vivo = 1;
    }
    return p;
}

void morreu(BITMAP* buffer,BITMAP* morte, Personagem *heroi){
    if(heroi->vida <=0){
        draw_sprite(buffer,morte,0,0);
        heroi->vida = 0;
        heroi->vivo = 0;
    }
}
END_OF_FUNCTION(morreu);

void grava_ranking(FILE *rank, Personagem *heroi){
    if (imprimi == 0){
        imprimi = 1;
        fprintf(rank,"Ninja nivel: %d --- Abates: %d --- Vida ao concluir: %.0f --- XP final: %d\n",heroi->nivel,heroi->kills,heroi->vida,heroi->xp);
    }
}
END_OF_FUNCTION(grava_ranking);

void passa_nivel(Personagem *heroi){
    if(heroi->xp > 40*(heroi->nivel)){
        heroi->xp = 0;
        heroi->nivel++;
    }
}
END_OF_FUNCTION(passa_nivel);

int draw_ranking(BITMAP *buffer,BITMAP* background,BITMAP *cursor, SAMPLE *efeito){
    draw_sprite(buffer,background,0,0);
    if(mouse_x > 5 && mouse_x < 150 && mouse_y >490 && mouse_y <595){
        rectfill(buffer, 5,590, 130, 595, makecol(181, 123, 73));
        if(mouse_b == 1){
            mouse_b = 0;
            rectfill(buffer, 85, 305, 240, 310, makecol(182, 5, 5));
            play_sample(efeito, 255, 128, 2000, FALSE);
            return 0;
        }
    }
    FILE *rank = fopen("Textos\\ranking.txt","r");
    char ch;
    int i = 100, j = 70;
    while( (ch=fgetc(rank))!= EOF ){
        if(ch == '\n'){
            j+=30;
            i = 92;
        }
        textprintf_ex(buffer,font,i,j,makecol(255,0,0),-1,"%c",ch);
        i+=8;
    }
    fclose(rank);
    draw_sprite(buffer,cursor,mouse_x,mouse_y);
    return 2;

}
END_OF_FUNCTION(draw_ranking);

int main(){
    ///INICIALIZAÇÃO ALLEGRO
    allegro_init();
    install_timer();
    install_keyboard();
    install_mouse();
    install_sound(DIGI_AUTODETECT, MIDI_AUTODETECT, NULL);
    set_color_depth(32);
    set_gfx_mode(GFX_AUTODETECT_WINDOWED, 800, 600, 0, 0);
    set_window_title("Workshop Allegro");
    set_close_button_callback(fechar_programa);

    ///INICIANDO TIMERS
    ticks = 0;
    LOCK_FUNCTION(tick_counter);
    LOCK_VARIABLE(ticks);
    install_int_ex(tick_counter,BPS_TO_TIMER(60));

    ///SONS
    SAMPLE* efeito = load_sample("Sons\\explosao.wav");
    SAMPLE* efeito2 = load_sample("Sons\\slash.wav");
    MIDI* musica = load_midi("Sons\\Piratas do Caribe.mid");
    play_midi(musica, TRUE);

    ///CARREGANDO BITMAPS
    BITMAP* cursor = load_bitmap("Bitmaps\\seta2.bmp", NULL);
    BITMAP* menu = load_bitmap("Bitmaps\\zed.bmp", NULL);
    BITMAP* morte = load_bitmap("Bitmaps\\morte.bmp", NULL);
    BITMAP* lancar[3];
            lancar[0] = load_bitmap("Bitmaps\\Ninja_principal\\anim_chu_d.bmp",NULL);
            lancar[1] = load_bitmap("Bitmaps\\Ninja_principal\\anim_chu_e.bmp",NULL);
    BITMAP* churiken[2];
            churiken[0] = load_bitmap("Bitmaps\\churiken_0.bmp", NULL);
            churiken[1] = load_bitmap("Bitmaps\\churiken_1.bmp", NULL);
    BITMAP* oglof[16];
            oglof[0] = load_bitmap("Bitmaps\\Ninja_principal\\oglof_0_d.bmp", NULL);
            oglof[1] = load_bitmap("Bitmaps\\Ninja_principal\\oglof_1_d.bmp",NULL);
            oglof[2] = load_bitmap("Bitmaps\\Ninja_principal\\oglof_2_d.bmp",NULL);
            oglof[3] = load_bitmap("Bitmaps\\Ninja_principal\\oglof_3_d.bmp",NULL);
            oglof[4] = load_bitmap("Bitmaps\\Ninja_principal\\oglof_4_d.bmp",NULL);
            oglof[5] = load_bitmap("Bitmaps\\Ninja_principal\\oglof_5_d.bmp",NULL);
            oglof[6] = load_bitmap("Bitmaps\\Ninja_principal\\oglof_8_d.bmp",NULL);
            oglof[7] = load_bitmap("Bitmaps\\Ninja_principal\\oglof_caindo_d.bmp",NULL);
            oglof[8] = load_bitmap("Bitmaps\\Ninja_principal\\oglof_0_e.bmp",NULL);
            oglof[9] = load_bitmap("Bitmaps\\Ninja_principal\\oglof_1_e.bmp",NULL);
            oglof[10] = load_bitmap("Bitmaps\\Ninja_principal\\oglof_2_e.bmp",NULL);
            oglof[11] = load_bitmap("Bitmaps\\Ninja_principal\\oglof_3_e.bmp",NULL);
            oglof[12] = load_bitmap("Bitmaps\\Ninja_principal\\oglof_4_e.bmp",NULL);
            oglof[13] = load_bitmap("Bitmaps\\Ninja_principal\\oglof_5_e.bmp",NULL);
            oglof[14] = load_bitmap("Bitmaps\\Ninja_principal\\oglof_8_e.bmp",NULL);
            oglof[15] = load_bitmap("Bitmaps\\Ninja_principal\\oglof_caindo_e.bmp",NULL);

        BITMAP* chefe[16];
            chefe[0] = load_bitmap("Bitmaps\\Chefao\\oglof_0_d.bmp", NULL);
            chefe[1] = load_bitmap("Bitmaps\\Chefao\\oglof_1_d.bmp",NULL);
            chefe[2] = load_bitmap("Bitmaps\\Chefao\\oglof_2_d.bmp",NULL);
            chefe[3] = load_bitmap("Bitmaps\\Chefao\\oglof_3_d.bmp",NULL);
            chefe[4] = load_bitmap("Bitmaps\\Chefao\\oglof_4_d.bmp",NULL);
            chefe[5] = load_bitmap("Bitmaps\\Chefao\\oglof_5_d.bmp",NULL);
            chefe[6] = load_bitmap("Bitmaps\\Chefao\\oglof_8_d.bmp",NULL);
            chefe[7] = load_bitmap("Bitmaps\\Chefao\\oglof_caindo_d.bmp",NULL);
            chefe[8] = load_bitmap("Bitmaps\\Chefao\\oglof_0_e.bmp",NULL);
            chefe[9] = load_bitmap("Bitmaps\\Chefao\\oglof_1_e.bmp",NULL);
            chefe[10] = load_bitmap("Bitmaps\\Chefao\\oglof_2_e.bmp",NULL);
            chefe[11] = load_bitmap("Bitmaps\\Chefao\\oglof_3_e.bmp",NULL);
            chefe[12] = load_bitmap("Bitmaps\\Chefao\\oglof_4_e.bmp",NULL);
            chefe[13] = load_bitmap("Bitmaps\\Chefao\\oglof_5_e.bmp",NULL);
            chefe[14] = load_bitmap("Bitmaps\\Chefao\\oglof_8_e.bmp",NULL);
            chefe[15] = load_bitmap("Bitmaps\\Chefao\\oglof_caindo_e.bmp",NULL);
    BITMAP *hitbox_c = load_bitmap("Bitmaps\\Chefao\\hitbox_chefao.bmp",NULL);
    BITMAP *capangas[16];
            capangas[0] = load_bitmap("Bitmaps\\capangas\\oglof_0_d.bmp", NULL);
            capangas[1] = load_bitmap("Bitmaps\\capangas\\oglof_1_d.bmp",NULL);
            capangas[2] = load_bitmap("Bitmaps\\capangas\\oglof_2_d.bmp",NULL);
            capangas[3] = load_bitmap("Bitmaps\\capangas\\oglof_3_d.bmp",NULL);
            capangas[4] = load_bitmap("Bitmaps\\capangas\\oglof_4_d.bmp",NULL);
            capangas[5] = load_bitmap("Bitmaps\\capangas\\oglof_5_d.bmp",NULL);
            capangas[6] = load_bitmap("Bitmaps\\capangas\\oglof_8_d.bmp",NULL);
            capangas[7] = load_bitmap("Bitmaps\\capangas\\oglof_caindo_d.bmp",NULL);
            capangas[8] = load_bitmap("Bitmaps\\capangas\\oglof_0_e.bmp",NULL);
            capangas[9] = load_bitmap("Bitmaps\\capangas\\oglof_1_e.bmp",NULL);
            capangas[10] = load_bitmap("Bitmaps\\capangas\\oglof_2_e.bmp",NULL);
            capangas[11] = load_bitmap("Bitmaps\\capangas\\oglof_3_e.bmp",NULL);
            capangas[12] = load_bitmap("Bitmaps\\capangas\\oglof_4_e.bmp",NULL);
            capangas[13] = load_bitmap("Bitmaps\\capangas\\oglof_5_e.bmp",NULL);
            capangas[14] = load_bitmap("Bitmaps\\capangas\\oglof_8_e.bmp",NULL);
            capangas[15] = load_bitmap("Bitmaps\\capangas\\oglof_caindo_e.bmp",NULL);
    BITMAP* javali[4];
            javali[0] = load_bitmap("Bitmaps\\javali_g.bmp", NULL);
    BITMAP* chao[3];
            chao[0] = load_bitmap("Bitmaps\\Chao.bmp",NULL);
            chao[1] = load_bitmap("Bitmaps\\Chao_hori.bmp",NULL);
            chao[2] = load_bitmap("Bitmaps\\Chao_vert.bmp",NULL);
    BITMAP *introducao[4];
            introducao[0] = load_bitmap("Bitmaps\\intro\\Intro1.bmp",NULL);
            introducao[1] = load_bitmap("Bitmaps\\intro\\Intro2.bmp",NULL);
            introducao[2] = load_bitmap("Bitmaps\\intro\\Intro3.bmp",NULL);
            introducao[3] = load_bitmap("Bitmaps\\intro\\Intro4.bmp",NULL);
    BITMAP* rank_fundo = load_bitmap("Bitmaps\\rank_fundo.bmp",NULL);
    BITMAP* escolh = load_bitmap("Bitmaps\\escolha.bmp",NULL);
    BITMAP* fundo = load_bitmap("Bitmaps\\Fundo.bmp",NULL);
    BITMAP* hitbox_java = load_bitmap("Bitmaps\\hitbox_java.bmp",NULL);
    BITMAP* hitbox = load_bitmap("Bitmaps\\hitbox.bmp", NULL);
    BITMAP* buffer = create_bitmap(SCREEN_W,SCREEN_H);
    BITMAP* vitoria = load_bitmap("Bitmaps\\vitoria.bmp",NULL);

    //ACESSANDO ARQUIVOS
    intro = fopen("Textos\\História_intro.txt","r");
    ranking = fopen("Textos\\ranking.txt","a+");
    //SEED
    srand( (unsigned)time(NULL) );
    Personagem Chefao;
    Personagem **eles;
    Personagem jogador;
    jogador.nivel = 1;
    jogador.xp = 0;
    jogador.kills = 0;
    jogador.vivo = 1;

    while (!exit_program){
        if(ticks>0 && !exit_program){
                if (key[KEY_ESC]){
                    fechar_programa();
                }
            if (escolha == 0)
                escolha = Menu(buffer, menu, efeito, cursor, efeito2);
            if (escolha == 1){
                if (historia < 5){
                    Historia(buffer,introducao);
                }
                if (historia == 5){
                        escolha_personagem(buffer,escolh,cursor,efeito,&jogador);
                }
                if (historia > 5){
                    stop_midi();
                    gravidade(hitbox,chao[1]);
                    controles(buffer, chao, hitbox,&jogador);
                    if(jogador.energia < jogador.status->max_energia)
                        jogador.energia += 0.3;
                    mapa_pass();
                    if (quant_inim == -1 && numero_fase < 4){
                        quant_inim = rand()%6+1;
                        eles = cria_inimigos(quant_inim,&jogador);
                    }
                    if (quant_inim == -1 && numero_fase == 4){
                        eles = cria_chefao(&jogador);
                    }
                    else{
                        if(numero_fase == 4){
                            inimigo_movimento(2,eles,chao,hitbox);
                        }
                        else{
                            inimigo_movimento(1,eles,chao,hitbox);
                        }
                        gravidade_inimigos(hitbox,chao,eles);
                        eles = inimigo_retira(eles,&jogador);
                        dano(churiken[0],hitbox,eles,&jogador);

                    }
                    passa_nivel(&jogador);
                    draw_mapa(buffer,fundo,chao);
                    draw_jogador(buffer,oglof);
                    if(numero_fase == 4){
                        draw_inimigos(buffer,chefe,eles);
                    }
                    else{
                        draw_inimigos(buffer,capangas,eles);
                    }
                    draw_sprite(buffer,chao[0],posicao_mapa,0);
                    draw_churiken(buffer,chao[0],churiken,lancar);
                    draw_hud(buffer,&jogador);
                    morreu(buffer,morte,&jogador);
                    if (jogador.vivo == 0){
                        grava_ranking(ranking,&jogador);
                        if (imprimi == 1){
                            fclose(ranking);
                        }
                    }
                    if (numero_fase == 5){
                        draw_sprite(buffer,vitoria,0,0);
                        grava_ranking(ranking,&jogador);
                        if (imprimi == 1){
                            fclose(ranking);
                        }
                    }
                }
            }
            if (escolha == 2){
                escolha = draw_ranking(buffer,rank_fundo,cursor,efeito);
            }
            ticks--;
            draw_sprite(screen,buffer,0,0);
        }
    }
    destroy_bitmap(buffer);
    destroy_bitmap(oglof);
    destroy_bitmap(capangas);
    destroy_bitmap(chefe);
    destroy_bitmap(fundo);
    destroy_bitmap(chao);
    destroy_bitmap(escolh);
    destroy_bitmap(menu);
    destroy_bitmap(churiken);
    destroy_bitmap(hitbox);
    destroy_bitmap(hitbox_c);
    destroy_sample(efeito2);
    destroy_sample(efeito);
    destroy_midi(musica);

}
END_OF_MAIN();
