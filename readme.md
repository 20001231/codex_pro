# BP130

基于BP085-C1移植


# ARM资源分配
## 串口分配

| 串口号 | TX   | RX   | 功能     | 波特率 | 备注    |
| ------ | ---- | ---- | -------- | ------ | ------- |
|        |      |      |          |        |         |
| USART1 | PA9  | PA10 | 通信使用 | 115200 | 422通信 |
| UART4  | PC10 | PC11 | 调试使用 | 115200 |         |

## ADC分配
### ADC0

| 信号     | 引脚         | 功能 | 备注 |
| -------- | ------------ | ---- | ---- |
| VDET-PIN | ADC_IN10 PC0 |      |      |
| VDET-F   | ADC-IN11 PC1 |      |      |

## ADC2

| 信号         | 引脚            | 功能 | 备注 |
| ------------ | --------------- | ---- | ---- |
| VDET-R       | ADC-IN12 PC2    |      |      |
| CURRENTSENSE | ADC-IN1     PA0 |      |      |
| TEMPSENSE    | ADC-IN 2    PA1 |      |      |
| SYS_VOLTAGE  | ADC-IN 3    PA2 |      |      |

## DAC分配

| 信号    | 引脚 | 功能 | 备注 |
| ------- | ---- | ---- | ---- |
| DAL_ALC | DAC1 |      |      |
|         | DAC2 | 备用 |      |

##  IO引脚分配

###  输入
| 信号             | 引脚 | 功能             | 备注                               |
| ---------------- | ---- | ---------------- | ---------------------------------- |
| switch_acdc      | PB14 | 电源前面板的开关 | 默认开关开启为高电平，关闭为低电平 |
| Vprotect-current | PB2  | 过流保护信号     |                                    |
|                  |      |                  |                                    |
|                  |      |                  |                                    |


###  输出

| 信号         | 引脚 | 功能            | 备注     |
| ------------ | ---- | --------------- | -------- |
|              | PA15 | 板上LED         | 运行指示 |
| Vprotect-ARM | PA6  | ARM保护信号输出 |          |
| MAX3491_DE   | PA11 | MAX3491发送使能 |          |
|              |      |                 |          |
| ENABLE-ARM   | PB5  | 功放使能        |          |
| ENABLE-ACDC  | PB7  | DC电源使能      |          |



### PWM输出

| 信号    | 引脚 | 功能        | 备注     |
| ------- | ---- | ----------- | -------- |
| PWM-ARM | PB0  | 风扇PWM输出 | TIM2 CH2 |
|         | PB9  | ADC采集触发 |          |
|         |      |             |          |
|         |      |             |          |

### 预留IO

| 信号 | 引脚    | 功能 | 备注 |
| ---- | ------- | ---- | ---- |
|      | PC4~PC7 |      |      |



## VGA芯片

### 增益-电压控制曲线图

*Gain and Gain Law Conformance vs. V~GAIN~ over Temperature at 900 MHz*

![image-20230223092519842](readme.assets/image-20230223092519842.png)

### 实际使用

```c
// 初始化
static uint16_t vga_table[50*4] = {0};    
for (size_t i = 0; i < ARR_SIZE(vga_table); i++)
{
    vga_table[i] = ((1300 - 5 * i) * 4096) / 3300;
}

// 使用
att_0_25 = att_0_25 > 200 ? 200 : att_0_25;
DAC0_R12DH = vga_table[att_0_25];
```

