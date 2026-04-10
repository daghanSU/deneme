#define F_CPU 16000000UL
#include <avr/interrupt.h>
#include <util/delay.h>

void init_display();
void init_timer0();
void init_INT7();

volatile uint8_t lcdptr=0, lcdcmd=0xC0, lcdoff=0;
volatile uint8_t count = 0;

unsigned char LCDline[32]={"EE308 Board v3.0Count -------> 0"};
const char LookUp[16] ={"0123456789ABCDEF"};

int main(void)
{
    init_display();
    init_timer0();
    init_INT7();
        
    while(1)
    {
        
    }
}

void init_INT7()
{
    DDRE  &= ~(1 << PE7);      // PE7 giriş
    EICRB |= (1 << ISC71);     // yükselen kenar
    EICRB |= (1 << ISC70);     // rising edge
    EIMSK |= (1 << INT7);      // INT7 aktif
}

ISR(INT7_vect)
{
    LCDline[31] = LookUp[(count++) & 0x0F];
}

void init_display()
{
    DDRA = 0xFF;
    PORTC &= 0xAF;
    DDRC  |= 0x50;
    PORTC &= 0xBF;
    PORTA = 0x38;
    PORTC |= 0x10;
    PORTC &= 0xEF;
    PORTA = 0x0C;
    PORTC |= 0x10;
    PORTC &= 0xEF;
    PORTA = 0x01;
    PORTC |= 0x10;
    PORTC &= 0xEF;
    _delay_ms(2);
}

void init_timer0()
{
    TCCR0B |= (1<<CS02)|(1<<CS00);
    TCNT0 = 0;
    TIMSK0 |= (1 << TOIE0);
}

ISR(TIMER0_OVF_vect)
{
    if(lcdptr==16) {
        PORTC &= 0xBF;
        PORTA = lcdcmd;
        lcdptr = 0;
        lcdcmd ^= 0x40;
        lcdoff ^= 0x10;
    }
    else {
        PORTC |= 0x40;
        PORTA = LCDline[lcdoff+lcdptr];
        PORTC |= 0x10;
        lcdptr++;
    }
    PORTC |= 0x10;
    PORTC &= 0xEF;
}