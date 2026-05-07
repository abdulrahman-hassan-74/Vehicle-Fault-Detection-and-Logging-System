//#include "lcd.h"
//#include <util/delay.h>
//
//int main(void)
//{
//    /* Initialize LCD */
//    LCD_init();
//
//    while (1)
//    {
//        /* Display four test lines */
//        LCD_displayStringRowColumn(0, 0, "This is Line 1");
//        LCD_displayStringRowColumn(1, 0, "This is Line 2");
//        LCD_displayStringRowColumn(2, 0, "This is Line 3");
//        LCD_displayStringRowColumn(3, 0, "This is Line 4");
//
//        _delay_ms(3000);  // Wait 3 seconds
//
//        /* Clear and test another pattern */
//        LCD_clearScreen();
//        LCD_displayStringRowColumn(0, 0, "LCD 16x4 TEST OK");
//        LCD_displayStringRowColumn(1, 0, "Row Mapping Check");
//        LCD_displayStringRowColumn(2, 0, "by Mohamed Tarek");
//        LCD_displayStringRowColumn(3, 0, "Modified Version");
//
//        _delay_ms(3000);
//
//        /* Clear again for next loop */
//        LCD_clearScreen();
//    }
//}
