#include "simula.h"
#include <math.h>
#include <stdio.h> //opcional ->
#include <stdlib.h>
#include <time.h> //^

typedef enum {STARTING,MAPPING,NAVIGATING,CLEANING,CHARGING} states;
typedef struct{
  int x;
  int y;
}point_t;
int state = STARTING;
point_t base;
point_t target;
int map[100][100] = {0}; //mapa
int tapas[100][100] = {0};//celdas descubiertas y no descubiertas

void show_grid(){
  for(int i = 0; i < 100; i++){
    for(int j = 0; j < 100; j++){
      printf(" %d ",map[i][j]);
    }
      printf("\n");
  }
  printf("\n\n\n");
    for(int i = 0; i < 100; i++){
    for(int j = 0; j < 100; j++){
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
void inicializar() {
    rmb_awake(&base.x, &base.y);
    map[base.x][base.y] = 1; //celda sin obstaculos
    tapas[base.x][base.y] = 1;//celda destapada
    sensor_t startPosition = rmb_state();
    rmb_turn(0-startPosition.heading);
    //turn right at the start
    
}

void comportamiento(){
  


}

void finalizar() {
    // Mostrar animación del recorrido (recomendado)
    visualize();
    show_grid();
    // Otras tareas
    // - Guardar estadísticas
    // - Guardar el recorrido (si se ha creado un mapa propio)
    // - Imprimir información adicional (opcional)
    printf("Simulacion terminada\n");
    // printf("Bateria final: %.1f\n", rmb_battery());
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        load_map(argv[1]);
    }
  //  load_map("noobs.pgm");

    configure(inicializar, comportamiento, finalizar, 100);
    
    run();
    
    return 0;
}
