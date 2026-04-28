
#define RCC_APB2ENR   (*((volatile unsigned long *) 0x40021018))
//do dia chi cua RCC la 0x4002 1000 ma thanh ghi RCC_AP2ENR co offset=0x18-->Dia chi cua RCC_APB2ENR =40021018

#define GPIO_A (*((volatile unsigned long *)0x40010800))
#define GPIO_B (*((volatile unsigned long *)0x40010C00))
#define GPIO_C (*((volatile unsigned long *)0x40011000))
#define GPIO_D (*((volatile unsigned long *)0x40011400))


// list of port
#define PA 1
#define PB 2
#define PC 3
#define PD 4

//MODER(direction):dir
#define IN 0    //00:input mode
#define OUT10 1 //01:output mode,max speed 10Mhz
#define OUT2  2 //10:output mode,max speed 2Mhz
#define OUT50 3 //11:output mode,max speed 20MHZ
//OPT
//Direction options for input(CNFx)
#define I_AN 0 //00:analog mode
#define I_F  1 //01:floating input
#define I_PP 2 //10:input with pull up/pull down

//Direction options for output (CNFx)
#define O_GP_PP 0 //00:general purpose 	output push-pull
#define O_GP_OD 1 //01:general purpose output open-drain
#define O_AF_PP 2 //10:Alternative function output push-pull
#define O_AF_OD 3 //11:Alternative function output open-drain

//define state
#define LOW 0
#define HIGH 1
//Ham khoi tao general purpose
void init_GP(unsigned short port,unsigned short pin,unsigned short dir,unsigned short opt);
int read_GP(unsigned short port,unsigned short pin);
void write_GP(unsigned short port,unsigned short pin,unsigned state);
void toggle_GP(unsigned short port,unsigned short pin);
void Digital_Input(unsigned short port,unsigned short pin);
void Digital_Output(unsigned short port,unsigned short pin);
void Analog_Input(unsigned short port,unsigned short pin);