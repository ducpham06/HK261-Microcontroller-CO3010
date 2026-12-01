#include "global.h"

int parser_status = PARSE_WAIT_START;
int comm_status = COMM_WAIT_RST;

uint8_t temp = 0;
uint8_t buffer[MAX_BUFFER_SIZE];
uint8_t index_buffer = 0;
uint8_t buffer_flag = 0;

uint8_t command_flag = 0;
char command_data[MAX_CMD_SIZE + 1];
