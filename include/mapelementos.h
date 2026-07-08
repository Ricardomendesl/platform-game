#ifndef __MAP_ELEMETOS__
#define __MAP_ELEMETOS__

#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>

#define MAX_FRAMES_INIMIGO 20


//estrutura das plataformas
typedef struct
{
    float x,y;
    float y_inial;
    float largura, altura;
    int tipo; //1 para plataforna normal e 2 para caixote
    ALLEGRO_BITMAP *sprite;

    float vy;//velocidade do caixote ao cair
    int caindo; //0 parado e 1 caindo

}Plataforma;

//estrutura dos inimigos e obstáculos
typedef struct
{
    float x, y;
    float x_inicial, x_final;
    float velocidade;
    float largura, altura;
    int tipo; //1 = estatico, 3 = inimigo, 5 = escada
    float escala;
    
    //para objetos estaticos
    ALLEGRO_BITMAP *sprite;

    //para objetos móveis
    ALLEGRO_BITMAP *animacao[MAX_FRAMES_INIMIGO];
    int num_frames;
    int frame_atual;
    int tempo_animacao;
    int delay_animacao;

    int estado; //0 = esperando 1 = atacando
    int animacao_terminou;

}Obstaculos;

//funções da plataforma
Plataforma *criar_plataforma (float x, float y, float largura, ALLEGRO_BITMAP *imagem);
void desenhar_plataforma (Plataforma *p, float camera_x);
void destruir_plataforma (Plataforma *p);

//função dos obstaculos
Obstaculos *criar_inimigo (float x, float x_ini, float x_fin, float vel, int num_frames);
Obstaculos *criar_inimigo_complexo(float x, float y, int tipo, int num_frames);
Obstaculos *criar_obstaculo (float x, float y, ALLEGRO_BITMAP *imagem);
void mover_inimigo (Obstaculos *obs);
void desenhar_obstaculo (Obstaculos *obs, float camera_x);
void destruir_obstaculo (Obstaculos *obs);

Obstaculos *criar_escada (float x, float y, ALLEGRO_BITMAP *img);



#endif