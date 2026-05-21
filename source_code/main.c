#include "stm32f10x.h"                  // Device header

#include "FreeRTOS.h"                   // ARM.FreeRTOS::RTOS:Core
#include "task.h"                       // ARM.FreeRTOS::RTOS:Core
#include "semphr.h"                     // ARM.FreeRTOS::RTOS:Core

#include "stdint.h"

#include "my_peripheral.h"
#include "my_lcd5110.h"
#include "my_bitmap.h"

uint8_t gio = 0;
uint8_t phut = 0;
uint8_t giay = 0;

char* str1 = "setting time";
uint8_t flag1 = 0;
uint8_t flag2 = 0;
uint8_t count_flag0 = 0;
SemaphoreHandle_t xSemaphoreflag0;

void Task_clock(void *pvParameters);
void Task_setting(void *pvParameters);

int main(){

	rtc_init();
	exti_init();
	spi_init();
	lcd_5110_init();
	lcd_5110_xoa_man_hinh();

	// lay thoi gian tu CNT
	RTC ->CRL &= ~(1<<0); 															// xoa co second
	while((RTC ->CRL & (1<<0))==0);											// doi co
	uint32_t cnt = (RTC->CNTL) + ((RTC->CNTH)<<16) + 1;	// 1 thoi gian su ly
	cnt = cnt%86400;
	gio = cnt/3600; cnt = cnt%3600;
	phut = cnt/60; cnt = cnt%60;
	giay = cnt;
		
	xSemaphoreflag0 = xSemaphoreCreateBinary();

	xTaskCreate(Task_clock, "hien thi dong ho", 128, NULL, 1, NULL);
	xTaskCreate(Task_setting, "cai dat thoi gian", 128, NULL, 2, NULL);
	vTaskStartScheduler();
	
	while(1){
	}
}

void Task_clock(void *pvParameters){

	while(1){
		// cap nhat thoi gian sau moi giay
		RTC ->CRL &= ~(1<<0); 														// xoa co seconf
		while((RTC ->CRL & (1<<0))==0);										// doi co
		giay ++;
		if(giay == 60){
			giay = 0;
			phut ++;
			if(phut == 60){
				phut = 0;
				gio ++;
				if(gio == 24){
					gio = 0;
				}
			}
		}
		
		// hien thi clock
		uint8_t temp_giay = (giay*5)%60;
		clock_bitmap(temp_giay);																			// tao bit map hien thi
		lcd_5110_hien_thi_bitmap_clock(6, 48, bitmap_clock_hien_thi);	// hien thi bit map
		reset_bitmap_clock();																					// xoa bit map hien thi tren vkd			
		
		// hien thi gio, phut
		lcd_5110_vi_tri_con_tro(4, 9);																// thay doi vi tri con tro
		gia_tri_thoi_gian_sang_hien_thi(gio, phut, giay, 6);					// tao mang hien thi thoi gian
		spi_truyen_data_den_lcd_5110(hien_thi_thoi_gian, 30);					// truyen mang den lcd 5110		
	
	}
}

void Task_setting(void *pvParameters){

	uint8_t count = 0;
	while(1){
		
		if(count_flag0 == 0){// block task neu khong co semaphore
			
			// cap nhat cnt sau khi cai dat
			while((RTC ->CRL & (1<<5))==0);												// doi cho viec ghi truoc do hoan tat
			RTC ->CRL |= (1<<4);																	// vao che do cau hinh
			uint32_t temp_cnt = ((uint32_t)gio*3600)+((uint16_t)phut*60)+giay; 
			RTC ->CNTH = temp_cnt >> 16;
			RTC ->CNTL = temp_cnt & 0x0000ffff;
			RTC ->CRL &= ~(1<<4);																	// thoat che do cau hinh
			while((RTC ->CRL & (1<<5))==0);												// doi cho viec ghi hoan tat
			
			// xoa ma hinh
			lcd_5110_xoa_man_hinh();															// truoc khi block xoa man hinh de task sau dung
			xSemaphoreTake(xSemaphoreflag0, portMAX_DELAY);
			lcd_5110_xoa_man_hinh();															// sau khi het block xoa man hinh truoc do
			
			// hien thi cai dat
			lcd_5110_hien_thi_chuoi(str1, 0, 0);
			lcd_5110_vi_tri_con_tro(1, 0);												// thay doi vi tri con tro
			gia_tri_thoi_gian_sang_hien_thi(gio, phut, giay, 0);	// tao mang hien thi thoi gian
			spi_truyen_data_den_lcd_5110(hien_thi_thoi_gian, 48);	// truyen mang den lcd 5110
			
		}else{
			
			if(flag1 == 1){	// thay doi vi tri cai dat
				count++;
				if(count >= 6){
					count = 0;
				}
				flag1 = 0;
			
				lcd_5110_vi_tri_con_tro(1, 0);														// thay doi vi tri con tro
				gia_tri_thoi_gian_sang_hien_thi(gio, phut, giay, count);	// tao mang hien thi thoi gian
				spi_truyen_data_den_lcd_5110(hien_thi_thoi_gian, 48);			// truyen mang den lcd 5110		
			
			}
			
			if(flag2 == 1){	// thay doi gia tri cai dat
				flag2 = 0;
				if(count == 0){
					gio = gio + 10;
				}else{
					if(count == 1){
						gio++;
					}else{
						if(count == 2){
							phut = phut + 10;
						}else{
							if(count == 3){
								phut++;
							}else{
								if(count == 4){
									giay = giay + 10;
								}else{
									if(count == 5){
										giay++;
									}
								}
							}
						}
					}
				}
			
				gio=gio%24;
				phut=phut%60;
				giay=giay%60;
				
				lcd_5110_vi_tri_con_tro(1, 0);														// thay doi vi tri con tro
				gia_tri_thoi_gian_sang_hien_thi(gio, phut, giay, count);	// tao mang hien thi thoi gian
				spi_truyen_data_den_lcd_5110(hien_thi_thoi_gian, 48);			// truyen mang den lcd 5110					
			}
		}

	}
}

void EXTI0_IRQHandler(void){
  if (EXTI->PR & (1 << 0)){	// kiem tra lai xem co phai ngat tren line 0 khong
		EXTI->PR |= (1 << 0);  	// clear bit pending bang cach ghi 1
		count_flag0++;					// set co
		if(count_flag0 ==1){		// giu mot semaphore
			BaseType_t xHigherPriorityTaskWoken = pdFALSE;
			xSemaphoreGiveFromISR(xSemaphoreflag0, &xHigherPriorityTaskWoken);
			portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
		}else{
			count_flag0 = 0;
		}
  }
}

void EXTI1_IRQHandler(void){
  if (EXTI->PR & (1 << 1)){	// kiem tra lai xem co phai ngat tren line 1 khong
		EXTI->PR |= (1 << 1);  	// clear bit pending bang cach ghi 1
		flag1 = 1;							// set co
  }
}

void EXTI2_IRQHandler(void){
  if (EXTI->PR & (1 << 2)){	// kiem tra lai xem co phai ngat tren line 2 khong
		EXTI->PR |= (1 << 2);  	// clear bit pending bang cach ghi 1
		flag2 = 1;							// set co
  }
}
