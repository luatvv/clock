#ifndef __my_bitmap__
#define __my_bitmap__

#include "stdint.h"

/**************************************************** bitmap clock ******************************************************/
extern const uint8_t bitmap_clock_moc[6][48];
extern uint8_t bitmap_clock_hien_thi[6][48];
extern const uint8_t bitmap_clock_so_0[3][2];
extern const uint8_t bitmap_clock_so_5[3][9];
extern const uint8_t bitmap_clock_so_10[2][17];
extern const uint8_t bitmap_clock_so_15[2][17];
extern const uint8_t bitmap_clock_so_20[2][17];
extern const uint8_t bitmap_clock_so_25[3][9];
extern const uint8_t bitmap_clock_so_30[3][2];
extern const uint8_t bitmap_clock_so_35[3][9];
extern const uint8_t bitmap_clock_so_40[2][17];
extern const uint8_t bitmap_clock_so_45[2][17];
extern const uint8_t bitmap_clock_so_50[2][17];
extern const uint8_t bitmap_clock_so_55[3][9];
/**************************************************** bitmap clock ******************************************************/

/*************************************************function bitmap clock *************************************************/
void clock_bitmap(uint8_t g);// tao bit map clock tuong ung cho gia tri giay = 0, 5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55
void lcd_5110_hien_thi_bitmap_clock(uint8_t y, uint8_t x, uint8_t bit_map[y][x]);// hien thi mang 2 chieu y hang x cot
void reset_bitmap_clock(void);// xoa bit map clock vi ham tao bit map clck su dung phep or, vi or se giu lai bit map truoc
/*************************************************function bitmap clock *************************************************/

/********************************************* thoi gian ************************************************/
//extern uint8_t hien_thi_thoi_gian[30];
extern uint8_t hien_thi_thoi_gian[48];
/********************************************* thoi gian ************************************************/

/********************************************* hanm thoi gian *******************************************/
//void gia_tri_thoi_gian_sang_hien_thi(uint8_t gio, uint8_t phut);// tao mang hien thi thoi gian
void gia_tri_thoi_gian_sang_hien_thi(uint8_t gio, uint8_t phut, uint8_t giay, uint8_t count);
/********************************************* hanm thoi gian *******************************************/	

#endif // __my_bitmap__
