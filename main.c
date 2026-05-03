/*
 *	Project Owner	: TU Chemnitz
 *	Project Name	: ASE Tutorial Unit-2
 *	File Name		: main.c
 *	Author			: ASE Admin
 *  Created on		: 25 Feb 2024
 */

/* Includes ******************************************************************/
#include "init.h"

#define BUF_ENGINE_ON   8
#define BUF_SPEED       9
#define BUF_RPM         10
#define BUF_LIGHTS      11


/* Global variables **********************************************************/
int speed = 0;
int rpm = 8000;

static uint8_t engine_on = 0;
static uint8_t rpm_down = 1;
static uint8_t blink_state = 0;


void can_send_engine_on(void){

	/* TO-DO: your task implementations **************************************/

	CAN_0.BUF[BUF_ENGINE_ON].MSG_CS.B.CODE = 0x8;      /* inactive before update */

    CAN_0.BUF[BUF_ENGINE_ON].MSG_CS.B.IDE = 1;         /* extended frame */
    CAN_0.BUF[BUF_ENGINE_ON].MSG_CS.B.SRR = 1;         /* required for extended Tx */
    CAN_0.BUF[BUF_ENGINE_ON].MSG_CS.B.RTR = 0;         /* data frame */

    CAN_0.BUF[BUF_ENGINE_ON].MSG_ID.B.STD_ID = 0;
    CAN_0.BUF[BUF_ENGINE_ON].MSG_ID.B.EXT_ID = 0xDA0;  /* Engine On ID */

    CAN_0.BUF[BUF_ENGINE_ON].MSG_CS.B.LENGTH = 0;      /* no payload */

    CAN_0.BUF[BUF_ENGINE_ON].MSG_CS.B.CODE = 0xC;      /* transmit once */

    LED_Tx ^= 1;
}

void standard_frame(int buffer,int message){
	CAN_0.BUF[buffer].MSG_CS.B.IDE = 0;           // standard frame
    CAN_0.BUF[buffer].MSG_ID.B.STD_ID = message;
    CAN_0.BUF[buffer].MSG_ID.B.EXT_ID = 0;
    CAN_0.BUF[buffer].MSG_CS.B.RTR = 0;
}

void can_send_speed(int value){
	/* TO-DO: your task implementations **************************************/
	uint8_t speed_value;
	
	speed_value = (uint8_t)((value * 240) / 4095);


	// standard_frame(BUF_SPEED,0x5A0);
	CAN_0.BUF[BUF_SPEED].MSG_CS.B.CODE = 0x8;
	CAN_0.BUF[BUF_SPEED].MSG_CS.B.IDE = 0;           // standard frame
    CAN_0.BUF[BUF_SPEED].MSG_ID.B.STD_ID = 0x5A0;
    CAN_0.BUF[BUF_SPEED].MSG_ID.B.EXT_ID = 0;
    CAN_0.BUF[BUF_SPEED].MSG_CS.B.RTR = 0;

    CAN_0.BUF[BUF_SPEED].MSG_CS.B.LENGTH = 1;
    CAN_0.BUF[BUF_SPEED].DATA.B[0] = speed_value;
    CAN_0.BUF[BUF_SPEED].MSG_CS.B.CODE = 0xC;


}

void can_send_rpm(int value){
	/* TO-DO: your task implementations **************************************/

	standard_frame(BUF_RPM,0x280);

    CAN_0.BUF[BUF_RPM].MSG_CS.B.LENGTH = 2;
    CAN_0.BUF[BUF_RPM].DATA.B[0] = value & 0xFF;          // lower byte
    CAN_0.BUF[BUF_RPM].DATA.B[1] = (value >> 8) & 0xFF;   // higher byte

    CAN_0.BUF[BUF_RPM].MSG_CS.B.CODE = 0xC;

	// SIU.GPDO[PCR_LED_U2].R ^= 1;

}

void can_send_lights(void){
	/* TO-DO: your task implementations **************************************/

    uint8_t light_msg = 0x00;

    if ( SW1 == 0 && SW2 == 0)
    {
        light_msg = 0x00;
        LED_U1 = 0;
        LED_U3 = 0;
    }
    else if (SW1 == 0 && SW2 == 1)
    {
        light_msg = 0x01;
        LED_U1 = blink_state;
        LED_U3 = 0;
    }
    else if (SW1 == 1 && SW2 == 0)
    {
        light_msg = 0x02;
        LED_U1 = 0;
        LED_U3 = blink_state;
    }
    else
    {
        light_msg = 0x03;
        LED_U1 = blink_state;
        LED_U3 = blink_state;
    }


	standard_frame(BUF_LIGHTS, 0x470);

    CAN_0.BUF[BUF_LIGHTS].MSG_CS.B.LENGTH = 1;
    CAN_0.BUF[BUF_LIGHTS].DATA.B[0] = light_msg;
    CAN_0.BUF[BUF_LIGHTS].MSG_CS.B.CODE = 0xC;

}

void can_send(void){

	/* TO-DO: your task implementations **************************************/
  
    static uint8_t send_counter = 0;
    static uint8_t blink_counter = 0;
   if (!engine_on)
    {
        return;
    }
	blink_counter++;

    if (blink_counter >= 50)   // 50 × 10 ms = 500 ms
    {
        blink_counter = 0;
        blink_state ^= 1;
    }

    send_counter++;

    if (send_counter >= 10)    // 10 × 10 ms = 100 ms
    {
        send_counter = 0;
        
        can_send_engine_on();
        can_send_speed(POT);
        can_send_rpm(rpm);
        can_send_lights();
    }
	

	/*************************************************************************/
}


/*
 * @brief	Main program
 *
 * @param	void
 * @retval	int
 */
int main(void) {
	/* peripherals initialization */
	peripheralsInit();
    // uint8_t counter = 0;

	/* TO-DO: your task implementations **************************************/

	/* Configure and start timer channels */
	/* PIT timer channel 1, period = 1000 ms */

	/*************************************************************************/


	/* main program */
	while(1){
		/* System function */
		systemFunction();

		/* TO-DO: your task implementations **********************************/

		can_send();

		
		/*********************************************************************/

		/* 10 ms OS delay */
		osalThreadDelayMilliseconds(10UL);
	}
}


/*
 * @brief	CAN receive interrupt
 *
 * @param   CANDriver   canp	The CAN controller which received a message
 * @param	CANRxFrame	crfp	The message which was received
 * @retval	void
 */
void can_receive(CANRxFrame crfp) {
    if(crfp.IDE == CAN_IDE_STD) // a standard message frame has been received
    {
        /* TO-DO: your task implementations ******************************/

		
		LED_Rx ^=1;

        if (crfp.SID ==  0x11) // check the Message ID
        {
			engine_on = 1;
			LED_U1 ^=1;
			LED_P = 1;
        }
		else  if (crfp.SID ==  0x10) // check the Message ID
        {
			engine_on = 0;
			LED_P = 0;

            LED_U1 = 0;
            LED_U3 = 0;
        }

		
    }
}


/*
 * @brief	PIT timer channel 1 IRQ callback
 *
 * @param	void
 * @retval	void
 */
void PIT_Channel_1(void){
	/* TO-DO: your task implementations **************************************/
	if (!engine_on)
    {
        return;
    }
	
    if (rpm_down)
    {
        if (rpm > 0)
        {
            rpm -= 250;
        }
        else
        {
            rpm_down = 0;
            rpm += 250;
        }
		
    }
    else
    {
        if (rpm < 8000)
        {
            rpm += 250;
        }
        else
        {
            rpm_down = 1;
            rpm -= 250;
        }
    }


}


/*
 * @brief	PIT timer channel 2 IRQ callback
 *
 * @param	void
 * @retval	void
 */
void PIT_Channel_2(void){
	/* TO-DO: your task implementations **************************************/
 blink_state ^= 1;

}


/*
 * @brief	PIT timer channel 3 IRQ callback
 *
 * @param	void
 * @retval	void
 */
void PIT_Channel_3(void){
	/* TO-DO: your task implementations **************************************/


}
