#ifndef __my_lcd5110__
#define __my_lcd5110__

#include "font.h"

/*************************** spi ***************************/
void spi_init(void);
void spi_truyen_byte(uint8_t data);
/*************************** spi ***************************/


/************************* lcd 5110 ************************/
void lcd_5110_init(void);
void spi_truyen_lenh_den_lcd_5110(uint8_t x[], uint8_t y);
void lcd_5110_xoa_man_hinh(void);
void lcd_5110_vi_tri_con_tro(uint8_t y, uint8_t x);
void spi_truyen_data_den_lcd_5110(uint8_t x[], uint8_t y);
/************************* lcd 5110 ************************/


/******************** lcd 5110 va ky tu ********************/
// xay dung phong chu
void lcd_5110_hien_thi_ky_tu(char c, uint8_t y, uint8_t x);
void lcd_5110_hien_thi_chuoi(char *str, uint8_t y, uint8_t x);
/******************** lcd 5110 va ky tu ********************/


#endif // __my_lcd5110__
