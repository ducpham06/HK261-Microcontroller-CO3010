#include "uart_communication.h"
#include "global.h"
#include "software_timer.h"
#include <stdio.h>
#include <string.h>

extern UART_HandleTypeDef huart2;
extern ADC_HandleTypeDef hadc1;

static char packet[20];
static int packet_len = 0;

void uart_communication_fsm(void) {
    int got_rst = command_flag == 1 && strcmp(command_data, "RST") == 0;
    int got_ok = command_flag == 1 && strcmp(command_data, "OK") == 0;
    command_flag = 0;

    switch (comm_status) {
    case COMM_WAIT_RST:
        if (got_rst) {
            packet_len = sprintf(packet, "!ADC=%lu#\r\n", HAL_ADC_GetValue(&hadc1));
            HAL_UART_Transmit(&huart2, (uint8_t *)packet, packet_len, 100);
            setTimer(TIMER_RESEND, RESEND_TIMEOUT_MS);
            comm_status = COMM_WAIT_OK;
        }
        break;
    case COMM_WAIT_OK:
        if (got_ok) {
            setTimer(TIMER_RESEND, 0);
            comm_status = COMM_WAIT_RST;
            break;
        }
        if (got_rst) {
            packet_len = sprintf(packet, "!ADC=%lu#\r\n", HAL_ADC_GetValue(&hadc1));
            HAL_UART_Transmit(&huart2, (uint8_t *)packet, packet_len, 100);
            setTimer(TIMER_RESEND, RESEND_TIMEOUT_MS);
            break;
        }
        if (isTimerExpired(TIMER_RESEND)) {
            HAL_UART_Transmit(&huart2, (uint8_t *)packet, packet_len, 100);
            setTimer(TIMER_RESEND, RESEND_TIMEOUT_MS);
        }
        break;
    default:
        break;
    }
}
