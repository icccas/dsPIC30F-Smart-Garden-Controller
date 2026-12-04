#include <p30fxxxx.h>
#include <stdlib.h>
#include "driverGLCD.h"
#include "adc.h"
#include "tajmer.h"

/* ================= OSCILATOR ================= */
_FOSC(CSW_FSCM_OFF & HS3_PLL4); // kvarc 10MHz, PLL x4 -> Fosc=40MHz
_FWDT(WDT_OFF);

/* ================= DEFINICIJE STANJA ================= */
#define IDLE 0
#define CEKANJE_POTVRDE 1
#define ZALIVANJE 2
#define STOP 3
int i;
int osvezi_ekran = 1;
int stanje = IDLE;

/* ================= GLOBALNE PROMENLJIVE ================= */
unsigned int sirovi0, sirovi1, sirovi2, sirovi3;
unsigned int match_value,pauza,pauza2;
unsigned int broj,broj1,broj2,temp0, temp1, temp2, temp3;

unsigned int X, Y;
unsigned int x_vrednost, y_vrednost,ms,sekund;

unsigned int brojac_ms, stoperica;

const unsigned int AD_Xmin =220;
const unsigned int AD_Xmax =3642;
const unsigned int AD_Ymin =520;
const unsigned int AD_Ymax =3450;

/* ================= TOUCH DRIVE PINOVI ================= */
#define DRIVE_A LATCbits.LATC13
#define DRIVE_B LATCbits.LATC14

const char stop_bmp[1024] = {
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,192, 32,208, 
 208,208,208,208,208,208,208,208,208,208,208,208,208,208,208,208, 
 208,208,208,208,208,208,208,208,208,208,208,208, 32,192,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,128,224, 56,204,243,252,255,255, 
 255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255, 
 255,255,255,255,255,255,255,255,255,255,255,255,255,252,243,206, 
  56,224,128,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,128, 96,152,230,251,252,255,255,255,255,255,255, 
 255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255, 
 255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255, 
 255,252,251,230,152, 96,192,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
 192,112,156,231,249,254,255,255,255,255,199,131, 25, 61,125,125, 
 251,255,253,253,253,253,  1,  1,253,253,253,253,255, 15,  7,243, 
 249,253,253,253,249,243,  3, 15,255,255,255,  1,  1,253,253,253, 
 121,  3,135,255,255,254,249,231,156,112,192,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   1,  7, 28,115,207, 63,255,255,255,255,239,223,223,223,222,206, 
 224,241,255,255,255,255,192,192,255,255,255,255,255,248,224,231, 
 207,223,223,223,207,231,240,248,255,255,255,192,192,254,254,254, 
 254,255,255,255,255, 63,207,115, 28,  7,  1,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  3, 12, 51,239,159,127,255,255,255,255,255, 
 255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255, 
 255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255, 
 127,159,239, 51, 12,  3,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  3, 14, 25,103,159,127,255, 
 255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255, 
 255,255,255,255,255,255,255,255,255,255,255,255,127,159,103, 57, 
  14,  3,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  2,  5, 
   5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5, 
   5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  5,  2,  1,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 
};


const char zalivanje_bmp[1024] = {
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,128,192,192,224,160, 96, 96, 96,  0,112,240, 
 224,192,192,128,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
 128,128,254,238,111,103, 33, 17, 24,  8, 28, 20,112,102,196,  8, 
  28, 81,227,255,126,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  3, 
   7,  7, 29, 48,112,224,128,  0,  0,  0,  0,128,128, 32,128,225, 
 127,126, 99,192,192,128,128,128,128,  0,  0,  0,  0,128,192,192, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  1,  3,  7, 14, 28, 27, 28, 31,  3,  1, 
   1,  1,  3,  1,  3,  2,  2,  4,  7,  7, 15, 15, 25, 57, 63,  9, 
   0,224,204,222,  4, 16,  0,  0,  0,192,128,192,192,192,224, 96, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
 128,135,135,135,128,128,128,252,159, 15,  5,  5,  6,131,131,128, 
 192,192, 64,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  1,  1,  2,  6,  5,  5,  7, 15, 60,254,250, 39, 51, 49, 31, 
   5,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0, 96,224, 32, 16, 48, 16, 48, 29,159,144,176,144,144, 
 176,176,224,224,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  3, 15, 29,113, 97, 97, 33, 32, 33, 32,108,100, 
 125,  7,  3,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 
};


unsigned int rijec[6];
unsigned char tempRX;
int n=0;



/* ================= PIN INIT ================= */
void pinInit(void)
{
/* GLCD */
TRISFbits.TRISF5=0;//LCD_RST izlaz
TRISFbits.TRISF4=0;//LCD_E izlaz
TRISFbits.TRISF1=0;//LCD_RW izlaz
TRISFbits.TRISF0=0;//LCD_DI izlaz
ADPCFGbits.PCFG5=1;
TRISBbits.TRISB5=0;//LCD_CS2 izlaz
ADPCFGbits.PCFG4=1;
TRISBbits.TRISB4=0;//LCD_CS1 izlaz

//LCD_DATA P2//RB0 RB1 RB2 RB3 RD0 RD1 RD2 RD3
ADPCFGbits.PCFG0=1;
TRISBbits.TRISB0=0;//RB0
ADPCFGbits.PCFG1=1;
TRISBbits.TRISB1=0;//RB1
ADPCFGbits.PCFG2=1;
TRISBbits.TRISB2=0;//RB2
ADPCFGbits.PCFG3=1;
TRISBbits.TRISB3=0;//RB3

TRISDbits.TRISD0=0;//RD0
TRISDbits.TRISD1=0;//RD1
TRISDbits.TRISD2=0;//RD2
TRISDbits.TRISD3=0;//RD3

/* TOUCH (RB8, RB9 analog + RC13, RC14 drive) */
ADPCFGbits.PCFG8 = 0;
ADPCFGbits.PCFG9 = 0;
TRISBbits.TRISB8 = 1;
TRISBbits.TRISB9 = 1;

TRISCbits.TRISC13 = 0;
TRISCbits.TRISC14 = 0;

/* MQ3 */
ADPCFGbits.PCFG7 = 0;
TRISBbits.TRISB7 = 1;

//fotootpornik
ADPCFGbits.PCFG11 = 1;
TRISBbits.TRISB11 = 1;

/* SERVO */
TRISBbits.TRISB6 = 0;

/* PIR */
TRISDbits.TRISD8 = 1;

/* BUZZER */
TRISAbits.TRISA11 = 0;
}



void RS232_putst(register const char *str)
{
while((*str)!=0)
    {
        WriteUART1(*str);
        str++;
    }
}





/* ================= UART ================= */
void initUART1(void)
{
U1BRG = 0x0015; 
U1MODEbits.ALTIO = 0;
IEC0bits.U1RXIE=1;//omogucavamo rx1 interupt
U1STA&=0xfffc;
U1MODEbits.UARTEN = 1;
U1STAbits.UTXEN = 1;
}

void WriteUART1(unsigned int data)
{
while(!U1STAbits.TRMT);

if(U1MODEbits.PDSEL == 3)
U1TXREG = data;
else
U1TXREG = data & 0xFF;
}

void __attribute__((__interrupt__)) _U1RXInterrupt(void)
{
IFS0bits.U1RXIF = 0;
tempRX = U1RXREG;

    if(tempRX != '\0')
        rijec[n] = tempRX;
    /*else
        rijec[n] = '\0';*/
 
    if(n < 5)
        n++;
    else
        n = 0;
}

void WriteUART1dec2string(unsigned int data)
{
unsigned char temp;

temp=data/1000;
WriteUART1(temp+'0');
data=data-temp*1000;
temp=data/100;
WriteUART1(temp+'0');
data=data-temp*100;
temp=data/10;
WriteUART1(temp+'0');
data=data-temp*10;
WriteUART1(data+'0');
}

/* ================= DELAY ================= */
void Delay_ms(unsigned int vreme)
{
stoperica = 0;
while(stoperica < vreme);
}

/* ================= TIMER2 ISR ================= */
void __attribute__((__interrupt__)) _T2Interrupt(void)
{
TMR2 =0;
ms=1;//fleg za milisekundu ili prekid;potrebno ga je samo resetovati u funkciji

brojac_ms++;//brojac milisekundi
stoperica++;//brojac za funkciju Delay_ms

if (brojac_ms==1000)//sek
{
brojac_ms=0;
sekund=1;//fleg za sekundu
}
IFS0bits.T2IF = 0;
}

/* ================= ADC ISR ================= */
void __attribute__((__interrupt__)) _ADCInterrupt(void)
{
sirovi0 = ADCBUF0; // MQ3
sirovi1 = ADCBUF1; // 0
sirovi2 = ADCBUF2; // 1
sirovi3 = ADCBUF3; // fotootpornik

temp0 = sirovi0;
temp1 = sirovi1;
temp2 = sirovi2;
temp3 = sirovi3;

IFS0bits.ADIF = 0;
}

/* ================= TOUCH ================= */
void Touch_Panel(void)
{
DRIVE_A = 1;
DRIVE_B = 0;

LATCbits.LATC13=1;
LATCbits.LATC14=0;

Delay_ms(50);

x_vrednost = temp1;


LATCbits.LATC13=0;
LATCbits.LATC14=1;
DRIVE_A = 0;
DRIVE_B = 1;

Delay_ms(50);

y_vrednost = temp2;

X=(x_vrednost-161)*0.03629;
Y= ((y_vrednost-500)*0.020725);
}

/* ================= SERVO ================= */
void servo_run()
{
    
    for(i=0; i<30; i++) {
        LATBbits.LATB6 = 1;
        Delay_ms(20); 
        LATBbits.LATB6 = 0;
        Delay_ms(380);
    }
    Delay_ms(100);
    for(i=0; i<30; i++) {
        LATBbits.LATB6 = 1;
        Delay_ms(30); 
        LATBbits.LATB6 = 0;
        Delay_ms(370);
    }
    Delay_ms(100);

}


/*================= BUZZER =================*/
void bazer_zvuk()
{
    for(i=0; i<30; i++) {
        LATAbits.LATA11= 1;
        Delay_ms(200); 
        LATAbits.LATA11 = 0;
        Delay_ms(200);
    }
    
    Delay_ms(500); 
    
}

/* ================= MAIN ================= */
int main(void)
{
pinInit();
initUART1();
Init_T2();
ADCinit();
ADCON1bits.ADON = 1;

Delay_ms(50);
GLCD_LcdInit();
GLCD_ClrScr();

while(1)
{

    if (rijec[0] == 'S' && rijec[1] == 'T' && rijec[2] == 'A' && rijec[3] == 'R' && rijec[4] == 'T' && n==5){
        RS232_putst("Parametri:\r\n");
        n=0;
    
       
    

WriteUART1dec2string(sirovi0);
WriteUART1(' ');
WriteUART1dec2string(sirovi3);
WriteUART1(13);//enter
WriteUART1(10);//novi red
Delay_ms(100);

}

Touch_Panel();

switch(stanje)
{
case IDLE:
    
    // LOGIKA: Ako su ispunjeni uslovi za zalivanje (Suvo + Dan)
    if(temp0 < 2000 && temp3 < 2500)
    {
        if(osvezi_ekran != 2) // Koristimo '2' kao flag da smo u "modu za potvrdu"
        {
            GLCD_ClrScr();
            GoToXY(1,0);
            GLCD_Printf("Potrebno zalivanje");
            GLCD_Rectangle(60,47,113,57); 
            GoToXY(70,6);
            GLCD_Printf("POTVRDI");
            osvezi_ekran = 2; 
        }

        // Provera touch panela samo dok ?ekamo potvrdu
        if(X > 60 && X < 113 && Y > 6 && Y < 15)
        {
            stanje = ZALIVANJE;
            osvezi_ekran = 1; // Slede?e stanje ?e o?istiti ekran
            Delay_ms(500); 
        }
        
        
    }
    else 
    {
        // Standardni prikaz kada je sve u redu
        if(osvezi_ekran != 0) 
        {
            GLCD_ClrScr();
            GoToXY(1,0);
            GLCD_Printf("Sistem spreman");
            
            osvezi_ekran = 0; 
        }
        
        
        if(osvezi_ekran == 2) osvezi_ekran = 1;
    }
    break;

case ZALIVANJE:
    if(osvezi_ekran == 1)
        {
            GLCD_ClrScr();
            
            GLCD_DisplayPicture(zalivanje_bmp);
            osvezi_ekran = 0;
        }

servo_run();


if(PORTDbits.RD8 == 1 || temp3 > 2500 || temp0>2000)
{
Delay_ms(1000);
stanje = STOP;
osvezi_ekran = 1;
Delay_ms(1000);
}
break;

case STOP:
LATBbits.LATB6 = 0;
bazer_zvuk();
if(osvezi_ekran == 1)
        {
            GLCD_ClrScr();
            
            GLCD_DisplayPicture(stop_bmp);
            
            osvezi_ekran = 0;
        }
Delay_ms(10000);
stanje = IDLE;
osvezi_ekran = 1;
break;
}
//n=0;
}
}