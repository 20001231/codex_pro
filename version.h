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

#define MONTH              03 
#define PATCH_VER          3 
#define MINOR_VER          0 
#define MAJOR_VER          1 
#define SHORT_VERSION      "1.0.3" 
#define VERISION           "v1.0.3-26579ce69" 

//auto version ctrl end

#define YEAR ((((__DATE__[7] - '0') * 10 + (__DATE__[8] - '0')) * 10 + (__DATE__[9] - '0')) * 10 + (__DATE__[10] - '0'))


#define DAY ((__DATE__[4] == ' ' ? 0 : __DATE__[4] - '0') * 10 + (__DATE__[5] - '0'))


#endif // VERSION_H

