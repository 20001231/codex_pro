/*
 * @Author       : sansi
 * @Date         : 2021-09-15 10:45:40
 * @LastEditors  : sansi
 * @LastEditTime : 2022-08-29 12:57:29
 * @FilePath     : \MDK-ARMd:\hqf\code\8compound1\APP\ss_parser.c
 * @brief        :
 */

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "ss_parser.h"
#include "main.h"
//#include "includes.h"
/* USER CODE END Includes */
#include "..\config\config.h"
/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
CCMRAM static uint64_t buff_data[USART_RXSIZE / 8];
static uint64_t remove_data[USART_RXSIZE / 8];


CCMRAM static lwrb_t buff;               // buffer,用于缓冲数据
CCMRAM static bp_parser_frame_t s_frame; //数据帧
CCMRAM static bp_paeser_t bp_paeser;     //通信协议解释器

bp_paeser_t *p_bp_paeser = &bp_paeser;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */
static int16_t parse_one_frame();
static const char *cmd_translate(uint16_t cmd);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

void init_ss_parser(const bp_command_t *cmds, bp_interface_t *interface)
{
    lwrb_init(&buff, buff_data, sizeof(buff_data)); /* Initialize buffer */
    bp_paeser.lwrb_buff = &buff;
    bp_paeser.p_frame = &s_frame;
    bp_paeser.cmds = (bp_command_t *)cmds;
    bp_paeser.interface = interface;
    bp_paeser.interface->cmd_translate = cmd_translate;
}

int16_t find_frm_hdr(lwrb_t *buff)
{
    int16_t skip_peek = 0;
    uint16_t head;
    uint16_t full;

    full = lwrb_get_full(buff);

    while (skip_peek <= full) //不满一帧
    {
        lwrb_peek(buff, skip_peek, &head, 2);
        if (head == 0x7e7e) //找到了帧头
        {
            return skip_peek;
            break;
        }
        skip_peek++;
    }
    return -1;
}

/**
 * @brief    处理数据
 * @param    {*}
 * @return   {*}
 * @author   sansi
 */
void handle_data()
{
    while (1)
    {
        int16_t head_offset = find_frm_hdr(&buff);
        if (head_offset < 0) //全是无用数据
        {
            lwrb_reset(&buff);
            break;
        }
        else
        {
            lwrb_read(&buff, remove_data, head_offset);
        }

        int8_t retval = parse_one_frame();

        if (retval > 0) //报文合法
        {
            lwrb_read(&buff, remove_data, retval);
        }
        else if (0 == retval) //不完整包，则退出while循环等待下次拼接
        {
            break;
        }
        else
        {
            lwrb_read(&buff, remove_data, 1);
        }
    }
}

/**
 * @brief    16位检验，所有字节相加
 * @param    {uint8_t} *p
 * @param    {uint16_t} size
 * @return   {*}
 * @author   sansi
 */
uint16_t check_sum_16(const uint8_t *p, uint16_t size)
{
    uint16_t sum = 0;
    for (size_t i = 0; i < size; i++)
    {
        sum += (*(p + i));
    }
    return sum;
}

static int16_t parse_one_frame()
{
    //获取数据长度
    uint8_t frame_len = 0;

    uint8_t left_len = lwrb_get_full(&buff); // buff剩余数据长度
    uint8_t address = Get_RS485_addr();
    if (left_len < (2 + 1 + 2 + 2)) //尚未收到校验位，无法判定是否合法,目前按照无数据长度处理，实际情况应该依据命令类型处理
    {
        return 0; //当做不完整包
    }

    lwrb_peek(&buff, 2, &frame_len, 1);

    if (frame_len < 8 || frame_len > (72 + 9))
    {
        return -1; // len有误，要么是假head，要么报文出错
    }

    s_frame.data_len = frame_len - 8 ; //控制码算在数据帧里面，减去

    lwrb_peek(&buff, 0, &s_frame, 5);                          // HEAD + LEN + ADDR + ADDR + CMD
    lwrb_peek(&buff, 5, &s_frame.data, s_frame.data_len);      //数据帧
    lwrb_peek(&buff, 4 + s_frame.data_len, &s_frame.check, 2); //忽略帧尾

    uint16_t sum_16 = check_sum_16(&s_frame.frame_len, frame_len - 6); //一个字节

    if(address != s_frame.adr)
        return -1;
    if (sum_16 != s_frame.check && frame_len != 75)
    {
        return -1;
    }

    //数据帧正确
    bp_command_t *p_cmd;
    uint8_t i = 0;
    do
    {
        p_cmd = bp_paeser.cmds + i;
        i++;
        if (p_cmd->ctrl_code == s_frame.ctrl_code)
        {
            cmd_callback_t cb = p_cmd->callback;
            if (cb)
            {
                cb(s_frame.ctrl_code, s_frame.data, s_frame.data_len);
            }
            break;
        }
    } while (p_cmd->ctrl_code != 0xff);

    if (p_cmd->ctrl_code == 0xff)
    {
        p_cmd->callback(s_frame.ctrl_code, s_frame.data, 0);
    }

    return frame_len;
}

static const char *cmd_translate(uint16_t cmd)
{
    switch (cmd)
    {
#define X(def, val, str) \
    case def:            \
        return str;
        LIST_OF_RX_CMD
#undef X
    default:
        return "Unknown cmd";
    }
}