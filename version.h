/*
 * @Author       : sansi
 * @Date         : 2023-01-05 14:46:38
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-31 09:19:37
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\version.h
 * @brief        :  
 */
#ifndef VERSION_H
#define VERSION_H


//auto version ctrl start

#define VERISION    "v1.0-r11-ab8cf61e8"

//auto version ctrl end

#define YEAR ((((__DATE__[7] - '0') * 10 + (__DATE__[8] - '0')) * 10 + (__DATE__[9] - '0')) * 10 + (__DATE__[10] - '0'))

#define MONTH (__DATE__[2] == 'n'   ? (__DATE__[0] == 'J' ? 5 : 0) \
               : __DATE__[2] == 'b' ? 1                            \
               : __DATE__[2] == 'r' ? (__DATE__[0] == 'M' ? 2 : 3) \
               : __DATE__[2] == 'y' ? 4                            \
               : __DATE__[2] == 'l' ? 6                            \
               : __DATE__[2] == 'g' ? 7                            \
               : __DATE__[2] == 'p' ? 8                            \
               : __DATE__[2] == 't' ? 9                            \
               : __DATE__[2] == 'v' ? 10                           \
                                    : 11)

#define DAY ((__DATE__[4] == ' ' ? 0 : __DATE__[4] - '0') * 10 + (__DATE__[5] - '0'))

#endif // VERSION_H

