#define F_CPU 4000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <LCD.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <avr/eeprom.h>

int count = 0;
int count_old = -1;
int count_new = 0;
int last_count;
int display = 0;
int eeprom_write;
int eeprom_read;
char eeprom_read_char[10];
char last_count_char[10];
char count_char[10];
char count_char_full[20];
int main()
{
  DDRD = 0x00;
  DDRC = 0xFF;
  lcd_init();
  lcd_start();
    
  display = 1;

  lcd_send(0x80,"    EEPROM");
  _delay_ms(2000);
  lcd_send(0xC0,"                  ");
  
  eeprom_read = eeprom_read_word((uint16_t *)0);

  sprintf(eeprom_read_char,"LAST COUNT:%u",eeprom_read);
  lcd_send(0x80,eeprom_read_char);
  _delay_ms(2000);
  
  while(1)
  {
    if(PIND & (1<<PD6))
    {
      PORTC |= (1<<PC0);
      count += 1;
    }

    else
    {
      PORTC &= ~(1<<PC0);
    }
    if(PIND & (1<<PD7))
    {
      PORTC |= (1<<PC0);
      count -= 1;
    }

    else
    {
        PORTC &= ~(1<<PC0);
    }
    
    if(count_old != count)
    {
      sprintf(count_char,"COUNT:%u",count);
      lcd_send(0x80,count_char);
      count_old = count;
      eeprom_write_word((uint16_t *)0,count_old);

    }

    
    last_count = count_old;
    
  }
}