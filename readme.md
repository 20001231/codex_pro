# BP259




# ARM资源分配
## 串口分配

| 串口号 | TX   | RX   | 功能     | 波特率 | 备注    |
| ------ | ---- | ---- | -------- | ------ | ------- |
|        |      |      |          |        |         |
| USART1 | PA9  | PA10 | 通信使用 | 115200 | 485通信 |
| UART4  | PC10 | PC11 | 调试使用 | 115200 |         |

## ADC分配
### ADC0

| 信号          | 引脚         | 功能 | 备注 |
| ------------- | ------------ | ---- | ---- |
| CURRENTSENSE0 | ADC_IN0 PA0  |      |      |
| TEMPSENSE0    | ADC-IN1 PA1  |      |      |
| CURRENTSENSE1 | ADC-IN2 PA2  |      |      |
| CURRENTSENSE2 | ADC-IN3 PA3  |      |      |
| CURRENTSENSE3 | ADC-IN5 PA5  |      |      |
| CURRENTSENSE4 | ADC-IN6 PA6  |      |      |
| TEMPSENSE1    | ADC-IN7 PA7  |      |      |
| TEMPSENSE4    | ADC-IN10 PC0 |      |      |
| FORWARD POWER | ADC-IN11 PC1 |      |      |
| REVERSE POWER | ADC-IN12 PC2 |      |      |
| SYS_voltage0  | ADC-IN13 PC3 |      |      |
| SYS_voltage1  | ADC-IN14 PC4 |      |      |
| TEMPSENSE2    | ADC-IN8 PB0  |      |      |
| TEMPSENSE3    | ADC-IN9 PB1  |      |      |

##  IO引脚分配

###  输入
| 信号            | 引脚 | 功能             | 备注 |
| --------------- | ---- | ---------------- | ---- |
| over_duty       | PB10 | 硬件过占空比     |      |
| over_width      | PB11 | 硬件过脉宽       |      |
| vprotect-out    | PB6  | 硬件保护         |      |
| vprotect-out1   | PB7  | 硬件保护         |      |
| vprotect-out2   | PB8  | 硬件保护         |      |
| vprotect-out3   | PB9  | 硬件保护         |      |
| vprotect-out0   | PC9  | 硬件保护         |      |
| POWER_ERR       | PC6  | 电源告警         |      |
| soft_over_duty  | PB12 | cpld软件过占空比 |      |
| soft_over_width | PB13 | cpld软件过脉宽   |      |


###  输出

| 信号         | 引脚 | 功能         | 备注     |
| ------------ | ---- | ------------ | -------- |
| En           | PA8  | 功放使能     |          |
| 485_RE       | PC8  | 485控制引脚  |          |
| Power_Enable | PA11 | 电源使能     |          |
| CPLD_RST     | PC12 | cpld复位     |          |
| CPLD_EN      | PC15 | CPLD工作使能 |          |
| ALARM_LED    | PB2  | 硬件故障灯   |          |
| VSWR_LED     | PB3  | 驻波故障灯   |          |
| TEMP_LED     | PB4  | 温度故障灯   |          |
| RUN_LED      | PB5  | 机箱运行灯   |          |
| SYS_RUN_LED  | PC7  | 板上LED      | 运行指示 |



