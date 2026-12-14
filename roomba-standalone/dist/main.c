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



/**
 * @file main.c
 * @brief Plantilla de Proyecto - Simulador Roomba
 * @author Miguel Rebollo (@mrebollo)
 * @date 2025
 * 
 * INSTRUCCIONES:
 * 1. Implementa tu lógica en las funciones inicializar(), 
 *    comportamiento() y finalizar()
 * 2. Compila con: make
 * 3. Ejecuta con: ./roomba
 * 
 * FUNCIONES DISPONIBLES (consulta simula.h para detalles):
 * - Sensores: rmb_state(), rmb_battery(), rmb_bumper(), rmb_ifr()
 * - Actuadores: rmb_forward(), rmb_turn(), rmb_clean(), rmb_load()
 * - Utilidades: visualize()
 */

#include "simula.h"
#include <math.h>    // Para M_PI y funciones trigonométricas
#include <stdio.h>   // Para printf (opcional)
#include <stdlib.h>  // Para rand() (opcional)
#include <time.h>    // Para srand(time(NULL)) (opcional)

// ============================================================================
// VARIABLES GLOBALES (opcional)
// ============================================================================
/**
 * Puedes declarar aquí variables que necesites mantener entre llamadas
 * a la función comportamiento().
 * 
 * Ejemplo: posición de la base, contadores, estados, etc.
 */
int width,height;
int fase;
int global_i;
int dir;
int base_x, base_y;  // Ejemplo: posición de la base del robot


// ============================================================================
// FUNCIÓN DE INICIALIZACIÓN
// ============================================================================
/**
 * @brief Función de inicialización del robot
 * 
 * Se ejecuta UNA VEZ al inicio de la simulación.
 * 
 * Úsala para:
 * - Obtener la posición inicial de la base: rmb_awake(&x, &y)
 * - Inicializar variables globales
 * - Inicializar generador aleatorio: srand(time(NULL))
 * - Configurar estados iniciales
 */
void inicializar() {
    // Obtener posición de la base
    rmb_awake(&base_x, &base_y);
    global_i = -1;
    fase = 0;
    width = 0;
    height = 0;
    dir = 0;
    sensor_t startPosition = rmb_state();
    float iHeading = startPosition.heading;
    float fHeading = 0 - iHeading;
    rmb_turn(fHeading);
    
    
}


// ============================================================================
// FUNCIÓN DE COMPORTAMIENTO
// ============================================================================
/**
 * @brief Función de comportamiento cíclico del robot
 * 
 * Se ejecuta EN CADA PASO de la simulación (bucle principal).
 * 
 * IMPORTANTE: 
 * - Esta función debe ser RÁPIDA
 * - Ejecuta solo UNA acción por llamada (un forward, un turn, un clean, etc.)
 * - Se llama repetidamente hasta alcanzar exec_time pasos
 * 
 * Implementa aquí la lógica de tu robot. Consulta simula.h para ver
 * todas las funciones disponibles.
 */
void comportamiento() {
  printf("%d\n",dir);
    //yendo a la esquina derecha inferior
    switch (fase){
      case 0:
        if(rmb_bumper()){
          fase = 1;
          width = width + base_x;
          rmb_turn(-M_PI/2);
          return;
        }else{
          rmb_forward();
          width++;
          return;
        }
      case 1:
        if(rmb_bumper()){
          fase = 2;
          height = height + base_y;
          rmb_turn(M_PI/2);
          return;
        }else{
          rmb_forward();
          height++;
          return;
        }
    }
    //limpia si esta sucia
    if (rmb_ifr() > 0) {
        rmb_clean();
        printf("Cleaning\n");
        return;
    }
    //va de derecha a izquierda
    if(global_i == -1){
    
      global_i = 0;
      rmb_turn(M_PI);
      return;
    }
    for(global_i = global_i; global_i < width; global_i++){
      rmb_forward();
      return;
    
    }
    //resetear posicion de roomba_actual
    global_i = 0;
    //girar para seguir avanzando en direccion contraria
    switch(dir){
      case 0:
        dir = 1;
        rmb_turn(-M_PI/2);
        printf("Aqui!\n");
        return;
      case 2:
        dir = 3;
        rmb_turn(M_PI/2);
        
        return;
    }
    if(dir == 1 || dir == 3){
      dir+=3;
      rmb_forward();
      return;
    }
    rmb_forward();
    switch(dir){
      case 4:
        dir = 2;
        rmb_turn(-M_PI/2);
        return;
      case 5:
        dir = 0;
        rmb_turn(M_PI/2);
        return;
    
    }
    
    // Prioridad 2: Si choca con obstáculo, girar
    //if (rmb_bumper()) {
    //    rmb_turn(M_PI / 2);  // Girar 90 grados a la izquierda
    //} else {
        // Si no hay obstáculo, avanzar
    //    rmb_forward();
    //}
    
    // ========================================================================
    // --- REEMPLAZA EL CÓDIGO ANTERIOR CON TU PROPIA LÓGICA ---
    // ========================================================================
    //
    // Ideas para implementar:
    // - Seguimiento de paredes (wall-following)
    // - Gestión de batería (regresar a base cuando < 200)
    // - Máquina de estados (explorar, limpiar, recargar)
    // - Navegación dirigida usando atan2()
    // - Memoria de celdas visitadas
    //
}


// ============================================================================
// FUNCIÓN DE FINALIZACIÓN
// ============================================================================
/**
 * @brief Función de finalización del robot
 * 
 * Se ejecuta UNA VEZ al final de la simulación.
 * 
 * Úsala para:
 * - Mostrar estadísticas personalizadas
 * - Visualizar el recorrido: visualize()
 * - Guardar resultados adicionales
 */
void finalizar() {
    // Mostrar animación del recorrido (recomendado)
    visualize();
    
    // Otras tareas
    // - Guardar estadísticas
    // - Guardar el recorrido (si se ha creado un mapa propio)
    // - Imprimir información adicional (opcional)
    printf("Simulacion terminada\n");
    // printf("Bateria final: %.1f\n", rmb_battery());
}


// ============================================================================
// FUNCIÓN MAIN
// ============================================================================
/**
 * @brief Función principal del programa
 * 
 * NO MODIFICAR (excepto exec_time si quieres cambiar la duración)
 * 
 * @return 0 si la ejecución fue exitosa
 */
int main(int argc, char *argv[]) {
    // Cargar mapa si se proporciona como argumento
    if (argc > 1) {
        load_map(argv[1]);
    }
    load_map("noobs.pgm");

    // Configurar simulación
    // Parámetros:
    //   - on_start: función de inicialización
    //   - exec_beh: función de comportamiento (se llama en cada paso)
    //   - on_finish: función de finalización
    //   - exec_time: número máximo de pasos a simular (ajustable)
    configure(inicializar, comportamiento, finalizar, 1000);
    
    // Ejecutar simulación
    run();
    
    return 0;
}
