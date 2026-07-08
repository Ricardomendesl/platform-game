#ifndef __SQUARE__ 																												//Guardas de inclusão
#define __SQUARE__																												//Guardas de inclusão																										//Quantidade de pixels que um quadrado se move por passo

#include "Joystick.h"																											//Estrutura e procedimentos relacionados ao controle do quadrado (!)
#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>

#define SQUARE_STEP 10																											//Tamanho, em pixels, de um passo do quadrado
#define FRAMES_CORRIDA 10
#define FRAMES_PULO 3
#define FRAMES_ABAIXADO 8


typedef struct {																												//Definição da estrutura de um quadrado
	//unsigned char side;																											//Tamanmho da lateral de um quadrado
	float x;																											//Posição X do centro do quadrado
	float y;																											//Posição Y do centro do quadrado
	float vx;
	float vy;
	unsigned char pulo;
	unsigned char abaixado;
	joystick *control;																											//Elemento de controle do quadrado no jogo (!)	

	//sistema de hp
	int vida;
	int invencivel;
	int escalando;

	//dimensões do personagem
	float largura;
	float altura;
	float direcao; //1 = direita e -1 esquerda

	//sprites do personagem
	ALLEGRO_BITMAP *parado;
	ALLEGRO_BITMAP *andando[FRAMES_CORRIDA];
	ALLEGRO_BITMAP *pulando [FRAMES_PULO];
	ALLEGRO_BITMAP *abaixado_parado;
	ALLEGRO_BITMAP *abaixado_andando [FRAMES_ABAIXADO];

	int frame_atual;
	int tempo_animacao;
	int delay_animacao;

} square;																														//Definição do nome da estrutura

square* square_create(unsigned char side, float x, float y, unsigned short max_x, unsigned short max_y);		//Protótipo da função de criação de um quadrado
//void square_move(square *element, char steps, unsigned char trajectory, unsigned short max_x, unsigned short max_y);			//Protótipo da função de movimentação de um quadrado (!)
void square_destroy(square *element);																							//Protótipo da função de destruição de um quadrado

#endif																															//Guardas de inclusão