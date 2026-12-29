#include "stm32l476xx.h"
int delay_ms(unsigned int ms);
void Init(void);
void ACD1_Wakeup (void);
void ACD2_Wakeup (void);


//static unsigned int back = 0;
//atic unsigned int l = 0;
//Stepper Motor 1
static unsigned char STEPS[] = {0x01, 0x02, 0x04, 0x08};
static unsigned char NSTEPS[] = {0x08, 0x04, 0x02, 0x01};
//Stepper Motor 2
static unsigned char RSTEPS[] = {0x10, 0x20, 0x40, 0x80};//Positive
static unsigned char LSTEPS[] = {0x80, 0x40, 0x20, 0x10};//Negative
static unsigned char I = 0;
static unsigned char J = 0;
//static unsigned int value;
static unsigned int Result;
static unsigned int Answer;



int delay_ms(unsigned int ms) {
    volatile unsigned int i, j;
    int x = 0;
    for(i=0; i<ms; i++){
    for(j=0; j<100; j++){
        x = x & 1;
    }
    }
    return x;
}

void ACD1_Wakeup (void){
    int wait_time;
    if ((ADC1->CR & ADC_CR_DEEPPWD)==ADC_CR_DEEPPWD){
        ADC1->CR &= ~ADC_CR_DEEPPWD;
    }
    ADC1->CR |= ADC_CR_ADVREGEN;
    wait_time = 20*(80000000 / 1000000);
    while (wait_time !=0){
        wait_time--;
    }

}
void ACD2_Wakeup (void){
    int wait_time;
    if ((ADC2->CR & ADC_CR_DEEPPWD)==ADC_CR_DEEPPWD){
        ADC2->CR &= ~ADC_CR_DEEPPWD;
    }
    ADC2->CR |= ADC_CR_ADVREGEN;
    wait_time = 20*(80000000 / 1000000);
    while (wait_time !=0){
        wait_time--;
    }

}

void Init(void){
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN | RCC_AHB2ENR_GPIOBEN;
    RCC->AHB2ENR |= RCC_AHB2ENR_ADCEN;//Enable clock for ADC

    GPIOB->MODER &= 0xFFFFFF00; //B0,B1,B2,B3, STEPPER1
    GPIOB->MODER |= 0x00000055; //Set as output

    GPIOB->MODER &= 0xFFFF00FF; //B4,B5,B6,B7, STEPPER2
    GPIOB->MODER |= 0x00005500; //Set as output

    GPIOB->MODER &= 0xFFFCFFFF; //B8, "Switch" Button

    GPIOA->MODER &= 0xFFFFFFFF; //A0 ->Y
    GPIOA->MODER |= 0x00000003;
    GPIOA->MODER &= 0xFFFFFFFF; //A1 ->X
    GPIOA->MODER |= 0x0000000C;

    GPIOA->OSPEEDR &= 0xFFFFFFF0;
    GPIOA->OSPEEDR |= 0x00000000A;//High speed

    GPIOA->ASCR |= 0xF;
    //GPIOA->PUPDR &= 0xFFFFFFF0;
    //GPIOA->PUPDR |= 0x0000000A;

    ADC1->CR &= ~(ADC_CR_ADEN);
    SYSCFG->CFGR1 |= SYSCFG_CFGR1_BOOSTEN;
    ADC123_COMMON->CCR |= ADC_CCR_VREFEN;
    ADC123_COMMON->CCR &= ADC_CCR_PRESC;//Figure out what prescaler to sel
    ADC123_COMMON->CCR |= ADC_CCR_CKMODE_1;//Hoperfully selected synchonou
    ADC123_COMMON->CCR &= ~ADC_CCR_DUAL;//Clear Dual bits
    ACD1_Wakeup();
    ADC1->CFGR |= ADC_CFGR_RES_1;//12 bits
    ADC1->CFGR &= ~ADC_CFGR_ALIGN;//right alignment
    ADC1->SQR1 &= ~ADC_SQR1_L;//clear bits
    ADC1->SQR1 |= (0U << 6); //PA0 ADC1_IN0
    ADC1->DIFSEL &= ~ADC_DIFSEL_DIFSEL_0; //PA1 ADC12_IN6 //TODO
    ADC1->SMPR1 |= ADC_SMPR1_SMP1;//sampling time
    ADC1->CFGR &= ADC_CFGR_CONT;// not continuous
    ADC1->CFGR &= ~ADC_CFGR_EXTEN;
    ADC1->CR |= ADC_CR_ADEN;
    while ((ADC1->ISR |= ADC_ISR_ADRDY) == 0);

    ADC2->CR &= ~(ADC_CR_ADEN);
    SYSCFG->CFGR2 |= SYSCFG_CFGR1_BOOSTEN;
    //ADC123_COMMON->CCR |= ADC_CCR_VREFEN;
    //ADC123_COMMON->CCR |= ADC_CCR_PRESC_1;//Figure out what prescaler to
    //ADC123_COMMON->CCR |= ADC_CCR_CKMODE_1;//Hoperfully selected synchon
    //ADC123_COMMON->CCR &= ~ADC_CCR_DUAL;//Clear Dual bits
    ACD2_Wakeup();
    ADC2->CFGR |= ADC_CFGR_RES_1;//12 bits
    ADC2->CFGR &= ~ADC_CFGR_ALIGN;//right alignment
    ADC2->SQR1 &= ~ADC_SQR1_L;//clear bits
    ADC2->SQR1 |= (1U << 6); //PA1 ADC2_IN1
    ADC2->DIFSEL &= ~ADC_DIFSEL_DIFSEL_1; //PA1 ADC12_IN6 // TODO
    ADC2->SMPR1 |= ADC_SMPR1_SMP1;//sampling time
    ADC2->CFGR &= ADC_CFGR_CONT;
    ADC2->CFGR &= ~ADC_CFGR_EXTEN;
    ADC2->CR |= ADC_CR_ADEN;
    while ((ADC2->ISR |= ADC_ISR_ADRDY) == 0);


}
/*Psuedocode
Start
Wait for toggle
if (Toggle < 512x){
Stepper 1 = steps[x];
Stepper 2 = nsteps[x];
}
if (Toggle > 512x){
Stepper 1 = nsteps[x];
Stepper 2 = steps[x];
}
if (Toggle < 512y){
Stepper 1 = steps[y];
Stepper 2 = steps[y];
}
if (Toggle > 512y){
Stepper 1 = nsteps[y];
Stepper 2 = nsteps[y];
}
*/

int main(void){
    RCC->CR |= RCC_CR_HSION;
    while((RCC->CR & RCC_CR_HSIRDY) == 0);
    RCC->CFGR |= 0x1;
    RCC->CR &= (RCC_CR_HSION|RCC_CR_HSIRDY);
    //RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
    //RCC->APB1ENR1 |= RCC_APB1ENR1_USART2EN;

    //RCC->CCIPR &= ~RCC_CCIPR_USART2SEL;
    //RCC->CCIPR |= RCC_CCIPR_USART2SEL_0;


    //GPIOA->MODER &= 0xFFFFFFF0;//A0, A1
    //GPIOA->MODER |= 0x0000000A;//Set as alternating
    //GPIOA->AFR[0] |= 0x77 << (4*2);

    Init();
    //Init2();
  volatile int count = 0;

    while (1){

    //if ( (ADC123_COMMON->CSR &= ~ADC_CSR_EOC_MST) == 0x1FF3){
    //delay_ms (50);
    //Result = ADC1->DR;
    switch (count){
        case 0: ADC2->CR |= ADC_CR_ADSTART;
                        while(!(ADC2->ISR & ADC_ISR_EOS));
                        Answer = ADC2->DR & 0x0FFF;
                        count = 2;

                        ///count = 1;
                        break;
        case 1: ADC1->CR |= ADC_CR_ADSTART;
                        while (!(ADC1->ISR & ADC_ISR_EOS))
                        Result = ADC1->DR &0x0FFF;
                        count = 3;

                        //else {count = 0;}
                        break;
        case 2: if (900 < (Result)){
                        delay_ms(50);

                      //delay_ms(50);
                        GPIOB->ODR &= 0xFFFFFF0F;//Stepper 2
                        J = (J+1) %4;
                        GPIOB->ODR |= RSTEPS[J];
                        GPIOB->ODR &= 0xFFFFFFF0;//Stepper 1
                        I = (I+1) %4;
                        GPIOB->ODR |= NSTEPS[I];
                        //delay_ms(10);
                        count = 1;
                        }
                        else if (900 > (Result)){ //Fix later
                        delay_ms(50);
                        GPIOB->ODR &= 0xFFFFFFF0;//Stepper 1
                        I = (I+1) %4;
                        GPIOB->ODR |= STEPS[I]; //go clockwise
                        //Result = Result + 1;
                        //delay_ms(50);
                        GPIOB->ODR &= 0xFFFFFF0F;//Stepper 2
                        J = (J+1) %4;
                        GPIOB->ODR |= LSTEPS[J];
                        //delay_ms(10);
                        count = 1;

                        }
                        else {count = 1;}
                        break;

        case 3: if (900 < (Answer)){
                        delay_ms(50);
                        GPIOB->ODR &= 0xFFFFFF0F;//Stepper 2
                        J = (J+1) %4;
                        GPIOB->ODR |= RSTEPS[J];

                        GPIOB->ODR &= 0xFFFFFFF0;//Stepper 1
                        I = (I+1) %4;
                        GPIOB->ODR |= STEPS[I];
                        //delay_ms(10);
                        count = 0;
                        }
                        else if (900 > (Answer)){ //Fix later
                        delay_ms(50);
                        GPIOB->ODR &= 0xFFFFFFF0;//Stepper 1
                        J = (J+1) %4;
                        GPIOB->ODR |= NSTEPS[J]; //go clockwise
                        //delay_ms(50);
                        //GPIOB->ODR &= 0xFFFFFF0F;//Stepper 2
                        //I = (I+1) %4;
                        //GPIOB->ODR |= LSTEPS[I];

                        GPIOB->ODR &= 0xFFFFFF0F;//Stepper 2
                        I = (I+1) %4;
                        GPIOB->ODR |= LSTEPS[I];
                        //delay_ms(10);
                        count = 0;
                        }
                        else {count = 0;}
                        break;

    }
        }
    }
    //while(1);