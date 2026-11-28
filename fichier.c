#include "header.h"

t_piece* get_previous_piece_gameboard(t_piece* p_piece, t_linked_list* p_gameboard){

	t_piece *p = p_gameboard->head;
	if (!p){
		return NULL;
	}
	do {
	p=p->next;
	}while(p->next!=p_piece && p!=p_gameboard->head);
	
	if (p->next!=p_piece) {
		return NULL;
	}
	return p;	
}

void free_piece(t_piece* p_piece){
	
	if (!p_piece) return;
	
	p_piece->next=NULL;
	p_piece->next_color=NULL;
	p_piece->prev_color=NULL;
	#ifdef TAVALIDE
		free(p_piece->rect);
	#endif
	free(p_piece);
	
}

void update_head_tail(t_linked_list* p_L, t_piece* p_deleted_piece, t_piece* p_prev, t_piece* p_next){

	if (p_deleted_piece==p_L->head){
		if (p_deleted_piece==p_L->tail){
			p_L->tail=p_L->head=NULL;
		}
		else{
			p_L->head = p_next;
		}
	}
	else if(p_deleted_piece==p_L->tail){
		p_L->tail = p_prev;
	}
	if (p_L->size>0){
		p_L->size--;
	}

}
	
void delete_piece(t_piece* p_piece,t_piece* p_prev, t_linked_list *p_gameboard, t_linked_list* colors, t_linked_list* shapes){
	
	if (!p_piece) {
		return;
	}

	p_prev->next = p_piece->next;
	


	p_piece->prev_color->next_color=p_piece->next_color;//On prend le maillon precedent ayant la meme couleur, dorenavant, le prochain maillon de meme couleur du precedent, sera le prochain de meme couleur du mailon courant
	p_piece->next_color->prev_color=p_piece->prev_color;//On prend le maillon suivant ayant la meme couleur, dorenavant, le maillon precedent de meme couleur du suivant, sera le precedent de meme couleur du mailon courant
	
	p_piece->prev_shape->next_shape=p_piece->next_shape;
	p_piece->next_shape->prev_shape=p_piece->prev_shape;
	
	update_head_tail(p_gameboard,p_piece,p_prev,p_piece->next);
	update_head_tail(colors+p_piece->color,p_piece,p_piece->prev_color,p_piece->next_color);
	update_head_tail(shapes+p_piece->shape,p_piece,p_piece->prev_shape,p_piece->next_shape);
	
	
	free_piece(p_piece);
}

int check_3_or_more(t_linked_list* p_gameboard, t_piece* p_first,char feature){ 
    
    if (!p_gameboard->head) return 0;
    
    return ((p_gameboard->tail!=p_first && p_gameboard->tail!=p_first->next)
        && ((feature=='c' && p_first->next->color==p_first->color && p_first->next->next->color==p_first->color)
        ||  (feature=='s' && p_first->next->shape==p_first->shape && p_first->next->next->shape==p_first->shape))
        );
}

void error_malloc(){
	exit(EXIT_FAILURE);	
}


t_playerlist* initialize_playerlist(void){
	
	char name[256];
	int score;
	FILE* f = fopen("TopPlayer","r");
	t_playerlist* p_L=malloc(sizeof(t_playerlist));
	if(!p_L){
		error_malloc();
	}
	p_L->head=NULL;
	t_player* new_element; int cpt=1;
	while((fscanf(f,"%s %d",name,&score)!=EOF) && cpt<=MAX_BEST_PLAYERS){
		//printf("%s %d\n",name,score);
		cpt++;
		new_element = malloc(sizeof(t_player));
		if(!new_element){
			error_malloc();
			free(p_L);
			fclose(f);
			return NULL;	
		}
		new_element->name = strdup(name);
		if(!new_element->name){
			error_malloc();
			free(p_L);
			fclose(f);
			return NULL;
		}
		new_element->score = score;
		new_element->next = NULL;
		if (!p_L->head){
			p_L->head=p_L->tail=new_element;
		}
		else{
			p_L->tail->next = new_element;
			p_L->tail = new_element;
			p_L->size++;
		}	
	}
	fclose(f);
	return p_L;
}

void delete_lastplayer(t_playerlist *L){
    if ((!L)|(!(L->head))) return; 
    t_player *p=L->head;
    if (!(p->next)){ // i.e. p==L->Tail==L->Head
        free_player(p);
        L->head=NULL; L->tail=NULL;
    } 
    else { 
        while (p->next->next) p=p->next; // on se place à l'avant dernière place
        free_player(L->tail);  
        p->next=NULL;  
        L->tail=p;
    }
    L->size--;
    }

double sum_score(t_playerlist *L){
    double d=0;
    if (!L) return d;
    t_player *p=L->head;
    for (;p;p=p->next) d+=(p->score);
    return d;
    
}

int append_player(t_player *p,t_playerlist *L) {
    if (!L || !p) return 0;
    double d=sum_score(L);
    t_player *copy = duplicate_player(p); if (!copy) return 0;
    t_player *temp = search_player(p->name, L);
    if (!temp) {    // on est dans le cas où p->Name n'est pas dans le classement
        if (!(L->head)) {// liste vide
            L->head=copy;
            L->tail=copy;
           }
        else if (L->head->score < copy->score){   // premier element 
            copy->next=L->head;
            L->head=copy;
        }
        else {
            t_player *current = L->head;
            while (current->next && (current->next->score>=copy->score)) current=current->next; // on se place à la bonne place du classement pour le joueur
            if (!(current->next)) L->tail=copy;
            copy->next=current->next;
            current->next=copy;
        }
        L->size++;
        if (L->size <= MAX_BEST_PLAYERS) return 1; 
        delete_lastplayer(L);
        return d!=sum_score(L);
    }
    else if (temp->score < copy->score ) temp->score=copy->score; // p->Name n'est pas dans le classement, a-t-il fait un meilleur score?
    free_player(copy);
    return d!=sum_score(L);
}

t_player *search_player(const char *str, t_playerlist *L) { 
    if (!L) return NULL;
    t_player *current=L->head;
    while (current){
        if (!strcmp(current->name, str)) 
            break;
        current = current->next; 
        }
    return current;
} 


t_player * duplicate_player(const t_player *p){
    t_player *tmp=malloc(sizeof(t_player)); if (!tmp | !p) return NULL;
    tmp->name=strdup(p->name);tmp->next=p->next; tmp->score=p->score; // normalement, p->Next egale à NULL lors de l'appel de duplicate_player
    return tmp;
}



void append_player_save(char * name){
    FILE * f=fopen("List_save_game","a"); if (!f) return;
    fprintf(f,"%s\n",name);
    fclose(f);
}
void display_list_save_game(void){
    printf("Voici la liste des joueurs ayant sauvegardé leur partie:\n");
    FILE *f=fopen("List_save_game","r"); if (!f) return;
    char line[1024];
    int cpt;
    while (fgets(line,1023,f)){
        printf("(%d): %s",cpt,line);
        cpt++;
    }
    fclose(f);
}

void load_game(t_linked_list *boardgame,t_linked_list *shapes,t_linked_list *colors,t_player *p, char *name){
   
    FILE *f=fopen(name,"r");
    char line[1024];
    fgets(line,1023,f); 
    fscanf(f,"%d\n",&(p->score));
    fgets(line,1000,f);
    int i,j,h=0; 
    t_piece *piece=NULL;
    while (fscanf(f,"%d %d\n",&i,&j)!=EOF && h<MAX_PIECES_ON_GAME_BOARD){ // il se pourrait que le joueur a changé les regles d'une partie à l'autre, c'est pourquoi on doit conserver le regles de la partie courante
        piece=initialise_piece();
        piece->color=i;
        piece->shape=j;
        append_tail_or_head(boardgame,piece,'G','R');
        append_tail_or_head((&shapes[piece->shape]),piece,'S','R');
        append_tail_or_head((&colors[piece->color]),piece,'C','R');
        h++;
    }
    fclose(f);
}

void update_playerlist(t_playerlist* p_L) {
	
	FILE* f = fopen("TopPlayer","w");
	t_player* p;
	for(p=p_L->head;p;p=p->next){
		fprintf(f,"%s %d\n",p->name,p->score);
	}
	fclose(f);
}

int check_delete_3_or_more(char feature,t_piece* p_first, t_linked_list* p_gameboard, t_linked_list* colors, t_linked_list* shapes){

	int nb_deleted=0;
	
	if (!p_gameboard->head){
		return 0;
	}
	if(!p_first || p_gameboard->size<3){
		return 0;
	}
	
	if (check_3_or_more(p_gameboard,p_first,feature)){
		
		t_piece* p_prev_first = get_previous_piece_gameboard(p_first, p_gameboard);
		
		while (check_3_or_more(p_gameboard,p_first,feature)) {
			//printf("3 ou plus: %d\n",check_3_or_more(p_first,feature));
			
			delete_piece(p_first->next->next,p_first->next,p_gameboard,colors,shapes);
			nb_deleted++;
		
		}
	
		delete_piece(p_first->next,p_first, p_gameboard,colors,shapes);
		delete_piece(p_first, p_prev_first, p_gameboard,colors,shapes);
		nb_deleted+=2;
	}
	
	return nb_deleted;
}

int check_and_delete_in_board(t_linked_list* p_gameboard, t_linked_list* colors, t_linked_list* shapes){

	if (!p_gameboard || p_gameboard->size<3) return 0;
	
	t_piece* p=p_gameboard->head;

	if (!p) return 0;
	
	int nb_deleted=0;
	
	do{
		nb_deleted+=check_delete_3_or_more('c',p, p_gameboard, colors, shapes);
		if (p_gameboard->size<3 || !p_gameboard->head || nb_deleted>0) {
			return nb_deleted;	
		}
		nb_deleted+=check_delete_3_or_more('s',p, p_gameboard, colors, shapes);
		if (!p || p_gameboard->size<3 || nb_deleted>0) {
			return nb_deleted;	
		}
		if (nb_deleted==0) p=p->next;
		
	}while(nb_deleted==0 && p && p!=p_gameboard->head);
	
	return nb_deleted;
}	

void update_sublists(char feature_code, t_linked_list* p_gameboard, t_linked_list* colors, t_linked_list* shapes){
	
	t_linked_list* feature = feature_code=='c'?colors:shapes;
	t_piece* p = p_gameboard->head;
	
	int p_feature;

	int i;
	for(i=0;i<4;i++) {
		feature[i].head=feature[i].tail=NULL;
		feature[i].size=0;
	}
	
	do{
		p_feature = feature_code=='c'?p->color:p->shape;
		if (!feature[p_feature].head){
			feature[p_feature].head=feature[p_feature].tail=p;
			if (feature_code=='c'){
				p->next_color=p->prev_color=p;
			}
			else{
				p->next_shape=p->prev_shape=p;
			}
		}
		else {
			if (feature_code=='c') {
				feature[p_feature].tail->next_color=p;
				p->prev_color = feature[p_feature].tail;
				p->next_color = feature[p_feature].head;
			}
			else {
				feature[p_feature].tail->next_shape=p;
				p->prev_shape = feature[p_feature].tail;
				p->next_shape = feature[p_feature].head;
			}
			
			feature[p_feature].tail = p;
		}
		feature[p_feature].size++;
		p=p->next;
	
		
	}while(p!=p_gameboard->head);
}

void shift(int num_feature, char feature, t_linked_list *p_gameboard, t_linked_list* colors, t_linked_list* shapes){

	t_linked_list* p_L = feature=='c'?colors+num_feature:shapes+num_feature;
	t_piece* next_feature;
	
	if (!p_L->head) return;
	
	int head_color = p_L->head->color;
	int head_shape = p_L->head->shape;
	
	t_piece* p= p_L->head;
	
	do{	
		
		next_feature = feature=='c'?p->next_color:p->next_shape; //on peut avec cela parcourir la liste associee a la forme ou a la couleur
		
		p->color = next_feature->color;
		p->shape = next_feature->shape;	
		p=next_feature;
		
	}while(p!=p_L->head);
	
	p_L->tail->color=head_color;
	p_L->tail->shape=head_shape;
	
	if (feature=='c') {
		update_sublists('s',p_gameboard,colors,shapes);
	}
	else {
		update_sublists('c',p_gameboard,colors,shapes);
	}
	
}

t_linked_list *generate_new_pieces(void){     
    
    t_linked_list * new_pieces= initialise_p_linkedlist();
    if (!new_pieces) return NULL;  
    t_piece *p=NULL;  
    int l=0,j=0;
    for( int i=0 ; i<MAX_PIECE_TO_DISPLAY ; i++ ){
        p=initialise_piece(); 
        if (!p) return NULL;
        l=rand()%4;j=rand()%4; 
        p->shape=l;p->color=j;
        append_tail_or_head(new_pieces,p,'G','R');
        }
    #ifdef TAVALIDE
        SDL_DisplayMode DM;
        SDL_GetCurrentDisplayMode(0, &DM);
        new_pieces->x_head=DM.w*HEAD_NEW_PIECES_X;
        new_pieces->y_head=DM.h*HEAD_NEW_PIECES_Y;

    #endif

    return new_pieces;
}

t_linked_list * initialise_p_linkedlist(void){
    t_linked_list * p=malloc(sizeof(t_linked_list));
    if (!p) return NULL;
    p->head=NULL;
	p->tail=NULL;           
	p->size=0;
    return p;
}

void display_playerlist(t_playerlist* p_playerlist){
	t_player* p=NULL;
	if (!p_playerlist){
		return;
	}
	for (p=p_playerlist->head;p;p=p->next){
		#ifdef TECONTENT
		printf("nom: %s score: %d\n",p->name,p->score);
		#endif
		#ifdef TAVALIDE

		#endif
	}
}

void display_linked_list(t_linked_list *boardgame){  
      //printf("\033[0;0H"); 
      //printf("\033[2J");
      if (boardgame->head==NULL){
      	return;
      }
      
      if (boardgame->size==1) {   // liste à un element 
        display_piece(boardgame->head);
        printf("\033[20m\n");
		printf("\033[0m");
        return;
       }
      t_piece *p=NULL; 
      for (p=boardgame->head;p && p!=boardgame->tail;p=p->next) display_piece(p);   // contient aussi le cas de la liste vide 
      if (boardgame->size) display_piece(p); // afficher le dernier element
      printf("\033[20m\n");
      printf("\033[0m");

} 
/*
void display_linked_list_color(t_linked_list *colors, int num_feature){  // enleve tt ce qu'il y a dans le terminal et affiche la liste, gerer cela avec les autres printf
      //printf("\033[0;0H"); 
      //printf("\033[2J");
      if (colors[num_feature].size==1) {   // liste à un element 
        display_piece(colors[num_feature].head);
        return;
        }
      t_piece *p=NULL; 
      for (p=colors[num_feature].head;p!=colors[num_feature].tail;p=p->next_color) display_piece(p);   // contient aussi le cas de la liste vide 
      if (colors[num_feature].size) display_piece(p); // afficher le dernier element
      printf("\033[20m\n");
      printf("\033[0m");

} 
void display_linked_list_shape(t_linked_list *shapes, int num_feature){  // enleve tt ce qu'il y a dans le terminal et affiche la liste, gerer cela avec les autres printf
      //printf("\033[0;0H"); 
      //printf("\033[2J");
      if (shapes[num_feature].size==1) {   // liste à un element 
        display_piece(shapes[num_feature].head);
        return;
        }
      t_piece *p=NULL; 
      for (p=shapes[num_feature].head;p!=shapes[num_feature].tail;p=p->next_color) display_piece(p);   // contient aussi le cas de la liste vide 
      if (shapes[num_feature].size) display_piece(p); // afficher le dernier element
      printf("\033[20m\n");
      printf("\033[0m");

} 
*/

void display_piece(t_piece *p){
    if (!p) return ;
    switch (p->color){
        case RED : switch (p->shape)
                          {
                              case SQUARE :   printf("\033[31mC ");
                                              break;
                              case RHOMBUS :  printf("\033[31mL ");
                                              break;
                              case TRIANGLE : printf("\033[31mT ");
                                              break;
                              case CIRCLE:      printf("\033[31mR ");
                                              break;
                         
                              default :       break; // en soit ne vas jamais arriver
                            };
                     break;
        case GREEN : switch (p->shape)
                          {
                              case SQUARE :   printf("\033[32mC ");
                                              break;
                              case RHOMBUS :  printf("\033[32mL ");
                                              break;
                              case TRIANGLE : printf("\033[32mT ");
                                              break;
                              case CIRCLE :     printf("\033[32mR ");
                                              break;
                                              
                              default :       break;
                          };
                    break;
        case BLUE : switch (p->shape)
                         {
                              case SQUARE :   printf("\033[34mC ");
                                              break;
                              case RHOMBUS :  printf("\033[34mL ");
                                              break;
                              case TRIANGLE : printf("\033[34mT ");
                                              break;
                              case CIRCLE :     printf("\033[34mR ");
                                              break;
                                              
                              default :       break;
                          };
                    break;
        case YELLOW : switch (p->shape)
                          {
                              case SQUARE :   printf("\033[33mC ");
                                              break;
                              case RHOMBUS :  printf("\033[33mL ");
                                              break;
                              case TRIANGLE : printf("\033[33mT ");
                                              break;
                              case CIRCLE:    printf("\033[33mR ");
                                              break;
                                              
                              default :       break;
 
                         };
	default :      break;
    }
}
#ifdef TAVALIDE
void destroy_window(SDL_Window* window, SDL_Renderer* renderer, SDL_Texture** texture_matrix,t_label** label_matrix,t_button** button_matrix){
    
    free_all_objects(texture_matrix,label_matrix,button_matrix);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    TTF_Quit();
    SDL_Quit();
}
#endif

void append_tail_or_head(t_linked_list * L,t_piece *p,char c,char direction){ 
    if (!L || !p) return ;
    if (!(L->head)) {     // cas de la liste vide
        append_firstpiece(L,p,c);
        return;
    }
    if (c=='G') {   // on agit sur boardgame ou sur new_pieces
            L->tail->next=p;  
            p->next=L->head;
}
    if (c=='C'){ // on agit sur colors
            p->prev_color=L->tail;
            p->next_color=L->head;
            L->tail->next_color=p; 
            L->head->prev_color=p;   
}
    if (c=='S'){ // on agit sur shapes
            p->prev_shape=L->tail;
            p->next_shape=L->head;
            L->tail->next_shape=p;   
            L->head->prev_shape=p;  
}   
	if (direction=='R') 
            L->tail=p; 
    else 
            L->head=p;
    L->size++;
	#ifdef TAVALIDE

	#endif 
}

void append_new_piece(t_linked_list *new_pieces){                         
    t_piece *p=initialise_piece(); 
	#ifdef TAVALIDE
	SDL_DisplayMode DM;
	SDL_GetCurrentDisplayMode(0, &DM);
    p->rect->h=p->rect->w=DM.h * PIECE_SIZE;
	#endif
    if (!p) return;
    int l=rand()%4;
    int j=rand()%4;
	 
    p->shape=l;
    p->color=j;


    append_tail_or_head(new_pieces,p,'G','R');
}

void append_firstpiece(t_linked_list* L, t_piece *p, char c) {   // pour le cas de la liste vide
    L->tail=p; 
    L->head=p;
    L->size=1;
    if (c=='G') { 
    	p->next=p;
    }
    if (c=='C') {
    	p->next_color=p; p->prev_color=p;
    }
    if (c=='S') {
    	p->next_shape=p;p->prev_shape=p;
    }
    return;
}

int delete_occurence(char *str, char c){  // supprime les occurences de char c, et renvoit un booleen permettant de savoir si la liste ne contenait que des char c
    int i=0,j=0;
    for (;i<strlen(str);i++){
        if (str[i]!=c){
            str[j]=str[i];
            j++;
        }
    }
    str[j]='\0';
    return (j==0);
}



int verif_name(char * name){    
  if (delete_occurence(name,'\n')) {
    #ifdef TECONTENT
        printf("Nom invalide (vide), veuillez de nouveau entrez votre nom : ");
    #endif

    return 1;
  }
  char* current_c=name;
  while (*current_c) {
    if (!((*current_c<='z' && *current_c>='a') || (*current_c>='0'&&*current_c<='9') || (strchr(ALLOWED_LETTERS,*current_c)))){  // elargir aux chiffres
        if (*current_c==' ' || *current_c=='\t') {
            #ifdef TECONTENT
                printf("Nom invalide (les espaces et/ou tabulations ne doivent pas en faire partie), veuillez de nouveau entrez votre nom : ");    
            #endif      
            return 1;
        }
        #ifdef TECONTENT
            printf("Nom invalide (ponctuations,caractères en majuscule et accentués non autorisés), veuillez de nouveau entrez votre nom : ");
        #endif
        return 1;
    }
    current_c++;
  }
  return 0;
}

void insertion(char direction, t_linked_list * new_pieces,t_linked_list* boardgame,t_linked_list *shapes,t_linked_list * colors){ // l'insertion est toujours appelée lorsqu'il y a encore de la place sur le plateau 
	
	t_piece *p=new_pieces->head;   // pour retirer la premiere piece de new_pieces qui va ensuite être insérée
	new_pieces->tail->next=p->next;
	new_pieces->head=p->next;
	   
	if (!p) return ;
	
	append_tail_or_head(boardgame,p,'G',direction);
	append_tail_or_head((&shapes[p->shape]),p,'S',direction);
    append_tail_or_head((&colors[p->color]),p,'C',direction);
}

void yes_or_no(char * answer){
    //char true_answer[1024];
    do {
          printf("Entrez oui ou non: \n");
          scanf("%s",answer) ;
          printf("answer: %s\n",answer);
          fflush(stdin);
        } while (strcmp(answer,"oui") && strcmp(answer,"non"));
}


void save_game(t_player *j,t_linked_list *L, int already_save){
    
	int test=0;
    if (already_save){
        
        test++;
        #ifdef TECONTENT
        char answer[4];
        printf("Êtes-vous sûr de vouloir sauvegarder votre partie en cours ? La partie déjà sauvegardée sera écrasée !\n");
        yes_or_no(answer);
        if (!strcmp(answer,"non")) {
            printf("La partie n'a pas été sauvegardée.\n");
            return;
        }
        #endif
    }
	
    FILE *f=fopen(j->name,"w");
    t_piece *p=L->head;
    fprintf(f,"score:\n%d\n",j->score); 
    fprintf(f,"boardgame:\n");
    for (int i=0;i<L->size;i++){
       fprintf(f,"%d %d\n",p->color,p->shape);
       p=p->next;
    }
    fclose(f);
    if (!test) append_player_save(j->name);
}

void delete_save(char* name, char *names_save[],int count){
    if (already_save(name)){
        char command_del[MAX_PLAYER_NAME_SIZE+10];
        snprintf(command_del,MAX_PLAYER_NAME_SIZE+4,"rm %s",name);
        system(command_del);
        FILE* f=fopen("List_save_game","w");
        for (int i=0;i<count;i++){
            if (strcmp(names_save[i], name)){
                fprintf(f,"%s\n",names_save[i]);
            }
        }
        fclose(f);

    }
}
#ifdef TAVALIDE
void update_save_page_list(t_button** matrix_button, int place, int count){
    SDL_DisplayMode DM;
    SDL_GetCurrentDisplayMode(0, &DM);
    if(matrix_button[RECOVER_SAVES*(NUMBER_BUTTONS)+place]!=NULL && matrix_button[RECOVER_SAVES*(NUMBER_BUTTONS)+place+MAX_PLAYER_NUMBER]!=NULL){
        int i;
        free_button(matrix_button[RECOVER_SAVES*(NUMBER_BUTTONS)+place]);
        for (i=place;i<MAX_PLAYER_NUMBER;i++){
            matrix_button[RECOVER_SAVES*(NUMBER_BUTTONS)+i]=matrix_button[RECOVER_SAVES*(NUMBER_BUTTONS)+i+1];
            if (matrix_button[RECOVER_SAVES*(NUMBER_BUTTONS)+i]!=NULL){
                matrix_button[RECOVER_SAVES*(NUMBER_BUTTONS)+i]->rect_button->y-=0.1*DM.h;
                matrix_button[RECOVER_SAVES*(NUMBER_BUTTONS)+i]->rect_text->y-=0.1*DM.h;
            }
            matrix_button[RECOVER_SAVES*(NUMBER_BUTTONS)+i+MAX_PLAYER_NUMBER]=matrix_button[RECOVER_SAVES*(NUMBER_BUTTONS)+i+MAX_PLAYER_NUMBER+1];
            if (matrix_button[RECOVER_SAVES*(NUMBER_BUTTONS)+i]!=NULL){
                matrix_button[RECOVER_SAVES*(NUMBER_BUTTONS)+i+MAX_PLAYER_NUMBER]->rect_button->y-=0.1*DM.h;
                matrix_button[RECOVER_SAVES*(NUMBER_BUTTONS)+i+MAX_PLAYER_NUMBER]->rect_text->y-=0.1*DM.h;
            }
        }
        matrix_button[(RECOVER_SAVES+1)*(NUMBER_BUTTONS)-1]=NULL;
    }
}

#endif
int already_save(char *name){
    FILE * f=fopen(name,"r");
    int i= (f)? 1:0;
    if (i) fclose(f);
    return i;
}

void free_linked_list(t_linked_list * L){
    if (!L) return ;
    t_piece *p=L->head;
    if (p!=L->tail)  {
      t_piece *tmp=NULL;   
      while (p!=L->tail){
        tmp=p->next;
        free_piece(p);    
        p=tmp;
      }
    }
    free(L->tail);
    L->head=NULL;
    L->tail=NULL;
    L->size=0;
    
    
}
/*
void free_linked_list(t_linked_list *p_L, t_piece* head){
	if (!p_L || !p_L->head){
		return;
	}
	if (p_L->head==p_L->tail){
		free(p_L->head);
		return;
	}
	free_linked_list(
	free(head);
	p_L->head=next;
}
*/

void free_playerlist(t_playerlist *L){
    if (!L) return;
    t_player *p=L->head;
    t_player *tmp=NULL;   
    while (p){
        tmp=p->next;
        free_player(p);    
        p=tmp;
    }
    free(L);
}


void free_player(t_player *p){
    if (!p) return;  
    free(p->name);
    free(p);
}

t_playerlist *initialise_playerlist(void){
    t_playerlist *p=malloc(sizeof(t_playerlist));
    if (!p) return NULL;
    p->head=NULL; p->size=0; p->tail=NULL;
    return p;
}


t_player * initialise_player(char* name){
    t_player *p=malloc(sizeof(t_player));
    if (!p || !name) return NULL;

    p->name = strdup(name);
    p->score=0;
    p->next=NULL;
    return p;      
}

t_piece* initialise_piece(void){   

    t_piece* p=malloc(sizeof(t_piece));
    if (!p) return NULL;
    p->next=NULL;
	p->next_color=NULL;
	p->prev_color=NULL;
	p->next_shape=NULL;
	p->prev_shape=NULL;
	p->shape=-1;
	p->color=-1;
	#ifdef TAVALIDE
        SDL_DisplayMode DM;
	    SDL_GetCurrentDisplayMode(0, &DM);

        p->rect=malloc(sizeof(SDL_Rect));
        if (!p->rect) return NULL;
		p->rect->h=DM.h*PIECE_SIZE;
        p->rect->w=DM.h*PIECE_SIZE;

	#endif
    return p;
}

void clear_game(t_linked_list* p_gameboard,t_linked_list* colors,t_linked_list* shapes,t_linked_list* p_new_pieces ,t_player* p_current_player){
	
	if (p_gameboard->head!=NULL){
		free_linked_list(p_gameboard);
		}
	int i;
	for (i=0;i<4;i++){
    		shapes[i].head=shapes[i].tail=colors[i].head=colors[i].tail=NULL;  // on reinitialise les champs
    		shapes[i].size=colors[i].size=0;// on reinitialise les champs
	}
	if (p_current_player!=NULL){
		free_player(p_current_player);
	}
	if (p_new_pieces!=NULL){
		free_linked_list(p_new_pieces);
		free(p_new_pieces);
	}
	
}

//void process_input(){


	

/*
int main(int argc, char *argv[]){
	srand(time(NULL));
	t_playerlist *p_playerlist = initialize_playerlist();
	
	
	free(p_playerlist);
	return 0;

}
*/
#ifdef TAVALIDE

SDL_Texture* load_texture_piece(SDL_Renderer* renderer, int shape, int color){
    char file_name[21];//21=13 pour le nom du dossier ("shapes_colors") + 1 pour / + 2 pour les valeurs shape et colors + 4 pour .bmp + 1 pour '\0'
    snprintf(file_name, 21, "shapes_colors/%d%d.png",shape,color);
    SDL_Surface *piece_surface = IMG_Load(file_name);
    if (!piece_surface){
        printf("erreur lors de la creation de piece_surface.%s\n",SDL_GetError());
        return NULL;
    }
    SDL_Texture *piece_texture = SDL_CreateTextureFromSurface(renderer, piece_surface);
    if (!piece_texture){
        SDL_FreeSurface(piece_surface);
        printf("erreur lors de la creation de piece_texture: %s\n",SDL_GetError());
        return NULL;
    }
    SDL_FreeSurface(piece_surface);
    return piece_texture;
}

t_label* create_text_texture(SDL_Renderer *renderer, TTF_Font* font, SDL_Color text_color, double x, double y, const char* text){
    
    int text_width, text_height;
    t_label *p_label = malloc(sizeof(t_label));
    if(!p_label){
        printf("erreur lors de la creation de l'etiquette.\n");
        return NULL;
    }
    SDL_Surface* text_surface=TTF_RenderText_Solid(font, text, text_color);
    if (!text_surface){
        printf("erreur en creant text_surface.\n");
        return NULL;
    }

    SDL_Texture *text_texture=SDL_CreateTextureFromSurface(renderer, text_surface);
    if (!text_texture){
        SDL_FreeSurface(text_surface);
        printf("erreur en creant text_texture.\n");
        return NULL;
    }
    SDL_FreeSurface(text_surface);
    p_label->texture=text_texture;
    SDL_QueryTexture(text_texture, NULL, NULL, &text_width, &text_height);
    p_label->rect=malloc(sizeof(SDL_Rect));
    if (!p_label->rect){
        SDL_DestroyTexture(text_texture);
        printf("erreur en creant p_label->rect.\n");
        return NULL;
    }
    p_label->rect->x = (int)(x-text_width/2);
    p_label->rect->y = (int)(y-text_height/2);
    p_label->rect->w = text_width;
    p_label->rect->h = text_height;  

    return p_label;
}

t_button* create_button_texture(SDL_Renderer* renderer, TTF_Font *font, SDL_Color text_color, double x, double y, double w, double h, const char *text, int action_num){
    /*
        Pour creer un objet sur SDL, il faut créer une surface, à partir de laquelle, on pourra créer une texture. La texture sera créee par 
    */
    t_button* p_button = malloc(sizeof(t_button));
    int text_height,text_width;
    if (!p_button){
        printf("erreur lors de la creation du bouton.\n");
        return NULL;
    }

    SDL_Surface* button_surface = TTF_RenderText_Solid(font, text, text_color);
    if (!button_surface){
        printf("erreur lors de la creation de button_surface.\n");
        return NULL;
    }
    SDL_Texture* button_texture=SDL_CreateTextureFromSurface(renderer, button_surface);
    if(!button_texture){
        SDL_FreeSurface(button_surface);
        printf("erreur lors de la creation de button_texture.\n");
        return NULL;
    }
    p_button->texture = button_texture;
    SDL_FreeSurface(button_surface);

    p_button->rect_button=malloc(sizeof(SDL_Rect));
    if (!p_button->rect_button){
        SDL_DestroyTexture(button_texture);
        printf("erreur en creant p_button->rect_button.\n");
        return NULL;
    }
    p_button->rect_text=malloc(sizeof(SDL_Rect));
    if (!p_button->rect_text){
        SDL_DestroyTexture(button_texture);
        free(p_button->rect_button);
        printf("erreur en creant p_button->rect_text.\n");
        return NULL;
    }
    p_button->rect_button->x = (int)(x-(w/2));//on centrera le rectangle autour de (x,y)
    p_button->rect_button->y = (int)(y-(h/2));
    p_button->rect_button->w = (int)(w);
    p_button->rect_button->h = (int)(h);

    SDL_QueryTexture(button_texture, NULL, NULL, &text_width, &text_height);

    p_button->rect_text->x = (int)(x-text_width/2);
    p_button->rect_text->y = (int)(y-text_height/2);
    p_button->rect_text->w = text_width;
    p_button->rect_text->h = text_height;  

    p_button->action_num=action_num;

    return p_button;
}

TTF_Font* load_font(const char* font_name, int font_size){
    TTF_Font *f=TTF_OpenFont(font_name, font_size);
    if (!f){
        printf("erreur lors du chargement de la police %s.\n",font_name);
        exit(EXIT_FAILURE);
    }
    return f;
}

void initialize_all_objects(SDL_Renderer* renderer, SDL_Texture** pieces_matrix,t_label** label_matrix,t_button** button_matrix, TTF_Font* game_title_font, TTF_Font* screen_title_font, TTF_Font* standard_font, TTF_Font* game_over_font, t_playerlist* p_top_player){

    int i;
    SDL_DisplayMode DM;
	SDL_GetCurrentDisplayMode(0, &DM);

    SDL_Color white = {255,255,255,255};
    SDL_Color red = {255,0,0,255};
    t_player* p;
    //SDL_Color green = {0,255,0,255};
    //SDL_Color blue = {0,0,255,255};
    SDL_Color gold = {255, 215, 0, 255};
    SDL_Color silver = {192,192,192,255};   
    SDL_Color bronze = {205,127,50,255}; 



    for(i=0;i<NUMBER_SCREEN*NUMBER_LABELS || i<NUMBER_COLORS*NUMBER_SHAPES || i<NUMBER_SCREEN*NUMBER_BUTTONS;i++){
        
        if(i<NUMBER_SCREEN*NUMBER_LABELS){
		    label_matrix[i]=NULL;
        }
		if (i<NUMBER_SCREEN*NUMBER_BUTTONS) {
			button_matrix[i]=NULL;
		}
		if (i<NUMBER_SHAPES*NUMBER_COLORS){
			//on precharge les textures pour les piceces.
			pieces_matrix[i] = load_texture_piece(renderer, i%4, i/4);
			if (!pieces_matrix[i]){
				exit(EXIT_FAILURE);
			}
		}
	}
    //On charge les objets de MAIN_MENU

    //etiquettes
    label_matrix[MAIN_MENU*(NUMBER_LABELS)]=create_text_texture(renderer,game_title_font,white,0.5*DM.w,0.15*DM.h,"Tetriste");
    label_matrix[MAIN_MENU*(NUMBER_LABELS)+1]=create_text_texture(renderer,standard_font,white,0.5*DM.w,0.3*DM.h,"Version TAVALIDE");
    
    //boutons
    button_matrix[MAIN_MENU*(NUMBER_BUTTONS)]=create_button_texture(renderer,standard_font,white,0.5*DM.w,0.5*DM.h,0.3*DM.w,0.075*DM.h,"Nouvelle partie",0);
    button_matrix[MAIN_MENU*(NUMBER_BUTTONS)+1]=create_button_texture(renderer,standard_font,white,0.5*DM.w,0.6*DM.h,0.3*DM.w,0.075*DM.h,"Charger",1);
    button_matrix[MAIN_MENU*(NUMBER_BUTTONS)+2]=create_button_texture(renderer,standard_font,white,0.5*DM.w,0.7*DM.h,0.3*DM.w,0.075*DM.h,"Top Joueurs",2);
    button_matrix[MAIN_MENU*(NUMBER_BUTTONS)+3]=create_button_texture(renderer,standard_font,white,0.5*DM.w,0.8*DM.h,0.3*DM.w,0.075*DM.h,"Quitter le jeu",3);

    //On charge les objets de GAME_SCREEN

    //etiquettes
    label_matrix[GAME_SCREEN*(NUMBER_LABELS)]=create_text_texture(renderer,standard_font,white,0.5*DM.w,0.65*DM.h,"Rotations");
    label_matrix[GAME_SCREEN*(NUMBER_LABELS)+1]=create_text_texture(renderer,standard_font,white,(0.5*HEAD_GAMEBOARD_X)*DM.w,(HEAD_GAMEBOARD_Y+0.025)*DM.h,"Plateau :");
    label_matrix[GAME_SCREEN*(NUMBER_LABELS)+2]=create_text_texture(renderer,standard_font,white,(HEAD_NEW_PIECES_X)*DM.w, (HEAD_NEW_PIECES_Y-0.025)*DM.h, "Prochaines :");

    //boutons
    button_matrix[GAME_SCREEN*(NUMBER_BUTTONS)]=create_button_texture(renderer,standard_font,white,0.18*DM.w,0.78*DM.h,0.16*DM.w,0.08*DM.h,"Rouges",RED);
    button_matrix[GAME_SCREEN*(NUMBER_BUTTONS)+1]=create_button_texture(renderer,standard_font,white,0.38*DM.w,0.78*DM.h,0.16*DM.w,0.08*DM.h,"Verts",GREEN);
    button_matrix[GAME_SCREEN*(NUMBER_BUTTONS)+2]=create_button_texture(renderer,standard_font,white,0.58*DM.w,0.78*DM.h,0.16*DM.w,0.08*DM.h,"Bleus",BLUE);
    button_matrix[GAME_SCREEN*(NUMBER_BUTTONS)+3]=create_button_texture(renderer,standard_font,white,0.78*DM.w,0.78*DM.h,0.16*DM.w,0.08*DM.h,"Jaunes",YELLOW);

    button_matrix[GAME_SCREEN*(NUMBER_BUTTONS)+4]=create_button_texture(renderer,standard_font,white,0.18*DM.w,0.88*DM.h,0.16*DM.w,0.08*DM.h,"Carres",4+SQUARE);
    button_matrix[GAME_SCREEN*(NUMBER_BUTTONS)+5]=create_button_texture(renderer,standard_font,white,0.38*DM.w,0.88*DM.h,0.16*DM.w,0.08*DM.h,"Losanges",4+RHOMBUS);
    button_matrix[GAME_SCREEN*(NUMBER_BUTTONS)+6]=create_button_texture(renderer,standard_font,white,0.58*DM.w,0.88*DM.h,0.16*DM.w,0.08*DM.h,"Triangles",4+TRIANGLE);
    button_matrix[GAME_SCREEN*(NUMBER_BUTTONS)+7]=create_button_texture(renderer,standard_font,white,0.78*DM.w,0.88*DM.h,0.16*DM.w,0.08*DM.h,"Cercles",4+CIRCLE);

    

    //On charge les objets de SCORE_BOARD

    //etiquettes
    SDL_Color* p_text_color;
    label_matrix[SCORE_BOARD*(NUMBER_LABELS)]=create_text_texture(renderer,screen_title_font,white,0.5*DM.w,0.15*DM.h,"Top Joueurs");
    i=0;
    char str[2000];
    for (p=p_top_player->head;p!=NULL;p=p->next){
        if (p==p_top_player->head){
            p_text_color=&gold;
        }
        else if (p==p_top_player->head->next){
            p_text_color=&silver;
        }
        else if (p_top_player->head->next!=NULL && p_top_player->head->next->next==p){
            p_text_color=&bronze;
        }
        else{
            p_text_color=&white;
        }
        str[0]=0;
        snprintf(str,2000,"%d : %s %d",i+1,p->name,p->score);
        label_matrix[SCORE_BOARD*(NUMBER_LABELS)+i+1]=create_text_texture(renderer,standard_font,*p_text_color,0.5*DM.w,(0.3+0.1*i)*DM.h,str);
        
        i++;
    }
    //boutons
    button_matrix[SCORE_BOARD*(NUMBER_BUTTONS)]=create_button_texture(renderer,standard_font,white,0.85*DM.w,0.85*DM.h,0.1*DM.w,0.1*DM.h,"Retour",0);
    //On charge les objets de RECOVER_SAVES
    
    //etiquettes
    label_matrix[RECOVER_SAVES*(NUMBER_LABELS)]=create_text_texture(renderer,screen_title_font,white,0.5*DM.w,0.15*DM.h,"Chargement de sauvegarde");

    //boutons
    
    FILE* f_saves_list=fopen("List_save_game","r");
	char line[MAX_PLAYER_NAME_SIZE+1];

   	int count=0;
    button_matrix[RECOVER_SAVES*(NUMBER_BUTTONS)]=create_button_texture(renderer,standard_font,white,0.85*DM.w,0.85*DM.h,0.1*DM.w,0.1*DM.h,"Retour",0);
	while (fscanf(f_saves_list,"%s",line)!=EOF){

    	button_matrix[RECOVER_SAVES*(NUMBER_BUTTONS)+count+1]=create_button_texture(renderer,standard_font,white,0.5*DM.w,(0.3+0.1*count)*DM.h,0.5*DM.w,0.075*DM.h,line,count+1);
        button_matrix[RECOVER_SAVES*(NUMBER_BUTTONS)+count+1+MAX_PLAYER_NUMBER]=create_button_texture(renderer, standard_font,white,0.9*DM.w,(0.3+0.1*count)*DM.h,0.08*DM.w,0.08*DM.h,"Suppr",count+MAX_PLAYER_NUMBER+1);
    	count++;
	}

    fclose(f_saves_list);
    
    //On charge les objets de SAVE_SCREEN

    //etiquettes
    label_matrix[SAVE_SCREEN*(NUMBER_LABELS)]=create_text_texture(renderer,screen_title_font,white,0.5*DM.w,0.15*DM.h,"Sauvegarde");
    label_matrix[SAVE_SCREEN*(NUMBER_LABELS)+1]=create_text_texture(renderer, standard_font, white,0.5*DM.w, 0.3*DM.h,"Voulez-vous sauvegarder ?");

    //boutons

    //On charge les objets de PAUSE_SCREEN

    //etiquettes
    label_matrix[PAUSE_SCREEN*(NUMBER_LABELS)]=create_text_texture(renderer,screen_title_font,white,0.5*DM.w,0.15*DM.h,"Pause");

    //boutons
    button_matrix[PAUSE_SCREEN*(NUMBER_BUTTONS)]=create_button_texture(renderer,standard_font,white,0.5*DM.w,0.3*DM.h,0.5*DM.w,0.075*DM.h,"Reprendre",0);
    button_matrix[PAUSE_SCREEN*(NUMBER_BUTTONS)+1]=create_button_texture(renderer,standard_font,white,0.5*DM.w,0.4*DM.h,0.5*DM.w,0.075*DM.h,"Recommencer",1);
    button_matrix[PAUSE_SCREEN*(NUMBER_BUTTONS)+2]=create_button_texture(renderer,standard_font,white,0.5*DM.w,0.5*DM.h,0.5*DM.w,0.075*DM.h,"Top Joueurs",2);
    button_matrix[PAUSE_SCREEN*(NUMBER_BUTTONS)+3]=create_button_texture(renderer,standard_font,white,0.5*DM.w,0.6*DM.h,0.5*DM.w,0.075*DM.h,"Sauvegarder la partie",3);
    button_matrix[PAUSE_SCREEN*(NUMBER_BUTTONS)+4]=create_button_texture(renderer,standard_font,white,0.5*DM.w,0.7*DM.h,0.5*DM.w,0.075*DM.h,"Charger la partie",4);
    button_matrix[PAUSE_SCREEN*(NUMBER_BUTTONS)+5]=create_button_texture(renderer,standard_font,white,0.5*DM.w,0.8*DM.h,0.5*DM.w,0.075*DM.h,"Menu Principal",5);

    //On charge les objets de LOSE_SCREEN

    //etiquettes
    label_matrix[LOSE_SCREEN*(NUMBER_LABELS)]=create_text_texture(renderer,game_over_font,red,0.5*DM.w,0.15*DM.h,"Game Over");
    
    //boutons
    button_matrix[LOSE_SCREEN*(NUMBER_BUTTONS)]=create_button_texture(renderer,standard_font,white,0.5*DM.w,0.4*DM.h,0.5*DM.w,0.075*DM.h,"Recommencer",0);
    button_matrix[LOSE_SCREEN*(NUMBER_BUTTONS)+1]=create_button_texture(renderer,standard_font,white,0.5*DM.w,0.5*DM.h,0.5*DM.w,0.075*DM.h,"Charger une sauvegarde",1);
    button_matrix[LOSE_SCREEN*(NUMBER_BUTTONS)+2]=create_button_texture(renderer,standard_font,white,0.5*DM.w,0.6*DM.h,0.5*DM.w,0.075*DM.h,"Menu principal",2);


    //On charge les objets de GAME_SIGN_IN

    //etiquettes
    label_matrix[GAME_SIGN_IN*(NUMBER_LABELS)]=create_text_texture(renderer, screen_title_font,white,0.5*DM.w,0.15*DM.h,"Nouvelle partie");
    //boutons
    button_matrix[GAME_SIGN_IN*(NUMBER_BUTTONS)]=create_button_texture(renderer, standard_font, white, 0.5*DM.w,0.4*DM.h,0.5*DM.w,0.1*DM.h,"|",0);

}

void free_label(t_label *p_label){
    if (!p_label){
        return;
    }
    SDL_DestroyTexture(p_label->texture);
    free(p_label->rect);
    free(p_label);
}

void free_button(t_button *p_button){
    if(!p_button){
        return;
    }
    SDL_DestroyTexture(p_button->texture);
    free(p_button->rect_button);
    free(p_button->rect_text);
    free(p_button);
}

void free_piece_texture(SDL_Texture* piece_texture){
    if (!piece_texture){
        return;
    }
    SDL_DestroyTexture(piece_texture);
}

void display_button(SDL_Renderer* renderer, t_button *p_button){
    if(!p_button){
        return;
    }
    SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);
    SDL_RenderFillRect(renderer,p_button->rect_button);
    SDL_RenderCopy(renderer, p_button->texture, NULL, p_button->rect_text);
}

void display_piece_window(SDL_Renderer* renderer, SDL_Texture** texture_matrix,t_piece* p_piece){
    if (!p_piece){
        return;
    }
    SDL_RenderCopy(renderer, texture_matrix[NUMBER_SHAPES*p_piece->color+p_piece->shape],NULL,p_piece->rect);
}


void display_linked_list_window(SDL_Renderer* renderer, SDL_Texture** texture_matrix, t_linked_list* p_L){
    if (!p_L || !p_L->head){
        return;
    }
    t_piece *p=p_L->head;
    int i=0;
    do {
        p->rect->y=p_L->y_head;
        p->rect->x=p_L->x_head + i*p->rect->w; //on se decale à droite d'un cran
        display_piece_window(renderer,texture_matrix,p);
        p=p->next;
        i++;
    }while(p!=p_L->head);
}

void display_label(SDL_Renderer *renderer, t_label* p_label){
    if(!p_label){
        return;
    }
    SDL_RenderCopy(renderer, p_label->texture, NULL, p_label->rect);
}

void scroll_up_or_down_button(t_button* p_button, int direction){//1 pour defiler vers le haut(bouger les objets vers le bas), -1 pour l'inverse.
    if (p_button==NULL || (direction!=-1 && direction!=1)) return;
    p_button->rect_button->y+=(direction*(25));
    p_button->rect_text->y+=(direction*(25));
}

void scroll_up_or_down_label(t_label* p_label, int direction){//1 pour defiler vers le haut(bouger les objets vers le bas), -1 pour l'inverse.
    if (p_label==NULL || (direction!=-1 && direction!=1)) return;
    p_label->rect->y+=(direction*(25));
}


int click_result(t_button** button_matrix, int screen, int click_x, int click_y){
    int i=0;
    for (i=0;i<NUMBER_BUTTONS && !(is_clicked(button_matrix[screen*NUMBER_BUTTONS+i],click_x,click_y));i++);
    if (i==NUMBER_BUTTONS){
        return -1;
    }
    return button_matrix[screen*NUMBER_BUTTONS+i]->action_num;
}

int is_clicked(t_button* p_button, int click_x, int click_y){
    return ( p_button!=NULL && 
            (click_x>=p_button->rect_button->x 
                && click_y>=p_button->rect_button->y)

             && (click_x<=(p_button->rect_button->x + p_button->rect_button->w) 
                && click_y<=(p_button->rect_button->y + p_button->rect_button->h))
            );
}

void free_all_objects(SDL_Texture** texture_matrix,t_label** label_matrix, t_button** button_matrix){
    int i;
    for (i=0; i<NUMBER_SCREEN*NUMBER_LABELS || i<NUMBER_COLORS*NUMBER_SHAPES || i<NUMBER_SCREEN*NUMBER_BUTTONS;i++){
        if (i<NUMBER_SCREEN*NUMBER_LABELS){
            free_label(label_matrix[i]);  
        }
        if (i<NUMBER_SCREEN*NUMBER_BUTTONS){
            free_button(button_matrix[i]);
        }
        if (i<NUMBER_COLORS*NUMBER_SHAPES){
            free_piece_texture(texture_matrix[i]);
        }
    }
}

#endif
