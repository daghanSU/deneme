/*
 * EE 308 - Microcomputer Based System Design
 * In-Lab Assignment #2 - Decimal Counter on LCD
 * Lab Number : __
 * Group Number: __
 * Student ID(s): __
 */

#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

void init_display();
void init_timer0();
void init_TIMER1();
void init_PCINT();

volatile uint8_t lcdptr=0, lcdcmd=0xC0, lcdoff=0;
volatile uint8_t tmt = 0;
volatile uint8_t started = 0;
uint8_t counter = 0;

unsigned char LCDline[32]={"                              00"};
const char LookUp[10] ={"0123456789"};

int main(void)
{
    init_display();
    init_timer0();
    init_TIMER1();
    init_PCINT();
    
    sei();
    
    while(1)
    {
        if(started && tmt)
        {
            tmt = 0;
            counter++;
            if(counter > 99)
                counter = 0;
            LCDline[30] = LookUp[counter / 10];
            LCDline[31] = LookUp[counter % 10];
        }
    }
}

void init_PCINT()
{
    DDRB  &= ~(0x0F);
    PORTB |=  (0x0F);
    PCICR  |= (1 << PCIE0);
    PCMSK0 |= 0x0F;
}

ISR(PCINT0_vect)
{
    started = 1;
}

void init_TIMER1()
{
    TCCR1B |= (1<<CS12)|(1<<CS10)|(1<<WGM12);
    OCR1AH = 0x3D;
    OCR1AL = 0x08;
    TIMSK1 |= (1 << OCIE1A);
}

ISR(TIMER1_COMPA_vect)
{
    tmt = 1;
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