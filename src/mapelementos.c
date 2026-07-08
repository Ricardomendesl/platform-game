#include "mapelementos.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

//---------Plataformas---------------
Plataforma* criar_plataforma(float x, float y, float largura, ALLEGRO_BITMAP *img) 
{
    Plataforma *p = malloc (sizeof (Plataforma));
    if (p != NULL)
    {
        p->x = x;
        p->y = y;
        p->y_inial = y;
        p->largura = largura;
        p->sprite = img;
        p->altura = al_get_bitmap_height (img);
        p->tipo = 1;
        p->vy = 0;
        p->caindo = 0;
        int largura_sprite = al_get_bitmap_width (img);
        int quant_blocos = (int)(largura/largura_sprite);
        p->largura = quant_blocos*largura_sprite;
    }

    return p;

}

void desenhar_plataforma (Plataforma *p, float camera_x)
{
    if (!p || !p->sprite)
    return;

    //calculo dos blocos de imagem cabem na largura passada
    int largura_sprite = al_get_bitmap_width (p->sprite);
    int quantidade_blocos = (int)(p->largura/largura_sprite);

    for (int i = 0; i < quantidade_blocos; i++)
    {
        //posicao no mundo = p->x + (i*largura_sprite)
        //posicao na tela = (posicao no mundo) - camera_x
        float pos_x = (p->x + (i * largura_sprite)) - camera_x;

        al_draw_bitmap (p->sprite, pos_x, p->y, 0);
    }
    
}

void destruir_plataforma (Plataforma *p)
{
    if (p) free(p);
}

//---------Obstaculos e inimigos
Obstaculos *criar_inimigo (float x, float x_ini, float x_fin, float vel, int num_frames)
{
    Obstaculos *obs = malloc (sizeof (Obstaculos));
    if (obs != NULL)
    {
        obs->x = x;
        obs->y = 0;
        obs->x_inicial = x_ini;
        obs->x_final = x_fin;
        obs->velocidade = vel;
        obs->tipo = 3;
        obs->escala = 1.0;

        //animação do inimigo
        obs->num_frames = num_frames;
        obs->frame_atual = 0;
        obs->tempo_animacao = 0;
        obs->delay_animacao = 5;

        for (int i = 0; i < MAX_FRAMES_INIMIGO; i++)
            obs->animacao[i] = NULL;
        
    }
    return obs;
}

Obstaculos *criar_obstaculo (float x, float y, ALLEGRO_BITMAP *imagem)
{
    Obstaculos *obs = malloc (sizeof (Obstaculos));
    if (obs != NULL)
    {
        obs->x = x;
        obs->y = y;
        obs->velocidade = 0;
        obs->tipo = 1;
        obs->sprite = imagem;
        obs->escala = 1.0;
        obs->estado = 0;
        obs->animacao_terminou = 0;
        obs->largura = al_get_bitmap_width (imagem);
        obs->altura = al_get_bitmap_height (imagem);
    }
    return obs;
}

Obstaculos *criar_inimigo_complexo(float x, float y, int tipo, int num_frames)
{
    Obstaculos *obs = malloc(sizeof(Obstaculos));
    if (obs)
    {
        obs->x = x;
        obs->y = y;
        obs->velocidade = 0;
        obs->tipo = tipo;
        obs->escala = 1.0;
        obs->num_frames = num_frames;
        obs->frame_atual = 0;
        obs->tempo_animacao = 0;
        obs->delay_animacao = 5;
        obs->estado = 0;
        obs->animacao_terminou = 0;
        for(int i=0; i<MAX_FRAMES_INIMIGO; i++) obs->animacao[i] = NULL;
    }
    return obs;
}

void mover_inimigo (Obstaculos *obs)
{
    if (obs->tipo == 3)
    {
        obs->x += obs->velocidade;

        //patrulha
        if (obs->x >= obs->x_final)
        {
            obs->x = obs->x_final;
            //força ficar negativo
            obs->velocidade = -fabs(obs->velocidade);
        }
        else if (obs->x <= obs->x_inicial)
        {
            obs->x = obs->x_inicial;
            obs->velocidade = fabs(obs->velocidade);
        }

        //troca de frames
        obs->tempo_animacao++;
        if (obs->tempo_animacao >= obs->delay_animacao)
        {
            obs->frame_atual++;
            if(obs->frame_atual >= obs->num_frames)
                obs->frame_atual = 0;
        
            obs->tempo_animacao = 0;
        }
        
    }
   else if (obs->tipo == 4 || obs->tipo == 5) 
   {     
        //só ativa se estiver ativado (estado 1) e não terminou
        if (obs->estado == 1 && obs->animacao_terminou == 0) 
        {    
            obs->tempo_animacao++;
            if (obs->tempo_animacao >= obs->delay_animacao) 
            {
                obs->frame_atual++;
                
                if (obs->frame_atual >= obs->num_frames) 
                {    
                    if (obs->tipo == 4) 
                    {
                        obs->animacao_terminou = 1; 
                        obs->frame_atual = obs->num_frames - 1;
                    }
                    else if (obs->tipo == 5) 
                    {
                        obs->estado = 0; 
                        obs->frame_atual = 0;
                    }
                }
                obs->tempo_animacao = 0;
            }
        }
    }
}

void desenhar_obstaculo (Obstaculos *obs, float camera_x)
{
    if (!obs)return;

    int direcao = 0;
    float escala = obs->escala;

    ALLEGRO_BITMAP *img_atual = NULL;

    //adicionando os sprites a img_atual
    if ((obs->tipo == 1 || obs->tipo == 6) && obs->sprite)
    {
        img_atual = obs->sprite;
    }
    else if (obs->tipo == 3 || obs->tipo == 4 || obs->tipo == 5) 
    {
        if(obs->frame_atual >= 0 && obs->frame_atual < MAX_FRAMES_INIMIGO) 
        {
            img_atual = obs->animacao[obs->frame_atual];
        }
    }
    
    if (img_atual)
    {
        float sprite_largura = al_get_bitmap_width(img_atual);
        float sprite_altura = al_get_bitmap_height(img_atual);

        //recalculando o tamanho
        float novo_sprite_largura = sprite_largura * escala;
        float novo_sprite_altura = sprite_altura * escala;

        //posição na tela
        float pos_x = (obs->x - camera_x) - (novo_sprite_largura/2.0);
        float pos_y = obs->y;

        //caso inimigo de patrulha
        if (obs->tipo == 3 && obs->velocidade > 0)
            direcao = ALLEGRO_FLIP_HORIZONTAL;
        
        al_draw_scaled_bitmap(img_atual, 
            0, 0, sprite_largura, sprite_altura, // origem
            pos_x, pos_y,                        // destino x, y
            novo_sprite_largura, novo_sprite_altura, // destino largura, altura
            direcao);
        
    }
    
}

Obstaculos *criar_escada (float x, float y, ALLEGRO_BITMAP *img)
{
    Obstaculos *obs = malloc (sizeof (Obstaculos));

    if (obs != NULL)
    {
        obs->x = x;
        obs->y = y;
        obs->tipo = 6;
        obs->velocidade = 0;
        obs->sprite = img;
        obs->estado = 0;
        obs->animacao_terminou = 0;
        obs->escala = 1.0;

        obs->largura = al_get_bitmap_width (img);
        obs->altura = al_get_bitmap_height(img);
    }
    return obs;    
}



void destruir_obstaculo (Obstaculos *obs)
{
    if (obs)
        free (obs);
}