#include<stdio.h>
#include<allegro.h>
#include<time.h>
#include<string.h>
#include<locale.h>

typedef struct personagem{
    float vida;
    float energia;
    float xp;
    float nivel;
} Personagem;

int exit_program = FALSE;
//CONTADORES
volatile int andar = 0, ticks, gravi = 0, grav_chu = -15;
//POSICÕES
volatile int posicao_mapa = 0, pos_churiken_x = 0, pos_churiken_y = 0, pos_oglof_x = 20, pos_oglof_y = 428, ultima_pos = 1, ultima_pos_c = 0;
//VETORES
volatile int anim = 0;
//STATUS
volatile float energia = 100;
//SWICHS
volatile int chu = 0, caindo = 0;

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
    draw_sprite(buffer,chao[0],posicao_mapa,0);
}
END_OF_FUNCTION(draw_mapa);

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

void draw_jogador(BITMAP *buffer, BITMAP *oglof[14]){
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
    draw_sprite(buffer,oglof[anim],pos_oglof_x, pos_oglof_y);
}
END_OF_FUNCTION(draw_jogador);

void controles(BITMAP *buffer, BITMAP *chao[3], BITMAP *hitbox){
    if(key[KEY_LEFT]&&!key[KEY_RIGHT]){
        if (pos_oglof_x > 0 && !funcao_colisao(posicao_mapa, 0, chao[2],pos_oglof_x-3,pos_oglof_y,hitbox)){
            pos_oglof_x -= 3;
            andar++;
            ultima_pos = 0;
            if (anim < 8 || anim == 15)
                    anim = 8;
        }
    }
    if(key[KEY_RIGHT]&&!key[KEY_LEFT]){
        if (!funcao_colisao(posicao_mapa, 0, chao[2],pos_oglof_x+3,pos_oglof_y,hitbox)){
            pos_oglof_x += 3;
            andar++;
            ultima_pos = 1;
            if (anim >= 8 || anim == 7)
                    anim = 0;
        }
    }
    if(key[KEY_UP] && caindo == 0){
        pos_oglof_y--;
        gravi = -25;
        caindo = 1;
    }
    if(key[KEY_C] && chu == 0){
        chu = 1;
        pos_churiken_x = pos_oglof_x +15;
        pos_churiken_y = pos_oglof_y +20;
    }
}
END_OF_FUNCTION(controles);

void gravidade(BITMAP *hitbox, BITMAP *chao){
    if(!funcao_colisao(posicao_mapa,0,chao,pos_oglof_x,pos_oglof_y-1,hitbox)&&funcao_colisao(posicao_mapa,0,chao,pos_oglof_x,pos_oglof_y+1,hitbox)){
        caindo = 0;
        gravi = 0;
    }
    else{
        if (!funcao_colisao(posicao_mapa,0,chao,pos_oglof_x,pos_oglof_y,hitbox)){
            caindo = 1;
            pos_oglof_y += (1+gravi)/3;
            gravi++;
        }
        else{
            while (funcao_colisao(posicao_mapa,0,chao,pos_oglof_x,pos_oglof_y,hitbox)){
                pos_oglof_y--;
            }
        }
    }
}
END_OF_FUNCTION(gravidade);

void churiken(BITMAP *buffer, BITMAP *churiken[2]){
    draw_sprite(buffer,churiken[0],pos_churiken_x,pos_churiken_y);
}
END_OF_FUNCTION(churiken);

void mapa_pass(){
    if (pos_oglof_x < 0){
        posicao_mapa += 800;
        pos_oglof_x += 800;
        }
    if (pos_oglof_x > 800){
        posicao_mapa -= 800;
        pos_oglof_x -= 800;
    }
}
END_OF_FUNCTION(mapa_pass);

void MostrarAtributos(BITMAP *buffer, Personagem *oglofPersonagem){
        clear(buffer);

        textprintf_ex(screen, font, 50, 50, makecol(255, 255, 255), -1, "HP: %.1f", oglofPersonagem->vida);
        textprintf_ex(screen, font, 50, 75, makecol(255, 255, 255), -1, "Energia: %.1f", oglofPersonagem->energia);
        textprintf_ex(screen, font, 200, 75, makecol(255, 255, 255), -1, "XP: %.1f", oglofPersonagem->xp);
        textprintf_ex(screen, font, 200, 50, makecol(255, 255, 255), -1, "Nivel: %.1f", oglofPersonagem->nivel);
}

void Ranking(BITMAP *buffer){
    clear(screen);
    draw_sprite(buffer, screen, 0, 0);

    setlocale(LC_ALL,"");
    char *str = (char *) malloc(50*sizeof(char));
    FILE *rank = fopen("Arquivos\\Ranking.txt", "r");
    float num;

    while(fgets(str, sizeof(str), rank) != NULL){
        while(fscanf(rank, "%f", &num) == 1)
            textprintf_ex(screen, font, 300, 400, makecol(255, 255, 255), -1, "%.1f ", num);

     }
    fclose(rank);

    while(1){
            if(key[KEY_ENTER])
                break;
        }
        clear(screen);

}

/*
void Historia(BITMAP *buffer){
    clear(screen);
    char *frase = (char*) malloc(100*sizeof(char));
    FILE *dialogo = fopen("Arquivos\\Historia.txt ", "r");

    if(dialogo==NULL)
        textout(screen, font, "ERRO", 400, 400, makecol(255, 255, 255));

    fgets(frase, sizeof(frase), dialogo);

    while(!key[KEY_ENTER]){
         if(key[KEY_ESC])
            exit_program = FALSE;
        //void textout(BITMAP *bmp, FONT *f, unsigned char *s, int x, int y, int color)
        textout(screen, font, frase, 400, 400, makecol(255, 255, 255));
    }

    fclose(dialogo);
}
END_OF_FUNCTION(Historia);
*/

void TipoPersonagem2(Personagem *op2){
    op2->vida=10;
    op2->energia=5;
    op2->xp=0;
    op2->nivel=1;
    return;
}

void TipoPersonagem1(Personagem *op2){
    op2->vida=5.0;
    op2->energia=10.0;
    op2->xp=0.0;
    op2->nivel=1.0;
     return;
}

void EscolhaPersonagem(BITMAP* buffer, BITMAP *escolha, BITMAP* cursor, SAMPLE *efeito, Personagem *oglof){
    while(!exit_program){
          draw_sprite(buffer, escolha, 0, 0);
          draw_sprite(screen, buffer, 0, 0);

        if(key[KEY_ESC])
            fechar_programa();

        if(mouse_x > 0 && mouse_x < 227 && mouse_y >0 && mouse_y <413){
                rect(screen, 0, 0, 227 , 413, makecol(181, 123, 73));
            if(mouse_b == 1){
                mouse_b = 0;
                play_sample(efeito, 255, 128, 2000, FALSE);
                TipoPersonagem1(oglof);
                 return;
            }
        }
         if(mouse_x > 577 && mouse_x < 800 && mouse_y >0 && mouse_y <418){
            rect(screen, 577, 1, 799, 418, makecol(181, 123, 73));
            if(mouse_b == 1){
                mouse_b = 0;
                play_sample(efeito, 255, 128, 2000, FALSE);
               TipoPersonagem2(oglof);
                return;
            }
         }
        clear_bitmap(buffer);

        draw_sprite(screen, cursor, mouse_x, mouse_y);


    }//END_OF_WHILE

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
                Ranking(buffer);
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

    //show_mouse(buffer);
}
END_OF_FUNCTION(Menu);

int main(){
    ///INICIALIZAÇÃO ALLEGRO
    allegro_init();
    install_timer();
    install_keyboard();
    install_sound(DIGI_AUTODETECT, MIDI_AUTODETECT, NULL);
    set_color_depth(32);
    install_mouse();
    set_gfx_mode(GFX_AUTODETECT_WINDOWED, 800, 600, 0, 0);
    set_window_title("OGLOF`S REVENGE");
    set_close_button_callback(fechar_programa);

    ///INICIANDO TIMERS
    ticks = 0;
    LOCK_FUNCTION(tick_counter);
    LOCK_VARIABLE(ticks);
    install_int_ex(tick_counter,BPS_TO_TIMER(60));

    ///ESTRUTURA DO PERSONAGEM
    Personagem oglofPersonagem;
    Personagem *poglofPersonagem = &oglofPersonagem;

        ///CARREGANDO BITMAPS E MUSICAS DO MENU
    ///SONS
    SAMPLE* efeito = load_sample("Sons\\explosao.wav");
    SAMPLE* efeito2 = load_sample("Sons\\slash.wav");
    MIDI* musica = load_midi("Sons\\Piratas do Caribe.mid");
    play_midi(musica, TRUE);

    ///BITMAPS
    BITMAP* escolha = load_bitmap("Bitmaps\\escolha.bmp", NULL);
    BITMAP* buffer = create_bitmap(SCREEN_W, SCREEN_H);
    BITMAP* cursor = load_bitmap("Bitmaps\\seta2.bmp", NULL);
    BITMAP* menu = load_bitmap("Bitmaps\\zed.bmp", NULL);

        ///CARREGANDO BITMAPS E MUSICAS DO JOCx
    ///CARREGAMENTO MUSICA DO JOGO
    MIDI* trilhajogo = load_midi("Sons\\Plague.mid");
    ///CARREGANDO BITMAPS
    BITMAP* lancar[3];
            lancar[0] = load_bitmap("Bitmaps\\anim_chu_d.bmp",NULL);
            lancar[1] = load_bitmap("Bitmaps\\anim_chu_e.bmp",NULL);
    BITMAP* churiken[2];
            churiken[0] = load_bitmap("Bitmaps\\churiken_0.bmp", NULL);
            churiken[1] = load_bitmap("Bitmaps\\churiken_1.bmp", NULL);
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
    BITMAP* chao[3];
            chao[0] = load_bitmap("Bitmaps\\Chao.bmp",NULL);
            chao[1] = load_bitmap("Bitmaps\\Chao_hori.bmp",NULL);
            chao[2] = load_bitmap("Bitmaps\\Chao_vert.bmp",NULL);
    BITMAP* slash = load_bitmap("Bitmaps\\slash_d.bmp",NULL);
    BITMAP* fundo = load_bitmap("Bitmaps\\Fundo.bmp",NULL);
    BITMAP* hitbox = load_bitmap("Bitmaps\\hitbox.bmp", NULL);

    ///WHILE DO MENU
    while(!exit_program){
        int escolha;
        escolha = Menu(buffer, menu, efeito, cursor, efeito2);
        draw_sprite(screen, buffer, 0, 0);
        if(escolha==1)
            break;
        else if(escolha==2){
            ///FUNCAO Ranking
            continue;
        }
    }
    EscolhaPersonagem(buffer,  escolha, cursor, efeito, poglofPersonagem);
    //Esta Funcao Retorna a estrutura de oglof com os seus atributos preenchidos

    stop_midi();

    play_midi(trilhajogo, TRUE);
    while (!exit_program){

        MostrarAtributos(buffer, &oglofPersonagem);
        //MostrarAtributos(oglofPersonagem);

        if(key[KEY_ESC])
            fechar_programa();

        if(ticks>0 && !exit_program){
            gravidade(hitbox,chao[1]);
            controles(buffer, chao, hitbox);
            mapa_pass();
            draw_mapa(buffer,fundo,chao);
            draw_jogador(buffer,oglof);
            draw_sprite(screen,buffer,0,0);
            ticks--;
        }
    }
}
END_OF_MAIN();
