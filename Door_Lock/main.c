#include"STD_TYPES.h"
#include"BIT_MATH.h"
#include"DIO_interface.h"
#include "KPD_interface.h"
#include "LCD_interface.h"
#include<avr/io.h>
#include<util/delay.h>
void Blink (u8 port , u8 pin)
{
	for (u8 i = 0; i < 10; i++)
     {
	 DIO_u8SetPinValue( port, pin, DIO_HIGH);
	 _delay_ms(100);
	 DIO_u8SetPinValue( port, pin, DIO_LOW);
	 _delay_ms(100);
     }
}
void Buzzer(u8 port, u8 pin)
{
    for (u8 i = 0; i < 15; i++) {   // 5 beeps
        DIO_u8SetPinValue(port, pin, DIO_HIGH); // Buzzer ON
        _delay_ms(200); // Beep duration
        DIO_u8SetPinValue(port, pin, DIO_LOW);  // Buzzer OFF
        _delay_ms(100); // Pause between beeps
    }
}
void Beep(u8 port, u8 pin)
{
    for (u8 i = 0; i < 2; i++)
    {
        DIO_u8SetPinValue(port, pin, DIO_HIGH); // Buzzer ON
        _delay_ms(100); // Beep duration
        DIO_u8SetPinValue(port, pin, DIO_LOW);  // Buzzer OFF
        _delay_ms(100); // Pause between beeps
    }
}



int main(void)
{

	u8 smiley[8] =
	       {0b00000,
	        0b01010,
	        0b01010,
	        0b00000,
	        0b10001,
	        0b01110,
	        0b00000,
	        0b00000};
	  u8 key;
      u16 pass = 0;
      u16 attempts = 0;
	  DIO_voidInit();
      LCD_voidInit();
  while(1)
  {
	  restart:
	  pass = 0;
	  LCD_voidClearScreen();
	  LCD_voidSendString("Enter Password", 15);
	  LCD_u8GoToxy(2, 0);
      // checking pass
	    while(1) {
	        KPD_u8GetKeyState(&key);
	        if (key != KPD_u8_KEY_NOT_PRESSED)
	        {
	            if (key >= '0' && key <= '9')
	            {
	                pass = pass * 10 + (key - '0');
	                LCD_voidSendChar(key);
	            } else if (key == 'c')
	            {
	                pass = 0;
	                LCD_voidClearScreen();
	                LCD_voidSendString("Enter Password", 15);
	                LCD_u8GoToxy(2, 0);
	            }
	            else if (key == '=')
	            {
	                break;
	            }
	            _delay_ms(200);
	        }
	    }
	    if (pass == 9047)
	    {
	           LCD_voidClearScreen();
	           Blink(DIO_u8_PORTB,DIO_u8_PIN5);
	           Beep(DIO_u8_PORTB,DIO_u8_PIN3);
	           DIO_u8SetPinValue(DIO_u8_PORTC,DIO_u8_PIN1,DIO_HIGH);
	           LCD_voidSendString("Welcome", 8);
	           LCD_voidWriteSpecialChar(LCD_u8_SPECIAL_CHAR0, 0, smiley, 1, 11);
	           _delay_ms(2000);
	           DIO_u8SetPinValue(DIO_u8_PORTC,DIO_u8_PIN1,DIO_LOW);
	           attempts = 0; // reset attempts
	     }

	     else
	     {
	            attempts++;
	            if (attempts < 3)
	            {
	                LCD_voidClearScreen();
	                Blink(DIO_u8_PORTB,DIO_u8_PIN6);
	                LCD_voidSendString("Wrong Password", 15);
	                LCD_u8GoToxy(2, 0);
	                LCD_voidSendString("Try Again", 10);
	                _delay_ms(2000);
	            }
	            else
	            {
	                LCD_voidClearScreen();
	                LCD_voidSendString("Access Denied", 14);
	                Buzzer(DIO_u8_PORTB,DIO_u8_PIN3); // buzzer alarm
	                DIO_u8SetPinValue(DIO_u8_PORTC,DIO_u8_PIN0,DIO_HIGH);
	                _delay_ms(1000);
	                DIO_u8SetPinValue(DIO_u8_PORTC,DIO_u8_PIN0,DIO_LOW);
	                while(1); // lock system
	            }
	        }
  }
}
