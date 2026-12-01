#include "command_parser.h"
#include "global.h"
#include <string.h>

static uint8_t read_index = 0;
static char cmd[MAX_CMD_SIZE + 1];
static int cmd_len = 0;

void command_parser_fsm(void) {
    char c = buffer[read_index];
    read_index++;
    if (read_index == MAX_BUFFER_SIZE) read_index = 0;
    if (read_index != index_buffer) buffer_flag = 1;

    switch (parser_status) {
    case PARSE_WAIT_START:
        if (c == '!') {
            cmd_len = 0;
            cmd[0] = '\0';
            parser_status = PARSE_BODY;
        }
        break;
    case PARSE_BODY:
        if (c == '!') {
            cmd_len = 0;
            cmd[0] = '\0';
            break;
        }
        if (c == '#') {
            strcpy(command_data, cmd);
            command_flag = 1;
            parser_status = PARSE_WAIT_START;
            break;
        }
        if (cmd_len == MAX_CMD_SIZE) {
            parser_status = PARSE_WAIT_START;
            break;
        }
        cmd[cmd_len] = c;
        cmd_len++;
        cmd[cmd_len] = '\0';
        break;
    default:
        break;
    }
}
