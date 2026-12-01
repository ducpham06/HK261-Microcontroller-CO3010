#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"

#define PARSE_WAIT_START  1
#define PARSE_BODY        2

#define COMM_WAIT_RST     11
#define COMM_WAIT_OK      12

#define MAX_BUFFER_SIZE   30
#define MAX_CMD_SIZE      10
#define RESEND_TIMEOUT_MS 3000
#define LED_TOGGLE_MS     500

extern int parser_status;
extern int comm_status;

extern uint8_t temp;
extern uint8_t buffer[MAX_BUFFER_SIZE];
extern uint8_t index_buffer;
extern uint8_t buffer_flag;

extern uint8_t command_flag;
extern char command_data[MAX_CMD_SIZE + 1];

#endif
