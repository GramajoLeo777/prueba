#ifndef freddy_h
#define freddy_h
#include "stm32f103xb.h"
#define SL 2
#define SS 1

typedef struct
{
    //sensores
    GPIO_TypeDef*puerto_sensores = GPIOA;
    int sensores[2] = {SS,SL} ;
    //tiempo
    GPIO_TypeDef* tiempoL_puerto =GPIOC;
    int t_lpines[4] = {0, 1, 2, 3};
    GPIO_TypeDef* tiempoH_puerto = GPIOB;
    int t_hpines[4] = {12, 13, 14, 15};
    //d7s
    GPIO_TypeDef*d7s_puerto;
    int d7s_pines;
    int d7s_num;
    int tf; //tiempo final (la suma de los 5 tiempos del participante)
} freddy_t;

void ciclismo_init(freddy_t*);
void d7s(freddy_t*);
int carrera(freddy_t*);
int tiempo(freddy_t*);


#endif;