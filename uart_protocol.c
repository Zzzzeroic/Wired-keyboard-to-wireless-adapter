#include "uart_protocol.h"
#include "CH58x_common.h"
#include "DevReport.h"
#include "string.h"
#include "MyStruct.h"
#include "MyGlobal.h"

const char* type0_keyboard = "Keyboard";
const char* type1_consumer = "Consumer";

void uart_protocol(){
    char* colon = strchr((char*)RxBuffMsg.buffer, ':');
    if(!colon) {
        PRINT("Error input.\n");    // 无冒号，无效命令
        return;
    }
    *colon = '\0';          // 临时截断，buffer变成类型字符串

    char* type = (char*)RxBuffMsg.buffer;
    char* Kvalue = colon+1;

    PRINT("Received type: %s, Kvalue: %s ", type,Kvalue);
    if(strcmp(type, type0_keyboard) == 0) {
        PRINT("KeyBoard event occured\n");
        uint8_t key = ascii_to_keycode(Kvalue[0]);
        if(key==0x00){
            PRINT("Invalid input.\n");
        }
        DevHIDKeyReport(key);
        mDelaymS(200);
        DevHIDKeyReport(0x00);
    } else if(strcmp(type, type1_consumer) == 0) {
        PRINT("Consumer event occured\n");
        if (strcmp(Kvalue, "+") == 0) {
            DevHIDConsumerReport(0xE9);
        } else if (strcmp(Kvalue, "-") == 0) {
            DevHIDConsumerReport(0xEA);
        }
        mDelaymS(100);
        DevHIDConsumerReport(0x00);
    }
}

/**
 * @brief 将 ASCII 字符转换为 USB HID 键盘 Usage ID（基础键码）
 * @param c 输入字符（如 'a', 'A', '1', ' ' 等）
 * @return 键盘 Usage ID（0x00 表示无法转换）
 */
uint8_t ascii_to_keycode(char c)
{
    // 小写字母 a~z
    if (c >= 'a' && c <= 'z') {
        return 0x04 + (c - 'a');
    }
    // 大写字母 A~Z
    if (c >= 'A' && c <= 'Z') {
        return 0x04 + (c - 'A');
    }
    // 数字 1~9（注意 '0' 单独处理）
    if (c >= '1' && c <= '9') {
        return 0x1E + (c - '1');
    }
    // 特殊符号（按标准美式键盘布局）
    switch (c) {
        case '0': return 0x27;
        case ' ': return 0x2C;           // Space
        case '-': case '_': return 0x2D;
        case '=': case '+': return 0x2E;
        case '[': case '{': return 0x2F;
        case ']': case '}': return 0x30;
        case '\\': case '|': return 0x31;
        case ';': case ':': return 0x33;
        case '\'': case '"': return 0x34;
        case '`': case '~': return 0x35;
        case ',': case '<': return 0x36;
        case '.': case '>': return 0x37;
        case '/': case '?': return 0x38;
        case '\n': return 0x28;          // Enter（根据需求）
        case '\t': return 0x2B;          // Tab
        case '\b': return 0x2A;          // Backspace
        case 0x1B: return 0x29;          // Escape
        default: return 0x00;            // 未知，不发送
    }
}

