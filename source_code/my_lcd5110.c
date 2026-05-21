
#include "stm32f10x.h"
#include "stdint.h"

#include "my_delay.h"
#include "my_lcd5110.h"

/*************************** spi ***************************/
void spi_init(){
	// __cau hinh IO
	RCC ->APB2ENR |= (1<<2);		// cap xung clock cho port A
	GPIOA ->CRL &= 0x0fffffff;	// xoa cau hinh PA7	
	GPIOA ->CRL |= 0xb0000000;	// PA7 AF push-pull, PA7 -> (MOSI)DIN
	GPIOA ->CRL &= ~(15<<20);		// xoa cau hinh PA5
	GPIOA ->CRL |= (11<<20);		// PA5 AF push-pull, PA5 -> CLK
	GPIOA ->CRL &= ~(15<<16);		// xoa cau hinh PA4
	GPIOA ->CRL |= (3<<16);			// chan chon slave quan ly bang phan mem, PA4 GPIO output push-pull, PA4 -> CE
	// __ket thuc cau hinh IO
	
	// __cau hinh spi1
	RCC ->APB2ENR |= (1<<12);		// cap xung clock cho ngoai vi spi1
	
	// tan so clock giao tiep
	SPI1 ->CR1 |= (4<<3);				// fclock = 72M/32 = 2,25MHz
	
	// mac dinh CPOL = 0
	// mac dinh CPHA = 0
	// mac dinh truyen 8 bit
	// mac dinh truyen MSB truoc
	
	// chan NSS
	SPI1 ->CR1 |= (1<<9);				// quan ly bang phan mem
	SPI1 ->CR1 |= (1<<8);				// set bit SSI de khong vao trang thai loi master
	
	// ngoai vi SPI
	SPI1 ->CR1 |= (1<<2);				// lam master
	
	// mac dinh full-duplex
		
	// bat ngoai vi
	SPI1 ->CR1 |= (1<<6);
	//__ket thuc cau hinh spi1
	
}

void spi_truyen_byte(uint8_t data){// ghi byte vao DR

	while((SPI1 ->SR & (1<<1)) == 0);	// doi co TXE = 1
	SPI1 ->DR = data;									// ghi byte can truyen vao DR

}
/*************************** spi ***************************/


/************************* lcd 5110 ************************/
void lcd_5110_init(){
	
	delay_init ();
	
	// __cau hinh IO
	RCC ->APB2ENR |= (1<<2);		// cap xung clock cho port A
	GPIOA ->CRL &= ~(15<<24);		// xoa cau hinh PA6
	GPIOA ->CRL |= (3<<24);			// PA6 GPIO output push-pull, PA6 -> D/C
	GPIOA ->CRL &= ~(15<<12);		// xoa cau hinh PA3
	GPIOA ->CRL |= (3<<12);			// PA3 GPIO output push-pull, PA3 -> RST
	// __ket thuc cau hinh IO
	
	// reset
	GPIOA ->BSRR |= (1<<3);
	delay_ms (30);
	GPIOA ->BSRR |= (1<<19);
	delay_1us();
	GPIOA ->BSRR |= (1<<3);
	
	// cau hinh lcd 5110
	uint8_t lcd_lenh_init[5] = {0x21, 0x13, 0xC1, 0x20, 0x0C};// cac lenh cau hinh: PD=0, V=0, Mux 1:48, do tuong phan 65, bit 1 thi sang
	GPIOA ->BSRR |= (1<<22);																	// reset chan DC
	uint8_t i=0;
	for(i=0; i<5; i++){																				// ghi lan luot 5 lenh vao DR de truyen
		spi_truyen_byte(lcd_lenh_init[i]);
	}
	while((SPI1 ->SR & (1<<7)) != 0);													// cho den khi lenh cuoi duoc truyen xong, co BSY = 0
	
}

void spi_truyen_lenh_den_lcd_5110(uint8_t x[], uint8_t y){// truyen y pt cua mang x
	
	GPIOA ->BSRR |= (1<<22);					// reset chan DC
	uint8_t i=0;
	for(i=0; i<y; i++){								// ghi lan luot y byte vao DR de truyen
		spi_truyen_byte(x[i]);
	}
	while((SPI1 ->SR & (1<<7)) != 0);	// cho den khi byte cuoi duoc truyen xong, co BSY = 0

}

void lcd_5110_xoa_man_hinh(){

	GPIOA ->BSRR |= (1<<6);						// set chan DC
	int i=0;
	for(i=0; i<504; i++){							// ghi 6x84 = 504 byte
		spi_truyen_byte(0x00);					// lien tuc ghi byte 0x00 ra man hinh
	}																	// sau moi mot byte con tro tu dong tang

	while((SPI1 ->SR & (1<<7)) != 0); // cho den khi byte cuoi duoc truyen xong, co BSY = 0

}

void lcd_5110_vi_tri_con_tro(uint8_t y, uint8_t x){// Y: hang, X: cot, voi 0<=Y<=5, 0<=X<=83

	uint8_t vi_tri_init[3];
	vi_tri_init [0] = 0x20;
	vi_tri_init [1] = 0x40 | y;
	vi_tri_init [2] = 0x80 | x;
	spi_truyen_lenh_den_lcd_5110 (vi_tri_init, 3);

}

void spi_truyen_data_den_lcd_5110(uint8_t x[], uint8_t y){// truyen y pt cua mang x
	
	GPIOA ->BSRR |= (1<<6);						// set chan DC
	uint8_t i=0;
	for(i=0; i<y; i++){								// ghi lan luot y byte vao DR de truyen
		spi_truyen_byte(x[i]);
	}
	while((SPI1 ->SR & (1<<7)) != 0);	// cho den khi byte cuoi duoc truyen xong, co BSY = 0

}
/************************* lcd 5110 ************************/


/******************** lcd 5110 va ky tu ********************/
void lcd_5110_hien_thi_ky_tu(char c, uint8_t y, uint8_t x){// hien thi ky tu c tai hang y cot x
	
	lcd_5110_vi_tri_con_tro(y, x);
	
	GPIOA ->BSRR |= (1<<6);							// set chan DC
	uint8_t i=0;
	for(i=0; i<6; i++){									// ghi lan luot 6 byte vao DR de truyen
		spi_truyen_byte(ASCII[c-0x20][i]);
	}
	while((SPI1 ->SR & (1<<7)) != 0);		// cho den khi byte cuoi duoc truyen xong, co BSY = 0

}

void lcd_5110_hien_thi_chuoi(char *str, uint8_t y, uint8_t x){// hien thi chuoi bat dau tai hang y cot x

	lcd_5110_vi_tri_con_tro(y, x);
	
	GPIOA ->BSRR |= (1<<6);										// set chan DC
	while( *str != '\0'){											// *str la du lieu noi str chi toi
		uint8_t i=0;
		for(i=0; i<6; i++){											// ghi lan luot 6 byte vao DR de truyen
			spi_truyen_byte(ASCII[*str-0x20][i]);
		}
		str++;
	}
	while((SPI1 ->SR & (1<<7)) != 0);					// cho den khi byte cuoi duoc truyen xong, co BSY = 0

}
/******************** lcd 5110 va ky tu ********************/
