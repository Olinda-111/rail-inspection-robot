#ifndef __GPIO_H_
#define __GPIO_H_
 
#define GPIO_DIR_PORT GPIOE
#define GPIO_EN_PORT GPIOB

#define GPIO_DIR_PIN GPIO_Pin_12
#define GPIO_EN_PIN GPIO_Pin_11

void gpio_init(void);
void LED1_ON();
void LED2_ON();
void LED1_OFF();
void LED2_OFF();

#endif
