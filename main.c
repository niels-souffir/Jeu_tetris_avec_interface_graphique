#include "header.h"
#include <unistd.h>

//TODO
/*
 - modifier display_label pour qu'il ne creee la structure que si l'emplacement associe au label est NULL
 - free_label
 -

*/

int main(int argc, char *argv[]){

	FILE* f_saves_list=fopen("List_save_game","r");
	char line[MAX_PLAYER_NAME_SIZE+1];

	char* names_save[MAX_PLAYER_NUMBER];


   	int count=0;
	for(int i=0;i<MAX_PLAYER_NUMBER;i++){
		names_save[i]=malloc(sizeof(char*)*MAX_PLAYER_NUMBER);
	}
	while (fscanf(f_saves_list,"%s",line)!=EOF){
    	strcpy(names_save[count],line);
    	count++;
	}

	srand(time(NULL));

	#ifdef TAVALIDE
	SDL_Window *window=NULL;
	SDL_Renderer *renderer=NULL;
	
	//ces tableaux nous permettent de stocker les textures a afficher pour ne pas avoir 140 000+ allocations puis liberations (veridique) et toutes les fuites memoires a cause de SDL.

	t_label *label_matrix[NUMBER_SCREEN][NUMBER_LABELS];//8 ecrans * 16 labels max par ecrans 
	SDL_Texture *pieces_matrix[NUMBER_COLORS][NUMBER_SHAPES];//4 formes * 4 couleur
	t_button *button_matrix[NUMBER_SCREEN][NUMBER_BUTTONS];//8 ecrans * 8 boutons par ecran max

	if (SDL_Init(SDL_INIT_EVERYTHING)!=0){
		printf("Erreur lors de l'initialisation de SDL.\n");
		return 0;
	}
	
	SDL_DisplayMode DM;
	SDL_GetCurrentDisplayMode(0, &DM);
	
	if (TTF_Init()!=0){
		printf("Erreur lors de l'initialisation de TTF\n");
		SDL_Quit();
		return 1;
	}

	if (IMG_Init(IMG_INIT_PNG)!=IMG_INIT_PNG){
		printf("Erreur lors de l'initialisation de TTF\n");
		TTF_Quit();
		SDL_Quit();
		return 1;

	}

	SDL_StartTextInput();

	window= SDL_CreateWindow(NULL,SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,DM.w,DM.h,SDL_WINDOW_RESIZABLE);
	if (!window) {
		printf("Erreur lors de la creation de la fenetre.\n");
		TTF_Quit();
		SDL_Quit();
		return 1;
	}
	
	renderer =  SDL_CreateRenderer(window, -1, 0);
	if (!renderer) {
		printf("Erreur lors de la creation de la fenetre.\n");
		SDL_DestroyWindow(window);
		TTF_Quit();
    	SDL_Quit();
		return 1;
	}

	SDL_Color white = {255,255,255,255};

	TTF_Font* game_title_font = load_font(GAME_TITLE_FONT,0.15*DM.h);
	TTF_Font* screen_title_font = load_font(SCREEN_TITLE_FONT,0.1*DM.h);
	TTF_Font* standard_font = load_font(STANDARD_FONT, 0.05*DM.h);
	TTF_Font* game_over_font = load_font(GAME_OVER_FONT, 0.1*DM.h);
	SDL_Event e;

	char str_score[20]="Score: 0";
	
	t_label* invalid_name_line1=create_text_texture(renderer, standard_font,white,0.5*DM.w, 0.6*DM.h,"Nom invalide: seuls les lettres minuscules");
	char str_line2[40]="seuls les caractères ";
	snprintf(str_line2,40,ALLOWED_LETTERS);
	t_label* invalid_name_line2=create_text_texture(renderer, standard_font,white,0.5*DM.w, 0.67*DM.h,str_line2);
	t_label* propose_recover_save=create_text_texture(renderer, standard_font, white, 0.5*DM.w, 0.6*DM.h, "Une partie est sauvegardee a votre nom. Voulez-vous la recharger ? ");
	t_label* score_label=create_text_texture(renderer, standard_font,white,0.15*DM.w,0.1*DM.h, str_score);

	t_button* yes_button=create_button_texture(renderer, standard_font,white,0.25*DM.w, 0.7*DM.h, 0.1*DM.w, 0.1*DM.h, "Oui",0);
	t_button* no_button=create_button_texture(renderer, standard_font,white,0.75*DM.w, 0.7*DM.h, 0.1*DM.w, 0.1*DM.h, "Non",1);

	t_button* text_box_copy=NULL;
	t_label* score_label_copy=NULL;
	int pause_input=1,finished_input=0;
	

	#endif

	t_player * p_current_player=NULL;
		//welcome(p_current_player,gameboard,shapes,colors);
	
	t_linked_list* p_new_pieces=NULL;
	
	t_playerlist *p_playerlist=initialize_playerlist();
	if (!p_playerlist) {
		printf("erreur chargement de la liste des joueurs\n");
	}
	#ifdef TAVALIDE
	initialize_all_objects(renderer,(SDL_Texture**)pieces_matrix,(t_label**)label_matrix,(t_button**)button_matrix,game_title_font,screen_title_font,standard_font,game_over_font,p_playerlist);
	int upper_bound, lower_bound, upper_button_y, lower_button_y;
	int upper_label_y, lower_label_y;
	upper_bound=(0.3-0.075/2)*DM.h;
	lower_bound=(0.8)*DM.h;
	SDL_Rect upper_rect = {0,0,DM.w,upper_bound};
	SDL_Rect lower_rect = {0,lower_bound,DM.w,0.2*DM.h};

	#endif

	int end=0;
	int screen=MAIN_MENU;
	int prev_screen=-1;
	int prev_move=-1; 
	char name[MAX_PLAYER_NAME_SIZE];
	strcpy(name,"|");

	t_linked_list gameboard; 
	t_linked_list shapes[4];
	t_linked_list colors[4];

	gameboard.head=gameboard.tail=NULL;
    gameboard.size=0;
    int bonus_points=0,nb_deleted_total=0,nb_deleted=0,nb_deletions=0;
    
    for (int i=0;i<4;i++){
    	shapes[i].head=shapes[i].tail=colors[i].head=colors[i].tail=NULL;  // recopie de champs
    	shapes[i].size=colors[i].size=0;// recopie de champs
	}
	#ifdef TAVALIDE
	gameboard.x_head=HEAD_GAMEBOARD_X*DM.w;
	gameboard.y_head=HEAD_GAMEBOARD_Y*DM.h;
	#endif

	int test;
	int choice;
	
	#ifdef TECONTENT
	int show_next_pieces=0;
	int check_input=0;	
	char answer[4];
	#endif
	
	while(!end){
		
		choice=-1;
		#ifdef TECONTENT
			system("clear");//on vide l'ecran
			printf("\033[0m");//on reinitialise la couleur d'affichage
		#endif

		#ifdef TAVALIDE
			SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        	SDL_RenderClear(renderer);
			for(int i=0;i<NUMBER_LABELS;i++){
				display_label(renderer,label_matrix[screen][i]);
			}
			for(int i=0;i<NUMBER_BUTTONS;i++){
				display_button(renderer,button_matrix[screen][i]);
			}
		
		#endif
		
		switch (screen) {
			case MAIN_MENU:		

			#ifdef TECONTENT
				prev_screen=MAIN_MENU;
				printf("Tetriste - Version Tecontent\n");
				
				printf("\n\n\n\nNouvelle partie (0)\n");
				printf("Charger (1)\n");
				printf("Top Joueurs (2)\n");
				printf("Quitter le jeu (3)\n");
				printf("\n\n\n\n");
				
				
				check_input=scanf(" %d",&choice); 
				getchar();
				if (check_input==0) break;
				
				if (choice==0){
					screen = GAME_SIGN_IN;
				}
				if (choice==1){
					screen = RECOVER_SAVES;	
				}
				if (choice==2){
					screen = SCORE_BOARD;
				}
				if (choice==3){
					system("clear");
					
					clear_game(&gameboard, shapes, colors, p_new_pieces, p_current_player);
					end=1;
				}
			#endif
			#ifdef TAVALIDE
				
				
				//on affiche tous les labels precharges
				prev_screen=MAIN_MENU;
				while (SDL_PollEvent(&e)){
					switch (e.type){

						case SDL_QUIT:
							end=1;
						break;

						case SDL_MOUSEBUTTONDOWN:
							if (e.button.button==SDL_BUTTON_LEFT){
								choice=click_result((t_button**)button_matrix,MAIN_MENU,e.button.x,e.button.y);
							}
						break;
						default:break;
					}

				}

				if (choice==0){
					screen = GAME_SIGN_IN;
				}
				if (choice==1){
					screen = RECOVER_SAVES;	
				}
				if (choice==2){
					screen = SCORE_BOARD;
				}
				if (choice==3){
					end=1;
					break;
				}

			#endif
				
			break;
			
			case GAME_SCREEN:
			#ifdef TECONTENT
			
				//printf("nom: %s\n",p_current_player->name);
				nb_deleted=nb_deleted_total=nb_deletions=0;
				bonus_points=0;	
				printf("Score: %d\n\n\n",p_current_player->score);
				
				if (show_next_pieces){
					printf("Prochaines: \t");
					display_linked_list(p_new_pieces);
				}
				else{
					printf("Prochaine: \t");
					display_piece(p_new_pieces->head);
					printf("\033[20m\n");
  					printf("\033[0m");
				}
								
				printf("\n\n\nPlateau:\t");
				display_linked_list(&gameboard);
				printf("\n\n");
				
				printf("Ajouter a gauche: (0)\n");
				
				printf("Ajouter a droite: (1)\n");
				
				printf("Rotation: (2)\n");
				
				if (show_next_pieces==0){
					printf("Afficher les prochaines pieces (3)\n");
				}
				
				else{
					printf("Cacher les prochaines pieces (3)\n");
				}
				
				printf("Pause: (4)\n");
				
				check_input=scanf(" %d",&choice); 
				getchar();
				if (check_input==0) break; 
			
				if (choice==0){
					insertion('L',p_new_pieces,&gameboard,shapes,colors);//incremente size
					if (gameboard.size==MAX_PIECES_ON_GAME_BOARD){
						screen=LOSE_SCREEN;
						break;
					}
					append_new_piece(p_new_pieces);
					prev_move=NO_MOVE;
				}
				if (choice==1){
					insertion('R',p_new_pieces,&gameboard,shapes,colors);//incremente size
					if (gameboard.size==MAX_PIECES_ON_GAME_BOARD){
						screen=LOSE_SCREEN;
						break;
					}
					append_new_piece(p_new_pieces);
					prev_move=NO_MOVE;
				}
				if (choice==2){
					
					printf("Formes (0)\n");
					printf("Couleurs (1)\n");
					printf("Annuler (2)\n\n");
					do{ 
						scanf(" %d",&choice);
						getchar();
					}while (choice<0 || choice>2);
					printf("\n");
					if (choice==0){
						printf("Carres (0)\n");
						printf("Losanges (1)\n");
						printf("Triangles (2)\n");
						printf("Ronds (3)\n");
						printf("Annuler (4)\n");
						
						do{ 
							fflush(stdin);
							scanf(" %d",&choice); 
						}while  (choice<0 || choice>4);
						
						printf("\n");
						if (choice==4){
							break;
						}
						shift(choice,'s',&gameboard,colors,shapes);
						choice=-1;
						
					}
					
					if (choice==1){
						printf("Rouges (0)\n");
						printf("Verts (1)\n");
						printf("Bleus (2)\n");
						printf("Jaunes (3)\n");
						printf("Annuler (4)\n");
						
						do{ 
							scanf(" %d",&choice); 
							getchar();
						}while (choice<0 || choice>4);
						
						printf("\n");
						if (choice==4){
							break;
						}
						
						shift(choice,'c',&gameboard,colors,shapes);
						choice=-1;
						
					}
					prev_move=SHIFT;
				}
				
				if (choice==3){
					show_next_pieces=!show_next_pieces;
				}
				
				if (choice==4){
					screen=PAUSE_SCREEN;
					break;
				}

				do{ 
					nb_deleted=check_and_delete_in_board(&gameboard, colors, shapes);
					nb_deleted_total+=nb_deleted;
					nb_deletions+=(nb_deleted!=0);
				}while (nb_deleted!=0);
			
				if (nb_deletions>1){
					bonus_points+=nb_deletions;
					printf("Combo x%d!!\n",nb_deletions); 
					sleep(1);
				}
				if(prev_move==SHIFT && nb_deletions>=1){
					bonus_points+=2;
					printf("COMBO Decalage!!!\n");
					sleep(1);
				}
				if (nb_deleted_total>0){
					//sleep(20);
					p_current_player->score+=(bonus_points+nb_deleted_total*2);
				}
			
			#endif
			#ifdef TAVALIDE

				prev_screen=GAME_SCREEN;
				choice=-1;
				nb_deleted=nb_deleted_total=nb_deletions=0;
				bonus_points=0;	
				if (SDL_PollEvent(&e)){
					if (e.type==SDL_QUIT){
						end=1;
						clear_game(&gameboard, colors, shapes, p_new_pieces,p_current_player);
						break;
					}
					if (e.type==SDL_KEYDOWN){
						if (e.key.keysym.sym==SDLK_ESCAPE){
							screen = PAUSE_SCREEN;
						}
						if(e.key.keysym.sym==SDLK_RIGHT){
							//on insere a la fin
							insertion('R',p_new_pieces,&gameboard,shapes,colors);//incremente size
							if (gameboard.size==MAX_PIECES_ON_GAME_BOARD){
								screen=LOSE_SCREEN;
								break;
							}
							append_new_piece(p_new_pieces);
							prev_move=NO_MOVE;
						}
						if(e.key.keysym.sym==SDLK_LEFT){
							// on insere au debut
							insertion('L',p_new_pieces,&gameboard,shapes,colors);//incremente size
							if (gameboard.size==15){
								screen=LOSE_SCREEN;
								break;
							}
							append_new_piece(p_new_pieces);
							prev_move=NO_MOVE;
						}

					}
					if (e.type==SDL_MOUSEBUTTONDOWN){
							if (e.button.button==SDL_BUTTON_LEFT){
								choice=-1;
								choice=click_result((t_button**)button_matrix,GAME_SCREEN,e.button.x,e.button.y);
								if (choice>=0){
									if (choice<4){
										shift(choice,'c',&gameboard,colors,shapes);
									}
									else{
										shift(choice-4,'s',&gameboard, colors, shapes);
									}
									prev_move=SHIFT;
								}
							}
					}

					do{ 
						nb_deleted=check_and_delete_in_board(&gameboard, colors, shapes);
						nb_deleted_total+=nb_deleted;
						nb_deletions+=(nb_deleted!=0);
					}while (nb_deleted!=0);

					if (nb_deletions>1){
						bonus_points+=nb_deletions;
						//TODO: affihicher le combo 
					}
					if(prev_move==SHIFT && nb_deletions>=1){
						bonus_points+=2;
						//TODO: afficher le combo
						sleep(1);
					}
					if (nb_deleted_total>0){
						//sleep(20)

						p_current_player->score+=(bonus_points+nb_deleted_total*2);
						snprintf(str_score,20,"Score: %d",p_current_player->score);
						score_label_copy=create_text_texture(renderer, standard_font, white, 0.15*DM.w, 0.1*DM.h,str_score);
						free(score_label);
						score_label=score_label_copy;
						
					}

				}
				

				display_label(renderer, score_label);
				display_linked_list_window(renderer,(SDL_Texture**)(pieces_matrix),&gameboard);
				display_linked_list_window(renderer, (SDL_Texture**)(pieces_matrix), p_new_pieces);			
			



			#endif
		
			
			break;
			
			case PAUSE_SCREEN:
				#ifdef TECONTENT
				prev_screen=PAUSE_SCREEN;
				printf("\t\t\tPAUSE\n\n\n");
			
				printf("Reprendre (0)\n");
				printf("Recommencer (1)\n");
				printf("Top Joueurs (2)\n");
				printf("Sauvegarder la partie (3)\n");
				printf("Charger une partie (4)\n");
				printf("Retour au menu principal (5)\n\n\n");
				
				check_input=scanf(" %d",&choice); 
				getchar();
				if (check_input==0) break;
				
				if (choice==0){
					screen=GAME_SCREEN;
					break;
				}
				if (choice==1){
					printf("Voulez-vous sauvegarder votre partie actuelle ?\n");
					yes_or_no(answer);
					if (!strcmp(answer, "oui")){
						screen=SAVE_SCREEN;
						prev_screen=GAME_SIGN_IN;//de sorte qu'après la sauvegarde, on part sur l'ecran de nouvelle partie
						break;	
					}
					else{
						screen=GAME_SIGN_IN;
						break;
					}
					
								}
				if (choice==2){
					screen=SCORE_BOARD;
				}
				if (choice==3){
					screen=SAVE_SCREEN;
					break;
				}
				if (choice==4){
			
					printf("Voulez-vous sauvegarder votre partie actuelle ?\n");
					yes_or_no(answer);
					if (!strcmp(answer, "oui")){
						screen=SAVE_SCREEN;
						prev_screen=RECOVER_SAVES;//de sorte qu'après la sauvegarde, on part sur l'ecran de chargement de sauvegarde
						break;	
					}
					else{
						screen=RECOVER_SAVES;
						break;
					}
					
				
				}
				if (choice==5){
					
					printf("Voulez-vous sauvegarder votre partie actuelle ?\n");
					yes_or_no(answer);
					if (!strcmp(answer, "oui")){
						screen=SAVE_SCREEN;
						prev_screen=MAIN_MENU;//de sorte qu'après la sauvegarde, on part sur l'ecran de menu principal
						break;	
					}
					else{
						screen=MAIN_MENU;
						break;
					}
				}
				#endif
				#ifdef TAVALIDE
				prev_screen = PAUSE_SCREEN;
				while (SDL_PollEvent(&e)){
					switch (e.type){

						case SDL_QUIT:
							end=1;
						break;

						case SDL_MOUSEBUTTONDOWN:
							if (e.button.button==SDL_BUTTON_LEFT){
								choice=click_result((t_button**)button_matrix,PAUSE_SCREEN,e.button.x,e.button.y);
							}
						break;
						default:break;
					}

				}

				if (choice==0){
					screen = GAME_SCREEN;
					break;
				}
				if (choice==1){
					//recommencer
					screen = SAVE_SCREEN;
					prev_screen = GAME_SIGN_IN;
					break;	
				}
				if (choice==2){
					screen = SCORE_BOARD;
					break;
					//top joueurs
				}
				if (choice==3){
					screen = SAVE_SCREEN;
					break;
					//sauvegarder
				}
				if (choice==4){
					screen = RECOVER_SAVES;
					break;
					//charger
				}
				if (choice==5){
					screen=SAVE_SCREEN;
					prev_screen = MAIN_MENU;
					break;
				}

				#endif
			
				
			break;
			
			case SCORE_BOARD:

			#ifdef TECONTENT
				printf("Top %d\n\n",MAX_BEST_PLAYERS);
				display_playerlist(p_playerlist);
				printf("\n\n");
				printf("Retour (0)\n");
				
				check_input=scanf(" %d",&choice); 
				getchar();
				if (check_input==0) break;
				
				if (!choice) {
					screen = prev_screen;
				}
			#endif
			#ifdef TAVALIDE
				SDL_SetRenderDrawColor(renderer, 0,0,0,255);
				SDL_RenderFillRect(renderer,&upper_rect);
				
				SDL_SetRenderDrawColor(renderer, 0,0,0,255);
				SDL_RenderFillRect(renderer,&lower_rect);

				display_button(renderer,button_matrix[RECOVER_SAVES][0]);
				display_label(renderer, label_matrix[RECOVER_SAVES][0]);

				SDL_RenderPresent(renderer);
				
				upper_label_y=label_matrix[SCORE_BOARD][1]->rect->y;
				lower_label_y=label_matrix[SCORE_BOARD][MAX_BEST_PLAYERS-1]->rect->y + label_matrix[SCORE_BOARD][MAX_BEST_PLAYERS-1]->rect->h;

				while (SDL_PollEvent(&e)){
					if (e.type==SDL_QUIT){
						end = 1;
						break;
					}
					else if (e.type==SDL_KEYDOWN){
						if(e.key.keysym.sym==SDLK_UP && (upper_label_y<upper_bound)){
							for (int i=1;i<NUMBER_LABELS;i++){
								scroll_up_or_down_label(label_matrix[SCORE_BOARD][i],1);
							}
						}
						if(e.key.keysym.sym==SDLK_DOWN && (lower_label_y>lower_bound)){
							for (int i=1;i<NUMBER_LABELS;i++){
								scroll_up_or_down_label(label_matrix[SCORE_BOARD][i],-1);
							}
						}
					}
					else if (e.type==SDL_MOUSEBUTTONDOWN) {
						if (e.button.button==SDL_BUTTON_LEFT){
							choice=click_result((t_button**)button_matrix,SCORE_BOARD,e.button.x,e.button.y);
							if (choice==0){
								screen=prev_screen;
								break;
							}
						}
					}

				}	
				
			#endif
				
			break;
			
			case RECOVER_SAVES:
				
				
			#ifdef TECONTENT
				
				printf("Charger la partie\n\n");
				printf("Voici la liste des joueurs ayant sauvegardé leur partie:\n\n\n");
    			
				for (int i=0;i<count;i++){
					printf("%s (%d)\n",names_save[i],i);
				}
    			if (!count){
    				printf("Aucune partie enregistree. Creation d'une nouvelles partie.\n");
					sleep(1);
    				screen=GAME_SIGN_IN;
    				
    					break;
    			}
    			check_input=scanf(" %d",&choice); 
				getchar();
				if (check_input==0) break;
    			printf("Chargement\n");
				sleep(1);

				clear_game(&gameboard, shapes, colors, p_new_pieces, p_current_player);
				
				
    			p_current_player = initialise_player(names_save[choice]);
    			load_game(&gameboard,shapes,colors,p_current_player,names_save[choice]);
    			p_new_pieces = generate_new_pieces();
    			screen=GAME_SCREEN;	
    				    				
			#endif
			#ifdef TAVALIDE

				if (count==0){
					screen=GAME_SIGN_IN;
					break;
				}
				
				SDL_SetRenderDrawColor(renderer, 0,0,0,255);
				SDL_RenderFillRect(renderer,&upper_rect);
				
				SDL_SetRenderDrawColor(renderer, 0,0,0,255);
				SDL_RenderFillRect(renderer,&lower_rect);

				display_button(renderer,button_matrix[RECOVER_SAVES][0]);
				display_label(renderer, label_matrix[RECOVER_SAVES][0]);

				SDL_RenderPresent(renderer);
				
				upper_button_y=button_matrix[RECOVER_SAVES][1]->rect_button->y;
				lower_button_y=button_matrix[RECOVER_SAVES][count]->rect_button->y + button_matrix[RECOVER_SAVES][count]->rect_button->h;
				
				
				while (SDL_PollEvent(&e)){
					if (e.type==SDL_QUIT){
						end=1;
						break;
					}
					if (e.type==SDL_KEYDOWN){
						if(e.key.keysym.sym==SDLK_UP && (upper_button_y<upper_bound)){
							for (int i=1;i<count+1;i++){
								scroll_up_or_down_button(button_matrix[RECOVER_SAVES][i],1);
								scroll_up_or_down_button(button_matrix[RECOVER_SAVES][MAX_PLAYER_NUMBER+i],1);
							}
						}
						if(e.key.keysym.sym==SDLK_DOWN && (lower_button_y>lower_bound)){
							for (int i=1;i<count+1;i++){
								scroll_up_or_down_button(button_matrix[RECOVER_SAVES][i],-1);
								scroll_up_or_down_button(button_matrix[RECOVER_SAVES][MAX_PLAYER_NUMBER+i],-1);
							}
						}
					}
					if (e.type==SDL_MOUSEBUTTONDOWN){
						if(e.button.button==SDL_BUTTON_LEFT){
							choice=click_result((t_button**) button_matrix,RECOVER_SAVES,e.button.x,e.button.y);
							if (choice==0){
								screen=prev_screen;
								break;
							}
							else if (choice>0 && choice<=MAX_PLAYER_NUMBER){
								clear_game(&gameboard, shapes, colors, p_new_pieces, p_current_player);
			
				   	 			p_current_player=initialise_player(names_save[choice-1]);
    							load_game(&gameboard,shapes,colors,p_current_player,names_save[choice-1]);
    							p_new_pieces = generate_new_pieces();
    							screen=GAME_SCREEN;	

							}
							else if (choice-MAX_PLAYER_NUMBER<=MAX_PLAYER_NUMBER){
								delete_save(names_save[choice-MAX_PLAYER_NUMBER-1],(char**)names_save,count);
								update_save_page_list((t_button**)button_matrix,choice-MAX_PLAYER_NUMBER,count);
								count--;
								break;

							}
						}
					}
				}
			#endif
				
				
    				
			break;
			
			case SAVE_SCREEN:
				choice=-1;
				#ifdef TECONTENT
				save_game(p_current_player, &gameboard,already_save(p_current_player->name));
				if(append_player(p_current_player, p_playerlist)){
					update_playerlist(p_playerlist);
				}
				screen=prev_screen;

				printf("Sauvegarde en cours\n");
				sleep(1);
				#endif
				#ifdef TAVALIDE

				display_button(renderer,yes_button);
				display_button(renderer,no_button);

				while (SDL_PollEvent(&e)){
					if (e.type==SDL_MOUSEBUTTONDOWN){
						if (e.button.button==SDL_BUTTON_LEFT){
							if (is_clicked(yes_button,e.button.x,e.button.y)){
								save_game(p_current_player, &gameboard,already_save(p_current_player->name));
								if(append_player(p_current_player, p_playerlist)){
									update_playerlist(p_playerlist);
								}
								screen=prev_screen;
								break;
							}
							if (is_clicked(no_button,e.button.x,e.button.y)){
								screen=prev_screen;
								break;
							}
						}
					}
				

				}

				

				#endif	
			break;
			
			case LOSE_SCREEN:
				#ifdef TECONTENT	

				prev_screen=LOSE_SCREEN;
				if(append_player(p_current_player, p_playerlist)){
					update_playerlist(p_playerlist);
				}
				printf("\n\nVous avez perdu.\n\n");
				printf("Score: %d\n\n",p_current_player->score);
				printf("Recommencer (0)\n");
				printf("Charger une sauvegarde (1)\n");
				printf("Menu principal (2)\n\n\n\n");
				
				check_input=scanf(" %d",&choice); 
				getchar();
				if (check_input==0) break;

				if (choice==0){
					screen = GAME_SIGN_IN;	
					break;	
				}
				if (choice==1){
					screen = RECOVER_SAVES;
					break;
				}
				if (choice==2){
					clear_game(&gameboard, colors, shapes,p_new_pieces,p_current_player);
					screen = MAIN_MENU;
					break;
				}
				break;
				
				#endif
				#ifdef TAVALIDE

				prev_screen = LOSE_SCREEN;
				//on inscrit son score
				if(append_player(p_current_player, p_playerlist)){
					update_playerlist(p_playerlist);
				}
				while (SDL_PollEvent(&e)){
					switch (e.type){

						case SDL_QUIT:
							end=1;
						break;

						case SDL_MOUSEBUTTONDOWN:
							if (e.button.button==SDL_BUTTON_LEFT){
								choice=click_result((t_button**)button_matrix,LOSE_SCREEN,e.button.x,e.button.y);
								if (choice==0){
									screen = GAME_SIGN_IN;	
									break;	
								}
								else if (choice==1){
									screen = RECOVER_SAVES;
									break;
								}
								else if (choice==2){
									screen = MAIN_MENU;
									clear_game(&gameboard, colors, shapes,p_new_pieces,p_current_player);
									break;
								}
								else{
									break;
								}
							}
									
							break;
						default:break;
					}
				}
				score_label->rect->x=(DM.w*0.5)-(score_label->rect->w/2);
				score_label->rect->y=(DM.h*0.3)-(score_label->rect->h/2);
				display_label(renderer,score_label);
				break;
				#endif
						
			case GAME_SIGN_IN:
				#ifdef TECONTENT

				printf("Nouvelle partie\n\n");
				
				clear_game(&gameboard,colors,shapes, p_new_pieces, p_current_player);	
				
        		printf("Entrez votre nom en minuscule: ");
    			do scanf("%s",name); while (verif_name(name));
				p_current_player = initialise_player(name);
				p_new_pieces=generate_new_pieces();
				
				test=already_save(p_current_player->name);
    				if (test){
    					
    					printf("Bonjour %s\n",p_current_player->name);
        				printf("Voulez-vous reprendre votre partie sauvegardee ?\n");
        				yes_or_no(answer);
        				if (!strcmp(answer,"oui")) {
            					load_game(&gameboard,shapes,colors,p_current_player,p_current_player->name);
            					
            				}
					}

				screen=GAME_SCREEN;
				#endif

				#ifdef TAVALIDE

				while (!finished_input && SDL_PollEvent(&e)){

					pause_input=0;
					finished_input=0;
							
					
					if (e.type==SDL_QUIT){
						end=1;
						break;
					}

					if (!pause_input){
			
						if (e.type == SDL_TEXTINPUT && strlen(name)<MAX_PLAYER_NAME_SIZE){
							
							name[strlen(name)-1]='\0';//name=""
							strcat(name, e.text.text);//name="d"
							printf("texte saisi: %s\n",e.text.text);
							strcat(name, "|");
							text_box_copy=create_button_texture(renderer,
														standard_font,
														white,
														0.5*DM.w,
														0.4*DM.h,
														button_matrix[GAME_SIGN_IN][0]->rect_button->w,
														button_matrix[GAME_SIGN_IN][0]->rect_button->h,
														name,
														button_matrix[GAME_SIGN_IN][0]->action_num);
							free_button(button_matrix[GAME_SIGN_IN][0]);
							button_matrix[GAME_SIGN_IN][0]=text_box_copy;
							break;
						}
						else if (e.type == SDL_KEYDOWN){
							if (e.key.keysym.sym==SDLK_RETURN){
								pause_input=1;
								finished_input=1;
								name[strlen(name)-1]='\0';
								break;
							}
							else if (e.key.keysym.sym == SDLK_BACKSPACE && strlen(name) > 1){
								name[strlen(name)-2]='|';
								name[strlen(name)-1]=0;
								text_box_copy=create_button_texture(renderer,
														standard_font,
														white,
														0.5*DM.w,
														0.4*DM.h,
														button_matrix[GAME_SIGN_IN][0]->rect_button->w,
														button_matrix[GAME_SIGN_IN][0]->rect_button->h,
														name,
														button_matrix[GAME_SIGN_IN][0]->action_num);
								free_button(button_matrix[GAME_SIGN_IN][0]);
								button_matrix[GAME_SIGN_IN][0]=text_box_copy;
							break;
							}
							
						}

					}

									
				}
				
				if (finished_input && verif_name(name)){
						display_label(renderer,invalid_name_line1);//nom invalide
						display_label(renderer,invalid_name_line2);
						SDL_RenderPresent(renderer);
						name[0]='|';
						name[1]=0;
						pause_input=1;
						finished_input=0;
						sleep(4);
						text_box_copy=create_button_texture(renderer,
														standard_font,
														white,
														0.5*DM.w,
														0.4*DM.h,
														button_matrix[GAME_SIGN_IN][0]->rect_button->w,
														button_matrix[GAME_SIGN_IN][0]->rect_button->h,
														"_",
														button_matrix[GAME_SIGN_IN][0]->action_num);
						free_button(button_matrix[GAME_SIGN_IN][0]);
						button_matrix[GAME_SIGN_IN][0]=text_box_copy;
						break;
				}
				
				if (finished_input){

					clear_game(&gameboard,colors,shapes, p_new_pieces, p_current_player);
					p_current_player = initialise_player(name);
					test=already_save(p_current_player->name);	

				}
				
				if (finished_input && test){
					display_label(renderer, propose_recover_save);
					display_button(renderer, yes_button);
					display_button(renderer, no_button);
					choice=-1;
					while (SDL_PollEvent(&e)){
						switch (e.type){

							case SDL_QUIT:
								end=1;
							break;

							case SDL_MOUSEBUTTONDOWN:
								if (e.button.button==SDL_BUTTON_LEFT){
									if (is_clicked(yes_button, e.button.x, e.button.y)){
										choice=2;
									}
									else if (is_clicked(no_button,e.button.x, e.button.y)){
										choice=1;
									}	
								}
								break;
							default:break;
						}
						if (choice==2){
							p_new_pieces=generate_new_pieces();
							load_game(&gameboard,shapes,colors,p_current_player,p_current_player->name);
							screen=GAME_SCREEN;
							break;
			
						}
						if (choice==1){
						text_box_copy=create_button_texture(renderer,
														standard_font,
														white,
														0.5*DM.w,
														0.4*DM.h,
														button_matrix[GAME_SIGN_IN][0]->rect_button->w,
														button_matrix[GAME_SIGN_IN][0]->rect_button->h,
														"_",
														button_matrix[GAME_SIGN_IN][0]->action_num);
						free_button(button_matrix[GAME_SIGN_IN][0]);
						button_matrix[GAME_SIGN_IN][0]=text_box_copy;
						test=0;
						finished_input=0;
						p_new_pieces=generate_new_pieces();
						screen=GAME_SCREEN;


						break;
						}
					

					}
					break;
				}

				if (finished_input && !test){
					finished_input=0;
					pause_input=0;
					p_new_pieces=generate_new_pieces();
					screen=GAME_SCREEN;
					break;

				}
				#endif
				
            		
			break;
						
			default:break;
			
		}
		#ifdef TAVALIDE
		SDL_RenderPresent(renderer);
		#endif	
	}

	fclose(f_saves_list);
	#ifdef TAVALIDE
	SDL_StopTextInput();
	for(int i=0;i<MAX_PLAYER_NUMBER;i++){
		free(names_save[i]);
	}
	TTF_CloseFont(game_title_font);
	TTF_CloseFont(screen_title_font);
	TTF_CloseFont(standard_font);
	TTF_CloseFont(game_over_font);
	free_label(invalid_name_line1);
	free_label(invalid_name_line2);
	free_label(propose_recover_save);
	free_label(score_label);
	free_button(yes_button);
	free_button(no_button);
	//free_button(text_box_copy);
	//free_label(score_label);
	destroy_window(window, renderer,(SDL_Texture **)pieces_matrix, (t_label**)label_matrix, (t_button**)button_matrix);
	#endif
	free_playerlist(p_playerlist);
	return 0;
	
}
