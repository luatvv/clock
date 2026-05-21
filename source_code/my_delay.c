#include "stdint.h"
#include "stm32f10x.h"
#include "my_delay.h"

void delay_init(){
	/* system clock, clock AHB 72MHz */
	
	SysTick ->CTRL |= (1<<2); 							// clock AHB, khong tao ngat
	SysTick ->LOAD = 72-1;									// 1 chu ky la 1/72M s, 72 chu ky la 1us
}

void delay_1us(){

	SysTick ->CTRL |= (1<<0);								// bat se tai load vao val, bat dau chuyen trang thai
		
	while((SysTick ->CTRL & (1<<16)) == 0);	// doi den khi flag bang 1, sau phep & thi kq chi == 0 or != 0
	
	SysTick ->CTRL &= ~(1<<0);							// ta bo dem
	SysTick ->VAL = 0;											// theo pm dieu nay cung xoa flag ve 0, truoc khi bat en =0, flag=0, val=0
}

void delay_ms(uint32_t time){
	int i=0;
	time = time*1000;
	for(i=0; i<time; i++){
		delay_1us ();
	}
}
