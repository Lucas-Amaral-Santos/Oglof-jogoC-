#include<allegro.h>
#include<time.h>

typedef struct personagem{
   float vida;
   float energia;
   float xp;
   float nivel;
}Personagem;

int exit_program = FALSE;

void fecha_programa() {
    exit_program = TRUE;
}

void CriarInimigo(Personagem *inimigo, Personagem *heroi){
   inimigo->nivel = heroi->nivel;
    inimigo->vida = 20*inimigo->nivel;
}

void draw_javali(BITMAP *buffer,BITMAP* javali){
        draw_sprite(buffer,javali,0,0);
}


void fechar_programa(){
    exit_program = TRUE;
}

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

volatile int chu = 0, x = 0,roda = 0,giro = 0, andar = 0, parado = 0, count2 = 0, caindo = 0;
volatile int ine_x = 0;
volatile int gravit = 0, grav_chu = -15;
volatile int anim = 0,ultima_pos = 1;
volatile int ticks;
volatile int pos_oglof_x=20,pos_oglof_y=428;
volatile int pos_churiken_x = 0, pos_churiken_y = 0;
volatile float energia = 100;

void tick_counter(){
    ticks++;
}
END_OF_FUNCTION(tick_counter);

void animacao(int x){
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
            pos_oglof_x += 8;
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
            pos_oglof_x += 8;
            andar = 0;
        }
    }
    if (anim == x+6)
        anim = x;
}
END_OF_FUNCTION(animacao);

int Historia(BITMAP* buffer, BITMAP* cursor){

    BITMAP* escolha = load_bitmap("Bitmaps\\escolha.bmp", NULL);
    draw_sprite(screen, escolha, 0, 0);
    while(!exit_program){
        if(key[KEY_ESC])
            fecha_programa();
        else if(key[KEY_ENTER])
            return 1;

            draw_sprite(buffer, cursor, mouse_x, mouse_y);
    }

}
END_OF_FUNCTION(Historia);

int Menu(BITMAP* buffer, BITMAP* menu, SAMPLE* efeito, BITMAP* cursor, SAMPLE* efeito2){

        draw_sprite(buffer, menu, 0, 0);

        ///           x1  y1    x2   y2
        if(mouse_x > 100 && mouse_x < 250 && mouse_y >200 && mouse_y <250){
            rectfill(buffer, 100, 250, 250, 255, makecol(181, 123, 73));
            if(mouse_b == 1){
                mouse_b = 0;
                rectfill(buffer, 100, 250, 250, 255, makecol(182, 5, 5));
                play_sample(efeito, 255, 128, 2000, FALSE);
                return Historia(buffer, cursor);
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
                fecha_programa();
            }
        }

    draw_sprite(buffer, cursor, mouse_x, mouse_y);
    //show_mouse(buffer);
}
END_OF_FUNCTION(Menu);

int main(){
    ///INICIALIZAÇÃO ALLEGRO
    allegro_init();
    install_timer();
    install_keyboard();
    install_sound(DIGI_AUTODETECT, MIDI_AUTODETECT, NULL);
    install_mouse();
    set_color_depth(32);
    set_gfx_mode(GFX_AUTODETECT_WINDOWED, 800, 600, 0, 0);
    set_window_title("OGLOF'S REVENGE");
    set_close_button_callback(fechar_programa);

    ///INICIANDO TIMERS
    ticks = 0;
    LOCK_FUNCTION(tick_counter);
    LOCK_VARIABLE(ticks);
    install_int_ex(tick_counter,BPS_TO_TIMER(60));

    ///CARREGANDO BITMAPS E MUSICAS DO MENU
    ///SONS
    SAMPLE* efeito = load_sample("Sons\\explosao.wav");
    SAMPLE* efeito2 = load_sample("Sons\\slash.wav");
    MIDI* musica = load_midi("Sons\\Piratas do Caribe.mid");
    play_midi(musica, TRUE);

    ///BITMAPS
    BITMAP* cursor = load_bitmap("Bitmaps\\seta2.bmp", NULL);
    BITMAP* buffer = create_bitmap(SCREEN_W, SCREEN_H);
    BITMAP* menu = load_bitmap("Bitmaps\\zed.bmp", NULL);

    ///CARREGANDO BITMAPS DO JOGO
    BITMAP* slash = load_bitmap("Bitmaps\\slash_d.bmp",NULL);
    BITMAP* lancar[3];
            lancar[0] = load_bitmap("Bitmaps\\anim_chu_d.bmp",NULL);
            lancar[1] = load_bitmap("Bitmaps\\anim_chu_e.bmp",NULL);
    BITMAP* churiken[2];
            churiken[0] = load_bitmap("Bitmaps\\churiken_0.bmp", NULL);
            churiken[1] = load_bitmap("Bitmaps\\churiken_1.bmp", NULL);
    BITMAP* hitbox = load_bitmap("Bitmaps\\hitbox.bmp", NULL);
    BITMAP* oglof[16];
            oglof[0] = load_bitmap("Bitmaps\\oglof_0_d.bmp", NULL);
            oglof[1] = load_bitmap("Bitmaps\\oglof_1_d.bmp",NULL);
            oglof[2] = load_bitmap("Bitmaps\\oglof_2_d.bmp",NULL);
            oglof[3] = load_bitmap("Bitmaps\\oglof_3_d.bmp",NULL);
            oglof[4] = load_bitmap("Bitmaps\\oglof_4_d.bmp",NULL);
            oglof[5] = load_bitmap("Bitmaps\\oglof_5_d.bmp",NULL);
            oglof[6] = load_bitmap("Bitmaps\\oglof_8_d.bmp",NULL);
            oglof[7] = load_bitmap("Bitmaps\\oglof_caindo_d.bmp",NULL);
            oglof[8] = load_bitmap("Bitmaps\\oglof_0_e.bmp",NULL);
            oglof[9] = load_bitmap("Bitmaps\\oglof_1_e.bmp",NULL);
            oglof[10] = load_bitmap("Bitmaps\\oglof_2_e.bmp",NULL);
            oglof[11] = load_bitmap("Bitmaps\\oglof_3_e.bmp",NULL);
            oglof[12] = load_bitmap("Bitmaps\\oglof_4_e.bmp",NULL);
            oglof[13] = load_bitmap("Bitmaps\\oglof_5_e.bmp",NULL);
            oglof[14] = load_bitmap("Bitmaps\\oglof_8_e.bmp",NULL);
            oglof[15] = load_bitmap("Bitmaps\\oglof_caindo_e.bmp",NULL);
    BITMAP* javali[4];
            javali[0] = load_bitmap("BItmaps\\javali_e.bmp", NULL);
    BITMAP* chao[3];
            chao[0] = load_bitmap("Bitmaps\\Chao.bmp",NULL);
            chao[1] = load_bitmap("Bitmaps\\Chao_hori.bmp",NULL);
            chao[2] = load_bitmap("Bitmaps\\Chao_vert.bmp",NULL);
    BITMAP* fundo = load_bitmap("Bitmaps\\Fundo.bmp",NULL);
    int posicao_mapa = 0;

    while(!exit_program)
    {
        ///INPUT
        if(key[KEY_ESC])
            fecha_programa();

        ///DESENHANDO OS BOTOES
        //CINZA DO FUNDO(87, 87, 87)

        ///DESENHANDO GRAFICAMENTE
        int escolha;

        escolha = Menu(buffer, menu, efeito, cursor, efeito2);
        draw_sprite(screen, buffer, 0, 0);
        //clear(buffer);

        if (escolha==1)
            break;
    }
    stop_midi();
    ///FINALIZAÇÃO
    /*
    destroy_midi(musica);
    destroy_sample(efeito);
    destroy_sample(efeito2);
    destroy_bitmap(cursor);
    destroy_bitmap(menu);
    destroy_bitmap(buffer);
    **/


    while (!exit_program){
        if(ticks>0 && !exit_program){
            Personagem javali[3];

            //IMPUTS 20
            if(key[KEY_C]&&chu!=1){
                chu = 1;
                pos_churiken_x = pos_oglof_x +15;
                pos_churiken_y = pos_oglof_y +20;
            }else

            if(key[KEY_LEFT] && pos_oglof_x > 0 && !funcao_colisao(posicao_mapa, 0, chao[2],pos_oglof_x-3,pos_oglof_y,hitbox)){
                pos_oglof_x -= 3;
                andar++;
                ultima_pos = 0;
                if (anim < 8 || anim == 15)
                    anim = 8;

            }else
            if(key[KEY_RIGHT] && !funcao_colisao(posicao_mapa, 0, chao[2],pos_oglof_x+3,pos_oglof_y,hitbox)){
                pos_oglof_x += 3;
                andar++;
                ultima_pos = 1;
                if (anim > 8 || anim == 7)
                    anim = 0;

            }
            if (!funcao_colisao(posicao_mapa,0,chao[1],pos_oglof_x,pos_oglof_y,hitbox)){
                caindo = 1;
                pos_oglof_y += (1+gravit)/3;
                x = (1+gravit)/3;
                if (funcao_colisao(posicao_mapa,0,chao[1],pos_oglof_x,pos_oglof_y,hitbox))
                    pos_oglof_y -= x/2 +3;
                gravit++;
            }else{
                caindo = 0;
                gravit = 0;
                if(key[KEY_UP]){
                    pos_oglof_y--;
                    gravit = -25;
                    caindo = 1;
                    if (funcao_colisao(posicao_mapa,0,chao[1],pos_oglof_x,pos_oglof_y,hitbox)){
                        gravit = 0;
                    }
                }
            }
            if (ultima_pos == 0 ){
                animacao(8);
                if(!key[KEY_LEFT]&&!key[KEY_RIGHT])
                    anim = 14;
                if (caindo == 1)
                    anim = 15;
            }
            else if (ultima_pos == 1){
                animacao(0);
                if(!key[KEY_LEFT]&&!key[KEY_RIGHT])
                    anim = 6;
                if (caindo == 1)
                    anim = 7;
            }


            roda++;
            ticks--;
            if (energia <100)
                energia += 0.2;

            if (pos_oglof_x < 0){
                posicao_mapa += 800;
                pos_oglof_x += 800;
            }
            if (pos_oglof_x > 800){
                posicao_mapa -= 800;
                pos_oglof_x -= 800;
            }
            if (pos_churiken_x>800 || funcao_colisao(posicao_mapa,0,chao[0],pos_churiken_x,pos_churiken_y,churiken[giro]) || pos_churiken_x <0){
                chu = 0;
                grav_chu = -15;
            }
            draw_sprite(buffer,hitbox,pos_oglof_x,pos_oglof_y);
            draw_sprite(buffer,fundo,posicao_mapa,0);
            draw_sprite(buffer,chao[1],posicao_mapa,0);
            draw_sprite(buffer,chao[2],posicao_mapa,0);
            draw_sprite(buffer,chao[0],posicao_mapa,0);
            draw_sprite(buffer,oglof[anim],pos_oglof_x, pos_oglof_y);
            draw_javali(buffer,javali);
            if(key[KEY_V]&&energia>36){
                energia -= 36;
                draw_sprite(buffer,slash,pos_oglof_x+30, pos_oglof_y+20);
            }

            if (chu == 1){
                if (ultima_pos == 1){
                    pos_churiken_x += 15;
                    if (count2<10){
                        draw_sprite(buffer,lancar[0],pos_oglof_x+34, pos_oglof_y+21);
                        count2++;
                    }
                    if (key[KEY_C])
                        count2 = 0;
                }
                else if (ultima_pos == 0){
                    pos_churiken_x -= 15;
                    if (count2<10){
                        draw_sprite(buffer,lancar[1],pos_oglof_x-7, pos_oglof_y+21);
                        count2++;
                    }
                    if (key[KEY_C])
                        count2 = 0;
                    pos_churiken_y += (1+grav_chu)/10;
                    grav_chu ++;
                    if (roda > 5){
                        giro = 1;
                        roda = 0;
                    }else
                    giro = 0;
                }
                draw_sprite(buffer,churiken[giro],pos_churiken_x,pos_churiken_y);
                }
            draw_sprite(screen,buffer,0,0);
        }
    }
    destroy_bitmap(buffer);
    destroy_bitmap(fundo);
    return 0;
}
END_OF_MAIN();
