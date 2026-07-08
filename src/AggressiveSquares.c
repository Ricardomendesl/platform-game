//Compilação: // gcc AggressiveSquares.c mapelementos.c Square.c Joystick.c -o AS $(pkg-config allegro-5 allegro_main-5 allegro_font-5 allegro_primitives-5 allegro_image-5 --libs --cflags)

#include <allegro5/allegro5.h>																																											//Biblioteca base do Allegro
#include <allegro5/allegro_font.h>																																										//Biblioteca de fontes do Allegro
#include <allegro5/allegro_primitives.h>	
#include <allegro5/allegro_image.h>																																							//Biblioteca de figuras básicas
#include "Square.h"
#include "mapelementos.h"
#include <stdio.h>																																														//Inclusão da biblioteca de quadrados
#include <math.h>

#define X_SCREEN 920																																													//Definição do tamanho da tela em pixels no eixo x
#define Y_SCREEN 520																																													//Definição do tamanho da tela em pixels no eixo y
#define GRAVIDADE 0.5
#define VELOVIDADE 4.0
#define FORCA_PULO -7.0
#define CHAO_Y 480
#define MAX_PLATAFOMRAS 100
#define MAX_OBSTACULOS 100
#define FIM_DE_JOGO_X 2650
#define FIM_DE_JOGO_Y 300

enum Tela
{
	MENU,
	JOGANDO,
	VITORIA,
	GAMEOVER
};

// Em AggressiveSquares.c

void movimentacao(square *player, Plataforma *plataformas[], int quant_plat)
{
    
    if (player->control->left)
	{
        player->vx = -VELOVIDADE;
        player->direcao = -1;
    }
    else if (player->control->right) 
	{
        player->vx = VELOVIDADE;
        player->direcao = 1;
    }
    else
        player->vx = 0;


    //movimento em x
    player->x += player->vx;

    //hitbox do jogador para colisão lateral
    float p_esq = player->x - player->largura/4.0;
    float p_dir = player->x + player->largura/4.0;
    float p_topo_X = player->y - player->altura/2.0 + 10; // +10 para não bater a cabeça na quina
    float p_baixo_X = player->y + player->altura/2.0 - 10; // -10 para não bater o pé no chão e travar

    for (int i = 0; i < quant_plat; i++) 
	{
        Plataforma *plat = plataformas[i];

        // checa as laterias do caixote
        if (plat->tipo == 2) 
		{ 
            float plat_esq = plat->x;
            float plat_dir = plat->x + plat->largura;
            float plat_topo = plat->y;
            float plat_baixo = plat->y + plat->altura;

            if (p_dir > plat_esq && p_esq < plat_dir && p_baixo_X > plat_topo && p_topo_X < plat_baixo)
			{
                //se bater na esquerda
                if (player->vx > 0)
                    player->x = plat_esq - player->largura/4.0 - 1; 
                //se bater na direita
                else if (player->vx < 0)
                    player->x = plat_dir + player->largura/4.0 + 1;
                
					player->vx = 0;
            }
        }
    }

    //limites do mundo
    if (player->x - player->largura / 2.0 < 0) player->x = player->largura / 2.0;
    if (player->x + player->largura / 2.0 > 2700) player->x = 2700 - player->largura/2.0;

	if (player->escalando == 1) 
    {
		//desativa a gravidade
        player->vy = 0;
        
        if (player->control->up)
            player->vy = -3.0; 
        else if (player->control->down)
            player->vy = 3.0; 
    }
    else 
        player->vy += GRAVIDADE;
	
    player->y += player->vy;

	//colisão com chão e plataforma
    int no_chao = 0;
    float player_bottom = player->y + player->altura / 2.0;

    //chão
    if (player_bottom > CHAO_Y)
	{
        player->y = CHAO_Y - player->altura / 2.0;
        player->vy = 0;
        player->pulo = 1;
        no_chao = 1;
    }

	//plataforma
    if (player->vy >= 0) 
	{
        
        float p_pe = player->y + player->altura/2.0;
        float p_esq_Y = player->x - player->largura/6.0; 
        float p_dir_Y = player->x + player->largura/6.0;

        for (int i = 0; i < quant_plat; i++) 
		{
            Plataforma *plat = plataformas[i];
            
            float plat_esq = plat->x;
            float plat_dir = plat->x + plat->largura;
            float plat_topo = plat->y;

            //verifica se os pés cruzaram o topo e se está dentro da plataforma
            // +16 é o maximo para não cair rápido
            if (p_pe >= plat_topo - 5.0 && p_pe <= plat_topo + 16 && 
                p_dir_Y >= plat_esq && p_esq_Y <= plat_dir) 
            {
				//gruda no topo
				player->y = plat_topo - player->altura/2.0;

				//jogador cai na mesma velocidade do caixote
				if (plat->tipo == 2 && plat->caindo == 1)
					player->vy = plat->vy;
				else
					player->vy = 0;
                player->pulo = 1;
                no_chao = 1;

				//caso seja o caixote, aciona o estado caindo
				if (plat->tipo == 2)
					plat->caindo = 1;
            }
        }
    }

    if (!no_chao)
        player->pulo = 0;
}

/*=================================================================*/


int main(){

	al_init();																																															//Faz a preparação de requisitos da biblioteca Allegro
	al_init_primitives_addon();																																											//Faz a inicialização dos addons das imagens básicas
	
	al_init_image_addon(); 																																												// Inicializa o addon para carregar as imagens.

	al_install_keyboard();																																												//Habilita a entrada via teclado (eventos de teclado), no programa

	//fontes para escrever na tela
	al_init_font_addon();

	ALLEGRO_TIMER* timer = al_create_timer(1.0 / 30.0);																																					//Cria o relógio do jogo; isso indica quantas atualizações serão realizadas por segundo (30, neste caso)
	ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();																																				//Cria a fila de eventos; todos os eventos (programação orientada a eventos) 
	ALLEGRO_FONT* font = al_create_builtin_font();																																						//Carrega uma fonte padrão para escrever na tela (é bitmap, mas também suporta adicionar fontes ttf)
	ALLEGRO_DISPLAY* disp = al_create_display(X_SCREEN, Y_SCREEN);																																		//Cria uma janela para o programa, define a largura (x) e a altura (y) da tela em píxeis (320x320, neste caso)
	ALLEGRO_BITMAP *background_image = NULL;																																							//Carrega uma imagem de fundo
	ALLEGRO_BITMAP *background_menu = NULL;
	ALLEGRO_BITMAP *background_vitoria = NULL;
	ALLEGRO_BITMAP *portal = NULL;

	ALLEGRO_BITMAP *img_caixote = al_load_bitmap ("sprites_uso/caixote.png");
	ALLEGRO_BITMAP *img_espinho = al_load_bitmap ("sprites_uso/espinhos.png");
	ALLEGRO_BITMAP *img_chao = al_load_bitmap ("sprites_uso/chao.png");
	ALLEGRO_BITMAP *img_plataforma = al_load_bitmap ("sprites_uso/plataforma.png");
	ALLEGRO_BITMAP *img_escada = al_load_bitmap ("sprites_uso/escada.png");
	ALLEGRO_BITMAP *sprites_fogowalker [MAX_FRAMES_INIMIGO];
	ALLEGRO_BITMAP *sprites_fogobola [MAX_FRAMES_INIMIGO];
	ALLEGRO_BITMAP *sprites_morcego [MAX_FRAMES_INIMIGO];
	ALLEGRO_BITMAP *sprites_bomba [MAX_FRAMES_INIMIGO];
	ALLEGRO_BITMAP *sprites_monstro [MAX_FRAMES_INIMIGO];

	int quant_frames_fogowalker = 4;
	char nome[50];
	for (int i = 0; i < quant_frames_fogowalker; i++)
	{
		sprintf (nome, "sprites_uso/foguito%d.png", i);
		sprites_fogowalker [i] = al_load_bitmap(nome);
		if (!sprites_fogowalker[i])
		{
			printf ("Erro ao carregar imagem\n");
			return -1;
		}
	}

	int quant_frames_fogobola = 8;
	for (int i = 0; i < quant_frames_fogobola; i++)
	{
		sprintf (nome, "sprites_uso/fogobola%d.png", i);
		sprites_fogobola [i] = al_load_bitmap(nome);
		if (!sprites_fogobola[i])
		{
			printf ("Erro ao carregar imagem\n");
			return -1;
		}
	}

	int quant_frames_morcego = 4;
	for (int i = 0; i < quant_frames_morcego; i++)
	{
		sprintf (nome, "sprites_uso/morcego%d.png", i);
		sprites_morcego [i] = al_load_bitmap(nome);
		if (!sprites_morcego[i])
		{
			printf ("Erro ao carregar imagem\n");
			return -1;
		}
	}

	int quant_frames_bomba = 16;
	for (int i = 0; i < quant_frames_bomba; i++)
	{
		sprintf (nome, "sprites_uso/bomba%d.png", i);
		sprites_bomba [i] = al_load_bitmap(nome);
		if (!sprites_bomba[i])
		{
			printf ("Erro ao carregar imagem\n");
			return -1;
		}
	}

	int quant_frames_mostro = 17;
	for (int i = 0; i < quant_frames_mostro; i++)
	{
		sprintf (nome, "sprites_uso/monstro%d.png", i);
		sprites_monstro [i] = al_load_bitmap(nome);
		if (!sprites_monstro[i])
		{
			printf ("Erro ao carregar imagem\n");
			return -1;
		}
	}

	//verificação caso dê errado as imagens carregadas
	if (!img_caixote || !img_espinho || !img_plataforma || !img_chao)
		return -1;

	Obstaculos *vet_obstaculos [MAX_OBSTACULOS];
	int quant_obs = 0;

	/*================================ espinhos ===========================================*/

	int espinhos_setor_1 = 50;
	for (int i = 0; i < espinhos_setor_1; i++)
		vet_obstaculos[quant_obs++] = criar_obstaculo (210+(espinhos_setor_1*i), 460, img_espinho);

	/*=================================== escadas ========================================*/
	
	Obstaculos *escada = criar_escada (1320, 420, img_escada);
	escada->escala = 0.1;

	Obstaculos *escada1 = criar_escada (1500, 420, img_escada);
	escada1->escala = 0.1;

	Obstaculos *escada2 = criar_escada (1950, 420, img_escada);
	escada2->escala = 0.1;

	//===========================craição de inimigos===============================
	
	//===========================fogo walker=======================================

	//primeira plataforma
	Obstaculos *fogo_grande = criar_inimigo(210, 210, 350, 2.0, quant_frames_fogowalker);
	fogo_grande->escala = 0.3;
	//atribui as imagens carregadas ao inimigo
	for (int i = 0; i < quant_frames_fogowalker; i++)
		fogo_grande->animacao[i] = sprites_fogowalker[i];


	Obstaculos *fogo_grande1 = criar_inimigo(1650, 1950, 2090, 4.5, quant_frames_fogowalker);
	fogo_grande1->escala = 0.3;
	for (int i = 0; i < quant_frames_fogowalker; i++)
		fogo_grande1->animacao[i] = sprites_fogowalker[i];
	
	//=================================fogo bola=========================================
	
	//segunda plataforma 
	Obstaculos *fogo_bola = criar_inimigo(450, 450, 590, 3.0, quant_frames_fogobola);
	fogo_bola->escala = 0.3;
	for (int i = 0; i < quant_frames_fogobola; i++)
		fogo_bola->animacao[i] = sprites_fogobola[i];
	
	//==================================morcego===================================
	
	//terceira plataforma
	Obstaculos *morcego = criar_inimigo(650, 670, 810, 3.5, quant_frames_morcego);
	for (int i = 0; i < quant_frames_morcego; i++)
		morcego->animacao[i] = sprites_morcego[i];
	
	//plataforma 12
	Obstaculos *morcego1 = criar_inimigo(1950, 1950, 2090, 3.5, quant_frames_morcego);
	for (int i = 0; i < quant_frames_morcego; i++)
		morcego1->animacao[i] = sprites_morcego[i];
	
	//=================================bomba========================================
	
	//quarta plataforma
	Obstaculos *bomba = criar_inimigo_complexo(1000, 400, 4, quant_frames_bomba);
	bomba->escala = 0.2;
	bomba->delay_animacao = 2;
	for(int i=0; i < quant_frames_bomba; i++) 
		bomba->animacao[i] = sprites_bomba[i];
	vet_obstaculos[quant_obs++] = bomba;

	//===================================mostro=========================================

	//quinta plataforma
	Obstaculos *monstro = criar_inimigo_complexo(1250, 300, 5, quant_frames_mostro);
	monstro->escala = 0.2;
	monstro->delay_animacao = 5;
	for(int i=0; i < quant_frames_mostro; i++) 
		monstro->animacao[i] = sprites_monstro[i];
	vet_obstaculos[quant_obs++] = monstro;

	//definindo as dimensões a partir do primeiro frame
	float largura_original;
    float altura_original;
	
	//======================ajustado dimensões========================================

	//====================para fogo walker=============================
	largura_original = al_get_bitmap_width(sprites_fogowalker[0]);
	altura_original = al_get_bitmap_height(sprites_fogowalker[0]);
	vet_obstaculos[quant_obs++] = fogo_grande;
	//para hitbox
	fogo_grande->largura = largura_original * fogo_grande->escala;
    fogo_grande->altura = altura_original * fogo_grande->escala;
	fogo_grande->y = 430 - fogo_grande->altura;

	largura_original = al_get_bitmap_width(sprites_fogowalker[0]);
	altura_original = al_get_bitmap_height(sprites_fogowalker[0]);
	vet_obstaculos[quant_obs++] = fogo_grande1;
	fogo_grande1->largura = largura_original * fogo_grande1->escala;
    fogo_grande1->altura = altura_original * fogo_grande1->escala;
	fogo_grande1->y = 420 - fogo_grande1->altura;
	
	//======================para fogo bola============================
	largura_original = al_get_bitmap_width(sprites_fogobola[0]);
	altura_original = al_get_bitmap_height(sprites_fogobola[0]);
	vet_obstaculos [quant_obs++] = fogo_bola;
	fogo_bola->largura = largura_original * fogo_bola->escala;
    fogo_bola->altura = altura_original * fogo_bola->escala;
	fogo_bola->y = 400 - fogo_bola->altura;

	//========================para morcego============================
	largura_original = al_get_bitmap_width(sprites_morcego[0]);
	altura_original = al_get_bitmap_height(sprites_morcego[0]);
	vet_obstaculos [quant_obs++] = morcego;
	morcego->largura = largura_original;
    morcego->altura = altura_original;
	morcego->y = 320 - morcego->altura;

	//para morcego1
	largura_original = al_get_bitmap_width(sprites_morcego[0]);
	altura_original = al_get_bitmap_height(sprites_morcego[0]);
	vet_obstaculos [quant_obs++] = morcego1;
	morcego1->largura = largura_original;
    morcego1->altura = altura_original;
	morcego1->y = 275 - morcego1->altura;

	//=========================para bomba===============================
	largura_original = al_get_bitmap_width(sprites_bomba[0]);
	altura_original = al_get_bitmap_height(sprites_bomba[0]);
	vet_obstaculos [quant_obs++] = bomba;
	bomba->largura = largura_original * bomba->escala;
    bomba->altura = altura_original * bomba->escala;
	bomba->y = 400 - bomba->altura;

	//==========================para monstro=============================
	largura_original = al_get_bitmap_width(sprites_monstro[0]);
	altura_original = al_get_bitmap_height(sprites_monstro[0]);
	vet_obstaculos [quant_obs++] = monstro;
	monstro->largura = largura_original * monstro->escala;
    monstro->altura = altura_original * monstro->escala;
	monstro->y = 400 - bomba->altura;

	//============================para escada===============================
	largura_original = al_get_bitmap_width(img_escada);
	altura_original = al_get_bitmap_height(img_escada);
	vet_obstaculos [quant_obs++] = escada;
	escada->largura = largura_original * escada->escala;
    escada->altura = altura_original * escada->escala;
	escada->y = 320 - bomba->altura;

	//para escada 1
	largura_original = al_get_bitmap_width(img_escada);
	altura_original = al_get_bitmap_height(img_escada);
	vet_obstaculos [quant_obs++] = escada1;
	escada1->largura = largura_original * escada1->escala;
    escada1->altura = altura_original * escada1->escala;
	escada1->y = 320 - bomba->altura;

	//para escada 2
	largura_original = al_get_bitmap_width(img_escada);
	altura_original = al_get_bitmap_height(img_escada);
	vet_obstaculos [quant_obs++] = escada2;
	escada2->largura = largura_original * escada2->escala;
    escada2->altura = altura_original * escada2->escala;
	escada2->y = 320 - bomba->altura;

	al_register_event_source(queue, al_get_keyboard_event_source());																																	//Indica que eventos de teclado serão inseridos na nossa fila de eventos
	al_register_event_source(queue, al_get_display_event_source(disp));																																	//Indica que eventos de tela serão inseridos na nossa fila de eventos
	al_register_event_source(queue, al_get_timer_event_source(timer));																																	//Indica que eventos de relógio serão inseridos na nossa fila de eventos

/*==================== PLAYER ==========================================*/

//criação do jogador
//INICIAL X = 100.0 Y = 470 | metade 900.0, 390
	square* player_1 = square_create(20, 100.0, 470.0, X_SCREEN, Y_SCREEN);																															//Cria o quadrado do primeiro jogador
	if (!player_1) return 1;																																																			//Verificação de erro na criação do quadrado do primeiro jogador																																										//Verificação de erro na criação do quadrado do segundo jogador


	//sistema de hp
	player_1->vida = 3;
	player_1->invencivel = 0;


	//controle das variações dos frames
	player_1->frame_atual = 0;
	player_1->tempo_animacao = 0;
	player_1->delay_animacao = 2;
	
	//carregando os sprites do jogador correndo
	char nome_arquivo[50];
	for (int i = 0; i < FRAMES_CORRIDA; i++)
	{
		sprintf (nome_arquivo, "sprites_uso/correndo%d.png", i);;
		player_1->andando[i] = al_load_bitmap(nome_arquivo);
		if (!player_1->andando[i])
		{
			printf("Erro ao carregar %s\n", nome_arquivo);
			return -1;
		}
	}

	//carregando srpite do jogador pulando
	for (int i = 0; i < FRAMES_PULO; i++)
	{
		sprintf (nome_arquivo, "sprites_uso/pulo%d.png", i);;
		player_1->pulando[i] = al_load_bitmap(nome_arquivo);
		if (!player_1->pulando[i])
		{
			printf("Erro ao carregar %s\n", nome_arquivo);
			return -1;
		}
	}

	player_1->parado = al_load_bitmap("sprites_uso/parado.png");

	//carregando srpite do jogador pulando
	for (int i = 0; i < FRAMES_ABAIXADO; i++)
	{
		sprintf (nome_arquivo, "sprites_uso/abaixado%d.png", i);;
		player_1->abaixado_andando[i] = al_load_bitmap(nome_arquivo);
		if (!player_1->abaixado_andando[i])
		{
			printf("Erro ao carregar %s\n", nome_arquivo);
			return -1;
		}
	}

	player_1->abaixado_parado = al_load_bitmap("sprites_uso/abaixado.png");

	//definindo a física do jogador
	player_1->largura = al_get_bitmap_width (player_1->parado);
	player_1->altura = al_get_bitmap_height (player_1->parado);


/*========================PLATAFORMAS===========================================*/

	Plataforma *vet_plataforma [MAX_PLATAFOMRAS];

	int quant_plat = 0;
	//int quant_obs = 0;

	vet_plataforma[quant_plat++] = criar_plataforma(200, 430, 200, img_plataforma);
	vet_plataforma[quant_plat++] = criar_plataforma(450, 400, 200, img_plataforma);
	vet_plataforma[quant_plat++] = criar_plataforma(650, 350, 200, img_plataforma);
	vet_plataforma[quant_plat++] = criar_plataforma(900, 400, 200, img_plataforma);
	vet_plataforma[quant_plat++] = criar_plataforma(1150, 420, 200, img_plataforma);
	vet_plataforma[quant_plat++] = criar_plataforma(1320, 300, 200, img_plataforma);

	int largura_caixote = al_get_bitmap_width(img_caixote);
    vet_plataforma[quant_plat] = criar_plataforma(1550, 250, largura_caixote, img_caixote);
    vet_plataforma[quant_plat]->tipo = 2;     
    quant_plat++;

	largura_caixote = al_get_bitmap_width(img_caixote);
    vet_plataforma[quant_plat] = criar_plataforma(1650, 200, largura_caixote, img_caixote);
    vet_plataforma[quant_plat]->tipo = 2;     
    quant_plat++;

	largura_caixote = al_get_bitmap_width(img_caixote);
    vet_plataforma[quant_plat] = criar_plataforma(1750, 150, largura_caixote, img_caixote);
    vet_plataforma[quant_plat]->tipo = 2;     
    quant_plat++;

	vet_plataforma[quant_plat++] = criar_plataforma(1500, 420, 200, img_plataforma);
	vet_plataforma[quant_plat++] = criar_plataforma(1950, 300, 200, img_plataforma);

	largura_caixote = al_get_bitmap_width(img_caixote);
    vet_plataforma[quant_plat] = criar_plataforma(2230, 300, largura_caixote, img_caixote);
    vet_plataforma[quant_plat]->tipo = 2;     
    quant_plat++;

	vet_plataforma[quant_plat++] = criar_plataforma(1950, 420, 200, img_plataforma);

	largura_caixote = al_get_bitmap_width(img_caixote);
    vet_plataforma[quant_plat] = criar_plataforma(2370, 300, largura_caixote, img_caixote);
    vet_plataforma[quant_plat]->tipo = 2;     
    quant_plat++;

	largura_caixote = al_get_bitmap_width(img_caixote);
    vet_plataforma[quant_plat] = criar_plataforma(2510, 300, largura_caixote, img_caixote);
    vet_plataforma[quant_plat]->tipo = 2;     
    quant_plat++;

	largura_caixote = al_get_bitmap_width(img_caixote);
    vet_plataforma[quant_plat] = criar_plataforma(2650, 300, largura_caixote, img_caixote);
    vet_plataforma[quant_plat]->tipo = 2;     
    quant_plat++;

	portal = al_load_bitmap("sprites_uso/portavitoria.png");

/*===================================================================================*/
	//carregameto do mapa
	background_image = al_load_bitmap("PixelFantasy_Caves_1.0/backgrande.png");																											//Puxa o endereço do backgound para a variável
	if(!background_image) return -1;

	background_menu = al_load_bitmap("sprites_uso/backmenu.png");
	if(!background_menu) return -1;

	background_vitoria = al_load_bitmap("PixelFantasy_Caves_1.0/background4b.png");
	if(!background_vitoria) return -1;

	//pega a largura da imagem
	float tam_fundo = al_get_bitmap_width (background_image);

	float camera_x = 0.0;

	int rodando = 1;

	//o jogo começa no menu
	int estado_atual = MENU;

/*============================================================================*/

	ALLEGRO_EVENT event;																																												//Variável que guarda um evento capturado, sua estrutura é definida em: https:		//www.allegro.cc/manual/5/ALLEGRO_EVENT
	al_start_timer(timer);																																												//Função que inicializa o relógio do programa
	while(rodando){																																															//Laço principal do programa
		al_wait_for_event(queue, &event);																																								//Função que captura eventos da fila, inserindo os mesmos na variável de eventos

		if (event.type == ALLEGRO_EVENT_TIMER){
			al_clear_to_color(al_map_rgb(0, 0, 0));

/*======================== ESTADO ATUAL MENU ==========================================================*/

			if (estado_atual == MENU)
			{
				al_draw_bitmap (background_menu, 0, 0, 0);
			}
/*======================== ESTADO ATUAL JOGANDO ==========================================================*/
			
			else if (estado_atual == JOGANDO)
			{
				movimentacao(player_1, vet_plataforma, quant_plat);																																						//O evento tipo 30 indica um evento de relógio, ou seja, verificação se a tela deve ser atualizada (conceito de FPS)
				
				//logica dos caixotes caindo
				for (int i = 0; i < quant_plat; i++)
				{
					Plataforma *p = vet_plataforma[i];

					if (p->tipo == 2 && p->caindo == 1)
					{
						p->vy += 0.1;
						p->y += p->vy;

						if (p->y > Y_SCREEN + 100)
							p->caindo = 0;
						
					}
					
				}
				


				//====================COLISÃO E SISTEMA DE HP=================================

				if (player_1->invencivel > 0)
					player_1->invencivel--;
				
				int tocando_escada = 0;

				for (int i = 0; i < quant_obs; i++)
                {
                    Obstaculos *obs = vet_obstaculos[i];

					//ativação da bomba e monstro
                    if (obs->tipo == 4 || obs->tipo == 5) 
                    {
                        float distancia = fabs(player_1->x - obs->x);
        
                        if (distancia < 50 && obs->estado == 0 && obs->animacao_terminou == 0)
							obs->estado = 1;
					}
					
					mover_inimigo(obs);
                    
					// --- calculo das hitbox ---
                    
                    //hitbox do jogador
                    float p_topo, p_baixo;
                    if (player_1->abaixado) {
						p_topo = player_1->y;
                        p_baixo = player_1->y + player_1->altura/2.0;
                    } else {
						p_topo = player_1->y - player_1->altura/2.0;
                        p_baixo = player_1->y + player_1->altura/2.0;
                    }
                    float p_esq = player_1->x - player_1->largura/3.0;
                    float p_dir = player_1->x + player_1->largura/3.0;
                    
                    //hitbox do obstáculo
                    float o_esq, o_dir, o_topo, o_baixo;

                    if (obs->tipo == 4) 
					{
                        o_esq = obs->x - obs->largura;
                        o_dir = obs->x + obs->largura; //mais largo para pegar o player
                    } 
					else 
					{
                        o_esq = obs->x - obs->largura/2.0;
                        o_dir = obs->x + obs->largura/2.0;
                    }
                    o_topo = obs->y;
                    o_baixo = obs->y + obs->altura;
					
                    
					// --- verificação de colisão ---

					//para escada
					if (obs->tipo == 6)
					{
						if (player_1->x > obs->x && player_1->x < obs->x + obs->largura &&
							player_1->y > obs->y && player_1->y < obs->y + obs->altura)
							{
								tocando_escada = 1;

								if (player_1->control->left || player_1->control->right)
								{
									player_1->escalando = 1;
									player_1->pulo = 1;
								}
								
							}
					}
                    
                    if (p_dir > o_esq && p_esq < o_dir && 
                        p_baixo > o_topo && p_topo < o_baixo && 
                        player_1->invencivel == 0)
                    {
                        int dar_dano = 0;
                        
                        // para espinhos e patrulha
                        if (obs->tipo == 1 || obs->tipo == 3) 
                            dar_dano = 1;
                        //para bomba
                        else if (obs->tipo == 4) 
						{
                            if (obs->estado == 1 && obs->animacao_terminou == 0 &&
                                obs->frame_atual >= 6 && obs->frame_atual <= 16)
                                    dar_dano = 1;
                        }
                        // para monstro
                        else if (obs->tipo == 5) 
						{
                            if (obs->estado == 1 && 
                                obs->frame_atual >= 9 && obs->frame_atual <= 17)
                                    dar_dano = 1;
                        }

                        // ---aplicando o dano ---
                        if (dar_dano == 1)
                        {
                            player_1->vida--;
                            player_1->invencivel = 120;

                            //efeito de colisão
                            player_1->vy = -5.0;
                            if (player_1->x < obs->x) player_1->vx = -5.0;
                            else player_1->vx = 5.0;
                        }
                    }
                }

				if (tocando_escada == 0)
					player_1->escalando = 0;
				

				if (player_1->vida <= 0)
					estado_atual = GAMEOVER;
				if (player_1->x >= FIM_DE_JOGO_X && player_1->y <= FIM_DE_JOGO_Y)
					estado_atual = VITORIA;

				/*============== SISTEMA DE MOVIMENTAÇÃO DE CÂMERA ============================================================================*/
				camera_x = player_1->x - (X_SCREEN/2.0);
				
				if (camera_x < 0)
				camera_x = 0;
				if (camera_x > tam_fundo - X_SCREEN)
				camera_x = tam_fundo - X_SCREEN;
				
				/*================== desenho dos objetos ========================================*/

				//desenhao fundo deslocado pela camera
				al_draw_bitmap (background_image, -camera_x, 0, 0);
				//desenha o chão
				int largura_chao = al_get_bitmap_width (img_chao);
				int total_blocs = (FIM_DE_JOGO_X + 200) / largura_chao;
				for (int i = 0; i < total_blocs; i++)
				{
					float x_chao = (i * largura_chao) - camera_x;
					if (x_chao + largura_chao > 0 && x_chao < X_SCREEN)
						al_draw_bitmap (img_chao, x_chao, CHAO_Y, 0);
				}
				
				
				//desenha as plataformas
				for (int i = 0; i < quant_plat; i++)
					desenhar_plataforma (vet_plataforma[i], camera_x);

				for (int i = 0; i < quant_obs; i++)
					desenhar_obstaculo(vet_obstaculos[i], camera_x);
				
				
				for (int i = 0; i < player_1->vida; i++)
				{
					//posição 30 + espaço entre eles, y = 30
					al_draw_filled_circle (30 + (i*30), 30, 10, al_map_rgb(255, 0, 0));
				}

				al_draw_bitmap (portal, 2650 - camera_x, 250, 0);
				
				/*==================== sprites para o player =========================================*/
				
				//maquina de estados para os sprites
				ALLEGRO_BITMAP *sprite_atual = NULL;
				
				//desenha o player caso não estiver invessível ou pisca ele caso ter tomado tano
				if (player_1->invencivel == 0 || (player_1->invencivel % 10 < 5))
				{
					//player no ar
					if (player_1->escalando == 1)
					{
						if (player_1->vy != 0)
						{
							player_1->tempo_animacao++;

							if (player_1->tempo_animacao >= player_1->delay_animacao)
							{
								player_1->frame_atual++;
								player_1->tempo_animacao = 0;
							}
							if (player_1->frame_atual >= FRAMES_CORRIDA)
								player_1->frame_atual = 0;
						}
						sprite_atual = player_1->andando[player_1->frame_atual];
					}
					else if (player_1->pulo == 0)
					{
						player_1->tempo_animacao++;
						
						if (player_1->tempo_animacao >= player_1->delay_animacao)
						{
							player_1->frame_atual++;
							player_1->tempo_animacao = 0;
						}
						if (player_1->frame_atual >= FRAMES_PULO)
						player_1->frame_atual = 0;
						
						sprite_atual = player_1->pulando[player_1->frame_atual];
					}
					//player correndo
					else
					{
						if (player_1->abaixado == 1)
						{
							if (player_1->vx != 0)
							{
								player_1->tempo_animacao++;
								
								if (player_1->tempo_animacao >= player_1->delay_animacao)
								{
									player_1->frame_atual++;
									player_1->tempo_animacao = 0;
								}
								//passa o frame a medida que passa o tempo
								if (player_1->frame_atual >= FRAMES_ABAIXADO)
									player_1->frame_atual = 0;
								sprite_atual = player_1->abaixado_andando[player_1->frame_atual];
							}
							else
								sprite_atual = player_1->abaixado_parado;
						}
						//correndo em pé	
						else
						{
							if (player_1->vx != 0)
							{
								player_1->tempo_animacao++;
								if (player_1->tempo_animacao >= player_1->delay_animacao)
								{
									player_1->frame_atual++;
									player_1->tempo_animacao = 0;
								}
								//caso chegue na ultima imagem, volta para a primeira
								if (player_1->frame_atual >= FRAMES_CORRIDA)
									player_1->frame_atual = 0;
								
								//define o sprime do momento
								sprite_atual = player_1->andando[player_1->frame_atual];
							}
							else
								sprite_atual = player_1->parado;
						}
					}
												
					//calculo da posição do sprite
					float sprite_largura = al_get_bitmap_width (sprite_atual);
					float sprite_altura = al_get_bitmap_height (sprite_atual);

					//calculo da posição X e Y na tela em relação a camera - ponto cetral do sprite 
					float pos_x = (player_1->x - camera_x) - (sprite_largura / 2.0);
					float pos_y = (player_1->y + player_1->altura / 2.0) - sprite_altura;					
					int direcao_atual = 0;
					if(player_1->direcao == -1)
						direcao_atual = ALLEGRO_FLIP_HORIZONTAL;

					al_draw_bitmap(sprite_atual, pos_x, pos_y, direcao_atual);
				}
			}
			else if (estado_atual == GAMEOVER)
			{
                al_clear_to_color(al_map_rgb(50, 0, 0));

				al_draw_text(font, al_map_rgb(255, 0, 0), X_SCREEN/2, Y_SCREEN/2 - 50, ALLEGRO_ALIGN_CENTER, "GAME OVER");
                al_draw_text(font, al_map_rgb(255, 255, 255), X_SCREEN/2, Y_SCREEN/2, ALLEGRO_ALIGN_CENTER, "Você Perdeu!");
                al_draw_text(font, al_map_rgb(255, 255, 0), X_SCREEN/2, Y_SCREEN/2 + 50, ALLEGRO_ALIGN_CENTER, "Pressione ENTER para Tentar Novamente");
                al_draw_text(font, al_map_rgb(255, 255, 255), X_SCREEN/2, Y_SCREEN/2 + 80, ALLEGRO_ALIGN_CENTER, "Pressione ESC para Sair");
			}
			else if (estado_atual == VITORIA)
			{
				al_draw_bitmap (background_vitoria, 0, 0, 0);

				al_draw_text(font, al_map_rgb(0, 255, 0), X_SCREEN/2, Y_SCREEN/2 - 50, ALLEGRO_ALIGN_CENTER, "PARABÉNS!");
                al_draw_text(font, al_map_rgb(255, 255, 255), X_SCREEN/2, Y_SCREEN/2, ALLEGRO_ALIGN_CENTER, "Você completou a fase!");
                al_draw_text(font, al_map_rgb(255, 255, 0), X_SCREEN/2, Y_SCREEN/2 + 50, ALLEGRO_ALIGN_CENTER, "Pressione ENTER para Jogar Novamente");
                al_draw_text(font, al_map_rgb(255, 255, 255), X_SCREEN/2, Y_SCREEN/2 + 80, ALLEGRO_ALIGN_CENTER, "Pressione ESC para Sair");
			}
			

			al_flip_display();																																										//Insere as modificações realizadas nos buffers de tela
		}
		else if (event.type == ALLEGRO_EVENT_KEY_DOWN)
		{																																				//Verifica se o evento é de botão do teclado abaixado ou levantado (!)
			
			if (estado_atual == MENU)
			{
				switch (event.keyboard.keycode)
				{
					case ALLEGRO_KEY_ENTER:
						estado_atual = JOGANDO;
						break;
					case ALLEGRO_KEY_ESCAPE:
						rodando = 0;
						break;
				}
			}
			else if (estado_atual == JOGANDO)
			{
				switch (event.keyboard.keycode)
				{
					case ALLEGRO_KEY_A:
						player_1->control->left = 1;
						break;
					case ALLEGRO_KEY_D:
						player_1->control->right = 1;
						break;
					case ALLEGRO_KEY_W:     
						player_1->control->up = 1; //para escada
						if (player_1->pulo && player_1->escalando == 0) 
						{ 
							player_1->vy = FORCA_PULO;
							player_1->pulo = 0;
						}
						break;
					case ALLEGRO_KEY_S:     
						player_1->control->down = 1;//para escada
						player_1->abaixado = 1;
						break;
						
					case ALLEGRO_KEY_ESCAPE:
						estado_atual = MENU;
						break;

					default:
						break;
					}
			}

			else if (estado_atual == GAMEOVER || estado_atual == VITORIA)
			{
				switch (event.keyboard.keycode)
				{
				case ALLEGRO_KEY_ENTER:
					//reiniciar o jogo
					player_1->vida = 3;
					player_1->x = 100.0;
					player_1->y = 470.0;
					player_1->vx = 0;
					player_1->vy = 0;
					player_1->invencivel = 0;
					player_1->control->left = 0;
					player_1->control->right = 0;
					
					//resetar os caixotes para o lugar inicial
					for (int i = 0; i < quant_plat; i++)
					{
						if (vet_plataforma[i]->tipo == 2)
						{
							vet_plataforma[i]->y = vet_plataforma[i]->y_inial;
							vet_plataforma[i]->caindo = 0;
							vet_plataforma[i]->vy = 0;
						}
					}
					//reseta os inimigos
					for (int i = 0; i < quant_obs; i++)
					{
						if (vet_obstaculos[i]->tipo == 4 || vet_obstaculos[i]->tipo == 5)
						{
							vet_obstaculos[i]->estado = 0;
							vet_obstaculos[i]->animacao_terminou = 0;
							vet_obstaculos[i]->frame_atual = 0;
						}
					}
					
					estado_atual = JOGANDO;
					break;

				case ALLEGRO_KEY_ESCAPE:
					rodando = 0;
				break;

				default:
					break;
				}
			}
		}
		else if (event.type == ALLEGRO_EVENT_KEY_UP) {
			if (estado_atual == JOGANDO)
			{
				switch (event.keyboard.keycode)
				{
					case ALLEGRO_KEY_A:
						player_1->control->left = 0; // para de ir para esquerda
						break;
					case ALLEGRO_KEY_D:
						player_1->control->right = 0; //para de ir para direita
						break;
					case ALLEGRO_KEY_S:
						player_1->control->down = 0;//para escada
						player_1->abaixado = 0; // levanta
						break;
					case ALLEGRO_KEY_W: 
						player_1->control->up = 0;
						break;
				}
			}
        }

		else if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            rodando = 0;
        }
	}

	//limpeza
	al_destroy_bitmap(background_image);																																								//Destruidor de mapa
	al_destroy_font(font);																																												//Destrutor da fonte padrão
	al_destroy_display(disp);																																											//Destrutor da tela
	al_destroy_timer(timer);																																											//Destrutor do relógio
	al_destroy_event_queue(queue);																																										//Destrutor da fila
	square_destroy(player_1);
	for (int i = 0; i < quant_plat; i++) destruir_plataforma(vet_plataforma[i]);
	//for (int i = 0; i < quant_obs; i++) destruir_obstaculo(vet_obstaculos[i]);

	return 0;
}