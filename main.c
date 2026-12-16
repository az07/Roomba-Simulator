/* ============================================================================
 * PROYECTO ROOMBA - ENTREGA 1/3 
 * DECLARACIÓN DE AUTORÍA Y USO DE INTELIGENCIA ARTIFICIAL 
 * ============================================================================ 
 * Grupo / Integrantes: [La chispa, Enjia Zhang,Hector Gea]
 * ¿SE HA UTILIZADO IA EN ESTA ENTREGA? (Marcar una opción): 
 * [X ] NO se ha utilizado ninguna herramienta de IA. 
 * [ ] SÍ se ha utilizado asistencia por IA. 
 * 
 * EN CASO AFIRMATIVO: 
 * - Herramienta(s) usada(s): (ej. ChatGPT, GitHub Copilot) 
 * - Uso principal: (ej. solución de errores de sintaxis, dudas de API C) 
 * - Declaración (marca la casilla)
 *   [X ]  "Confirmamos que el código compila sin errores, respeta simula.h
 * y que comprendemos su funcionamiento." 
 * ============================================================================ 
*/



#include "simula.h"
#include <math.h>
#include <stdio.h> //opcional ->
#include <stdlib.h>
#include <time.h> //^

typedef enum {STARTING,MAPPING,NAVIGATING,CLEANING,CHARGING} states;
typedef enum {GO,HIT,CHECK} sub_states;
typedef struct{
  int x;
  int y;
}point_t;
states state = STARTING;
sub_states sub_state = GO;
point_t base;
point_t target;
int hits = 0;
int dir = 0;
int steps = 0;
int mapa[50][50] = {0}; //mapa
int tapas[50][50] = {0};//celdas descubiertas y no descubiertas

void show_grid(){
  for(int i = 0; i < 50; i++){
    for(int j = 0; j < 50; j++){
      printf(" %d ",mapa[i][j]);
    }
      printf("\n");
  }
  printf("\n\n\n");
    for(int i = 0; i < 50; i++){
    for(int j = 0; j < 50; j++){
      printf(" %d ",tapas[i][j]);    
    }
      printf("\n");
  }
}

void move_to(){
  //mover a la siguiente celda necesaria -> posicion next? un array de puntos?
}
void path(){
  //crear ruta a posicion target -> ruta es array de puntos
}
void parse_map(){

	for(int i = 2; i <= 48; i++){
		for(int j = 2; j <= 48; j++){
			if(mapa[i][j] == 0 && tapas[i-1][j] == 1){
				
				if(mapa[i-1][j] > 1){
					mapa[i][j] = mapa[i-1][j] - 1;
				}else{
					mapa[i][j] = mapa[i-1][j];
				}
			}else if(mapa[i][j] == 0 && mapa[i-1][j] > 1){
				mapa[i][j] = mapa[i-1][j] - 1;
			
			}else if(mapa[i][j] == 0 && mapa[i-1][j] == 1){
				mapa[i][j] = 1;
			}
		}
		
	}
	
	for(int i = 2; i <= 48; i++){
		for(int j = 2; j <= 48; j++){
			if(mapa[i][j] == 0 && tapas[i][j-1] == 1){
				
				if(mapa[i][j-1] > 1){
					mapa[i][j] = mapa[i][j-1] - 1;
				}else{
					mapa[i][j] = mapa[i][j-1];
				}
			}else if(mapa[i][j] == 0 && mapa[i][j-1] > 1){
				mapa[i][j] = mapa[i][j-1] - 1;
			
			}else if(mapa[i][j] == 0 && mapa[i][j-1] == 1){
				mapa[i][j] = 1;
			}
		}
		
	}

}
void inicializar() {
    rmb_awake(&base.x, &base.y);
    mapa[base.y][base.x] = -1; //celda sin obstaculos
    tapas[base.y][base.x] = 1;//celda destapada
    sensor_t startPosition = rmb_state();
    rmb_turn(M_PI/2);
    //turn right at the start
    
}

void comportamiento(){
	sensor_t startPosition = rmb_state();
	mapa[startPosition.y][startPosition.x] = -1; //celda sin obstaculos
    tapas[startPosition.y][startPosition.x] = 1;//celda destapada
	if(rmb_ifr()>0){
		rmb_clean();
		return;
	}
  	switch(state){
  		
  		case STARTING:
			switch(sub_state){
			
				case GO:
					hits = 0;
					if(!rmb_bumper()){
  						rmb_forward();
  						return;
  					}else{
  						if(fabs(startPosition.heading- M_PI/2)<0.01){
  							mapa[startPosition.y-1][startPosition.x] = 3;
  						}else if(fabs(startPosition.heading - 0)<0.01){
  							mapa[startPosition.y][startPosition.x+1] = 3;
  						
  						}else if(fabs(startPosition.heading -M_PI)<0.01){
  							mapa[startPosition.y][startPosition.x-1] = 3;
  						
  						}else if(fabs(startPosition.heading + M_PI/2)<0.01){
  							mapa[startPosition.y+1][startPosition.x] = 3;
  						
  						}
  						
  						sub_state = HIT;
  						if(dir == 0){
  							rmb_turn(-M_PI/2);
  							return;
  						}else{
  							rmb_turn(M_PI/2);
  							return;
  						}
  			
  					}
  				case HIT:
  					if(steps < 2 && !rmb_bumper()){
  						steps++;
  						rmb_forward();
  						return;
  					
  					}else{
  						//printf("checking\n");
  						//if(hits == 0){
  							//sub_state = CHECK;
  							//printf("to check\n");
  						//}else{
  							//sub_state = GO;
  							
  							
  						//}
  						steps = 0;
  						if(dir == 0){
  							
  							sub_state = GO;
  							dir = 2 - dir;
  							rmb_turn(-M_PI/2);
  							//if(hits == 1){
  								//dir = 2-dir;
  							//}
  							return;
  						
  						}else{
  							
  							sub_state = GO;
  							dir = 2-dir;
  							rmb_turn(M_PI/2);
  							
  							//if(hits == 1){
  								//dir = 2-dir;
  							//}
  							return;
  						
  						}
  						
  					}
  				case CHECK:
  					
  					if(startPosition.x != 1 && startPosition.x !=48 && startPosition.y != 1 && startPosition.y != 48){
  						if(steps == 0){
  							steps++;
  							rmb_forward();
  							return;
  						}else{
  							steps = 0;
  							if(rmb_bumper()){
  								hits++;
  								sub_state = HIT;
  								if(dir == 0){
  									rmb_turn(-M_PI/2);
  									return;
  								}else{
  									rmb_turn(M_PI/2);
  									return;
  								}
  							//sub_state = GO;
  								
  							}else{
  								sub_state = GO;
  								//dir = 2 - dir;
  							}
  						}
  					}else{
  						sub_state = GO;
  					}
			
			}
  	
  	
  	}	


}

void finalizar() {
    visualize();
    show_grid();
    parse_map();
    show_grid();
    printf("Simulacion terminada\n");
    // printf("Bateria final: %.1f\n", rmb_battery());
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        load_map(argv[1]);
    }
  //  load_map("noobs.pgm");

    configure(inicializar, comportamiento, finalizar, 500);
    
    run();
    
    return 0;
}
