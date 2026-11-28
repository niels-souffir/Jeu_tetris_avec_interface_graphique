#ifndef HEADER_H
	#define HEADER_H
	#define MAX_BEST_PLAYERS 10
	#define MAX_PIECES_ON_GAME_BOARD 15
	#define MAX_PIECE_TO_DISPLAY 5
	#define MAX_PLAYER_NUMBER 30
	#define MAX_PLAYER_NAME_SIZE 1023
	#define ALLOWED_LETTERS "+=-_$()@&#.,?:;!"
	
	#define SQUARE 0
	#define RHOMBUS 1
	#define TRIANGLE 2
	#define CIRCLE 3
	
	#define RED 0
	#define GREEN 1
	#define BLUE 2
	#define YELLOW 3

	#define NO_MOVE 0
	#define SHIFT 1

	#ifdef TAVALIDE
		#define HEAD_NEW_PIECES_X 0.2
		#define HEAD_NEW_PIECES_Y 0.3
		#define HEAD_GAMEBOARD_X 0.2
		#define HEAD_GAMEBOARD_Y 0.55
		#define PIECE_SIZE (0.75/(MAX_PIECES_ON_GAME_BOARD)); 
	#endif
	//ecrans
	#define NUMBER_LABELS 2*(MAX_BEST_PLAYERS+4) //un peu de marge
	#define NUMBER_SCREEN 8
	#define NUMBER_SHAPES 4
	#define NUMBER_COLORS 4
	#define NUMBER_BUTTONS 2*(MAX_PLAYER_NUMBER+4) //un peu de marge

	#define MAIN_MENU 0
	#define GAME_SCREEN 1
	#define SCORE_BOARD 2
	#define RECOVER_SAVES 3
	#define SAVE_SCREEN 4
	#define PAUSE_SCREEN 5
	#define LOSE_SCREEN 6
	#define GAME_SIGN_IN 7

	#define GAME_TITLE_FONT "fonts/Game_Title_Font/static/Montserrat-BoldItalic.ttf"
	#define SCREEN_TITLE_FONT "fonts/Screen_Title_Font/static/Oswald-Bold.ttf"
	#define STANDARD_FONT "fonts/Standard_Font/static/OpenSans-Light.ttf"
	#define GAME_OVER_FONT "fonts/Game_Over_Font/Impact.ttf"

	#define MY_SCREEN_WIDTH 1280
	#define MY_SCREEN_HEIGHT 720

	#include <stdio.h>
	#include <stdlib.h>
	#include <time.h>
	#include <string.h>
	#ifdef TAVALIDE
		#include <SDL2/SDL.h>
		#include <SDL2/SDL_ttf.h>
		#include <SDL2/SDL_image.h>
	#endif
	
	typedef struct t_piece{//48o (+8o)

		#ifdef TAVALIDE
		SDL_Rect* rect;
		#endif
		struct t_piece* next;
		struct t_piece* next_color;
		struct t_piece* prev_color;
		struct t_piece* next_shape;
		struct t_piece* prev_shape;
		int shape;
		int color;
		
		
	}t_piece;

	#ifdef TAVALIDE

	typedef struct{
		SDL_Texture *texture;
		SDL_Rect *rect;
	}t_label;

	typedef struct{

		SDL_Texture *texture;
		SDL_Rect *rect_button;
		SDL_Rect *rect_text;
		int action_num;

	}t_button;

	#endif

	typedef struct{//20o


		t_piece* head;
		t_piece* tail;
		int size;
		#ifdef TAVALIDE
		int x_head;
		int y_head;
		#endif
		
	}t_linked_list;
	
	typedef struct t_player{
		
   		struct t_player* next;
    	char* name;
    	int score;
		
   	}t_player;
   
   	typedef struct{ 
     	t_player *head;
     	t_player *tail;
     	int size;
   	}t_playerlist;
   	
   	// INITIALISATION
  
	t_piece* initialise_piece(void);//Niels	             	
	t_linked_list * initialise_linkedlist(void);//Niels
	t_linked_list * initialise_p_linkedlist(void);//Niels
	t_player * initialise_player(char *name);//Niels
	t_playerlist *initialize_playerlist(void);//Oren

	// LIBERATION

	void free_new_pieces(t_linked_list *L);//Niels			
	void free_player(t_player * p);//Niels
	void free_playerlist(t_playerlist * L);//Niels
	void free_linkedlist(t_linked_list *L);
	
	// NOUVELLE PIECES

	t_linked_list* generate_new_pieces(void);//Niels               
	void append_new_piece(t_linked_list* new_pieces);//Niels

	// INSERTION PIECE
    
	void append_firstpiece(t_linked_list* L,t_piece *p,char c);
	void append_tail_or_head(t_linked_list * ,t_piece *,char ,char );//Niels 
	void insertion(char direction, t_linked_list* new_pieces, t_linked_list* boardgame, t_linked_list* shapes, t_linked_list* colors);//Niels

	// AUXILIAIRE
	
	t_piece* get_previous_piece_gameboard(t_piece* p_piece, t_linked_list* p_gameboard);//Oren
	int delete_occurence(char *str, char c);//Niels
	int verif_name(char * name);
	void yes_or_no(char * answer);
	
	//DELETIONS
	
	void delete_piece(t_piece* p_piece,t_piece* prev, t_linked_list *p_gameboard, t_linked_list* colors, t_linked_list* shapes);//Oren
	void update_head_tail(t_linked_list* p_L, t_piece* p_deleted_piece, t_piece* prev, t_piece* next);//Oren
	int check_3_or_more(t_linked_list* p_gameboard,t_piece* p_first,char feature);//Oren
	int check_delete_3_or_more(char feature,t_piece* p_first, t_linked_list* p_gameboard, t_linked_list* colors, t_linked_list* shapes);//Oren
	void free_piece(t_piece* t_piece);//Oren
	int check_and_delete_in_board(t_linked_list* p_gameboard, t_linked_list* colors, t_linked_list* shapes);
	
	//DECALAGE
	
	void shift(int num_feature, char feature, t_linked_list *p_gameboard, t_linked_list* colors, t_linked_list* shapes);//Oren 
	void update_sublists(char feature_code, t_linked_list* p_gameboard, t_linked_list* colors, t_linked_list* shapes);//Oren
	
	void error_malloc(void);//Oren
	
	// INSERTION JOUEUR
	
	t_player *search_player(const char *str, t_playerlist *L);//Niels           
	t_player * duplicate_player(const t_player *p);//Niels
	void append_player_save(char * name);
	void delete_lastplayer(t_playerlist *L);//Niels
	void free_player(t_player *p);//Niels
	double sum_score(t_playerlist *L);//Niels
	void update_playerlist(t_playerlist* p_L);//Oren
	int append_player(t_player *p_player, t_playerlist *p_L);//Niels
	void delete_save(char* name, char *names_save[],int count);//Oren
	
	// AFFICHAGE
	
	void display_linked_list(t_linked_list *gameboard);//Niels
	void display_piece(t_piece *p);//Niels
	//void display_linked_list_color(t_linked_list *colors,int num_feature);//Niels
	//void display_linked_list_shape(t_linked_list *shapes,int num_feature);//Niels
	void display_list_save_game(void);//Niels
	void display_playerlist(t_playerlist * L);//Niels

	//CHARGEMENT ET SAUVEGARDE DE PARTIE
	
	void load_game(t_linked_list *boardgame, t_linked_list *shapes ,t_linked_list *colors, t_player *p, char *name);//Niels
	void save_game(t_player * j,t_linked_list * L, int already_save);//Niels
	int already_save(char *name);//Niels
	
	void clear_game(t_linked_list* p_gameboard,t_linked_list* colors,t_linked_list* shapes,t_linked_list* p_new_pieces ,t_player* p_current_player);//Oren
	#ifdef TAVALIDE	
		//SDL

		TTF_Font* load_font(const char* font_name, int font_size);//Oren
		SDL_Texture* load_texture_piece(SDL_Renderer* renderer, int shape, int color);//Oren
		t_label* create_text_texture(SDL_Renderer* renderer, TTF_Font* font, SDL_Color text_color, double x, double y, const char* text);//Oren
		t_button* create_button_texture(SDL_Renderer* renderer, TTF_Font* font, SDL_Color text_color, double x, double y, double w, double h, const char* text, int action_num);
		
		
		void initialize_all_objects(SDL_Renderer* renderer, SDL_Texture** texture_matrix,t_label** label_matrix,t_button** button_matrix,TTF_Font* game_title_font, TTF_Font* screen_title_font, TTF_Font* standard_font,TTF_Font* game_over_font, t_playerlist* p_top_player);//Oren

		void display_label(SDL_Renderer *renderer, t_label* p_label);//Oren
		void display_button(SDL_Renderer *renderer, t_button* p_button);//Oren
		void display_piece_window(SDL_Renderer* renderer, SDL_Texture** texture_matrix, t_piece* p_piece);//Oren
		void display_linked_list_window(SDL_Renderer* renderer, SDL_Texture** texture_matrix, t_linked_list* p_L);//Oren
		t_button* read_input_box(SDL_Renderer* renderer, SDL_Event e, t_button* p_input, TTF_Font* font, SDL_Color text_color,char* text, int *p_pause_input, int *p_end);
		
		void scroll_up_or_down_button(t_button* p_button, int direction);
		void scroll_up_or_down_label(t_label* p_button, int direction);

		int is_clicked(t_button* p_button, int x, int y);//Oren
		int click_result(t_button** button_matrix, int screen, int click_x, int click_y);//Oren
		void update_save_page_list(t_button** matrix_button, int place, int count);

		void free_piece_texture(SDL_Texture* p_texture);//Oren
		void free_label(t_label* p_label);//Oren
		void free_button(t_button* p_button);//Oren
		void free_all_objects(SDL_Texture** texture_matrix,t_label** label_matrix,t_button** button_matrix);//Oren
		
		void destroy_window(SDL_Window* window, SDL_Renderer* renderer, SDL_Texture** texture_matrix,t_label** label_matrix,t_button** button_matrix);//Oren

	#endif

#endif

