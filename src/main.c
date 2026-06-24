#include "freddy.h"

#define FUEGOS_ARTIFICIALES 0 //salida PA0
#define PARTICIPANTE_1 1 //entrada PB1
#define PARTICIPANTE_2 2 //entrada PB2
#define PARTICIPANTE_3 3 //entrada PB3
#define PREMIACION 8 //exti PB8

int btn[3] = {PARTICIPANTE_1,PARTICIPANTE_2, PARTICIPANTE_3};

freddy_t sistema;

int main() {

    ciclismo_init(&sistema);
    sistema.d7s_puerto = GPIOC;
    sistema.d7s_pines[0] = 4;
      sistema.d7s_pines[1] = 5;
        sistema.d7s_pines[2] = 6;
       sistema.d7s_pines[3] = 7;
            sistema.d7s_pines[4] = 8;
             sistema.d7s_pines[5] = 9;
                 sistema.d7s_pines[6] = 10;


    RCC -> APB2ENR |= RCC_APB2ENR_IOPAEN| RCC_APB2ENR_IOPBEN| RCC_APB2ENR_AFIOEN;
    //BOTONES  PARTICIPANTES
    for(int i=0;i<3;i++){
        GPIOB -> CRL&~(0xF <<btn[i]);
        GPIOB -> CRL |= (0x8 <<btn[i]);
        GPIOB -> BSRR |= (1<<btn[i]+16);
    }
    //FUEGOS ARTIFICIALES
        GPIOA -> CRL&~(0xF <<FUEGOS_ARTIFICIALES*4);
        GPIOA -> CRL |= (0x1 <<FUEGOS_ARTIFICIALES*4);
        //PREMIACION
            GPIOB -> CRH&~(0xF <<(PREMIACION%8)*4);
            GPIOB -> CRH |= (0x1 <<(PREMIACION%8)*4);
            AFIO -> EXTICR[2] |= (0x1 <<(PREMIACION%4)*4);
            EXTI -> IMR |= (1<<PREMIACION);
            EXTI -> RTSR |= (1<<PREMIACION);
            EXTI -> FTSR &=~ (1<<PREMIACION);
            NVIC_EnableIRQ(EXTI9_5_IRQn);
            NVIC_SetPriority(EXTI9_5_IRQn, 2);
    while(1){
            int participante1 = GPIOB -> IDR&(1<<btn[0]);
            int participante2 = GPIOB -> IDR&(1<<btn[1]);
            int participante3 = GPIOB -> IDR&(1<<btn[2]);

            if((participante1 ==1)) && (participante2==0) && (Participante3 ==0) {
                    tiempo_p2 = (&sistema);
            }
             if((participante2 ==1)) && (participante1==0) && (Participante3 ==0) {
                    tiempo_p2 = (&sistema);
            }
    }
    return 0;
}