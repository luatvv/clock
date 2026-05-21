#include "stm32f10x.h"
#include "my_peripheral.h"

/************************************** rtc init ******************************************/
void rtc_init(){
	
	// cap quyen truy cap vao backup domain
	RCC ->APB1ENR |= (1<<28);							// cap xung clock cho ngoai vi PWR
	PWR ->CR |= (1<<8);										// set bit DBP, cap quyen truy cap vao mien du phong
	
	// cap xung clock cho ngoai vi backup domain
	RCC ->APB1ENR |=(1<<27);	
	if(BKP ->DR1 == 0){										// neu chua cau hinh lan nao
		BKP ->DR1 = 0x0001;
		
		// RTCCLK
		RCC ->BDCR |= (1<<8); 							// LSE
		RCC ->BDCR |= (1<<0);								// bat bo dao dong
		while((RCC ->BDCR & (1<<1)) == 0);	// cho bo dao dong on dinh
		RCC ->BDCR |= (1<<15);							// cho phep clock den bo RTC
		
		// cau hinh PRL, CNT, ALR
		while((RTC ->CRL & (1<<5))==0);			// doi cho viec ghi truoc do hoan tat
		RTC ->CRL |= (1<<4);								// vao che do cau hinh
		
		RTC ->PRLH = 0x0000;
		RTC ->PRLL = 0x7fff;								// chia tan 32768-1 duoc 1s
				
		RTC ->CNTH = 0x0000;
		RTC ->CNTL = 0x0000;								// 0x00000000
		
		// alarm mach dinh la 0xffffffff
	
		RTC ->CRL &= ~(1<<4);								// thoat che do cau hinh
		while((RTC ->CRL & (1<<5))==0);			// doi cho viec ghi hoan tat
		
	}
	
	// ngat mach dinh la khong tao ngat bang co

}
/************************************** rtc init ******************************************/

/************************************* exti init ******************************************/
void exti_init(){
	RCC -> APB2ENR |= (1<<2);				// cap clock cho gpioa
	GPIOA ->CRL = 0;								// xoa cau hinh mac dinh 0x4444444
	GPIOA ->CRL |= 0x00000888;			// pa0, pa1, pa2 input pull up/down
	GPIOA ->ODR |= 0x00000007;			// pa0, pa1, pa2 input pull-up
	
	RCC ->APB2ENR |= (1<<0);				// cap clock cho chuc nang thay the AFIO
	AFIO ->EXTICR[0] |= (0<<11);		// ket noi line 0 -> pa0, line 1 -> pa1, line 2 -> pa2, 4 thang ghi tu 0 den 3

	EXTI ->FTSR |= ((1<<0)|(1<<1)|(1<<2));	// phat hien suon am tren line 0, 1, 2
	EXTI ->PR |= ((1<<0)|(1<<1)|(1<<2));		// phai xoa cac bit peding vi gia tri mac dinh la khong xac dinh
																					//	nen co the ton tai ngat tu truoc do chua duoc xu ly
	EXTI ->IMR |= ((1<<0)|(1<<1)|(1<<2));		// bit mask = 1 cho cac tin hieu tuong ung
	
	
	NVIC ->IP[6] = (1<<4);					// muc uu tien 1 cho ngat so 6, priority 16=8s0: 8 bit deu la Preemption priority 0 bit Subpriority, 16 = 0x00010000
	NVIC ->ISER[0] |= (1<<6);				// cho phep tin hieu ngat den bo NVIC

	NVIC ->IP[7] = (1<<4);					// muc uu tien 1 cho ngat so 7
	NVIC ->ISER[0] |= (1<<7);				// cho phep tin hieu ngat den bo NVIC
	
	NVIC ->IP[8] = (1<<4);					// muc uu tien 1 cho ngat so 8
	NVIC ->ISER[0] |= (1<<8);				// cho phep tin hieu ngat den bo NVIC

}
/************************************* exti init ******************************************/
