#include "hal_stepper.h"

/**
 * @brief 初始化EMM V5电机驱动模块
 * @details 配置UART3串口通信参数，并等待驱动器启动稳定
 */
void hal_Emm_V5_Init(void)
{
  uart_init(UART_3, 115200, ZDT_TX, ZDT_RX);

  system_delay_ms(2000);
}

/**
 * @brief 通过串口发送指令数据
 *
 * @param cmd 指向指令数据缓冲区的指针
 * @param len 要发送的数据长度
 */
void usart_SendCmd(uint8_t *cmd, uint32 len)
{
  uart_write_buffer(UART_3, cmd, len);
}

/**
 * @brief 将当前电机位置重置为零点
 *
 * @param addr 设备地址
 */
void Emm_V5_Reset_CurPos_To_Zero(uint8_t addr)
{
  uint8_t cmd[16] = {0};

  // 组装指令数据帧
  cmd[0] = addr; // 地址
  cmd[1] = 0x0A; // 命令字
  cmd[2] = 0x6D; // 子命令/参数
  cmd[3] = 0x6B; // 校验字节

  // 发送指令
  usart_SendCmd(cmd, 4);
}

/**
 * @brief 清除堵转保护状态
 *
 * @param addr 设备地址
 */
void Emm_V5_Reset_Clog_Pro(uint8_t addr)
{
  uint8_t cmd[16] = {0};

  // 组装指令数据帧
  cmd[0] = addr; // 地址
  cmd[1] = 0x0E; // 命令字
  cmd[2] = 0x52; // 子命令/参
  cmd[3] = 0x6B; // 校验字节

  // 发送指令
  usart_SendCmd(cmd, 4);
}

/**
 * @brief 读取系统参数
 *
 * @param addr 设备地址
 * @param s    要读取的系统参数类型枚举
 */
void Emm_V5_Read_Sys_Params(uint8_t addr, SysParams_t s)
{
  uint8_t i = 0;
  uint8_t cmd[16] = {0};

  // 组装指令数据帧
  cmd[i] = addr;
  ++i; // 地址

  switch (s) // 参数类型选择
  {
  case S_VER:
    cmd[i] = 0x1F;
    ++i;
    break;
  case S_RL:
    cmd[i] = 0x20;
    ++i;
    break;
  case S_PID:
    cmd[i] = 0x21;
    ++i;
    break;
  case S_VBUS:
    cmd[i] = 0x24;
    ++i;
    break;
  case S_CPHA:
    cmd[i] = 0x27;
    ++i;
    break;
  case S_ENCL:
    cmd[i] = 0x31;
    ++i;
    break;
  case S_TPOS:
    cmd[i] = 0x33;
    ++i;
    break;
  case S_VEL:
    cmd[i] = 0x35;
    ++i;
    break;
  case S_CPOS:
    cmd[i] = 0x36;
    ++i;
    break;
  case S_PERR:
    cmd[i] = 0x37;
    ++i;
    break;
  case S_FLAG:
    cmd[i] = 0x3A;
    ++i;
    break;
  case S_ORG:
    cmd[i] = 0x3B;
    ++i;
    break;
  case S_Conf:
    cmd[i] = 0x42;
    ++i;
    cmd[i] = 0x6C;
    ++i;
    break;
  case S_State:
    cmd[i] = 0x43;
    ++i;
    cmd[i] = 0x7A;
    ++i;
    break;
  default:
    break;
  }

  cmd[i] = 0x6B;
  ++i; // 校验字节

  // 发送指令
  usart_SendCmd(cmd, i);
}

/**
 * @brief 修改控制模式（开环/闭环）
 *
 * @param addr      设备地址
 * @param svF       是否存储标志：false为不存储，true为存储到Flash
 * @param ctrl_mode 控制模式：0关闭脉冲输入，1开环模式，2闭环模式，3特定IO功能模式
 */
void Emm_V5_Modify_Ctrl_Mode(uint8_t addr, bool svF, uint8_t ctrl_mode)
{
  uint8_t cmd[16] = {0};

  // 组装指令数据帧
  cmd[0] = addr;      // 地址
  cmd[1] = 0x46;      // 命令字
  cmd[2] = 0x69;      // 子命令/参数
  cmd[3] = svF;       // 是否存储标志
  cmd[4] = ctrl_mode; // 控制模式
  cmd[5] = 0x6B;      // 校验字节

  // 发送指令
  usart_SendCmd(cmd, 6);
}

/**
 * @brief 使能信号控制
 *
 * @param addr  设备地址
 * @param state 使能状态：true为使能电机，false为关闭电机
 * @param snF   同步运动标志：false为立即执行，true为等待同步命令
 */
void Emm_V5_En_Control(uint8_t addr, bool state, bool snF)
{
  uint8_t cmd[16] = {0};

  // 组装指令数据帧
  cmd[0] = addr;           // 地址
  cmd[1] = 0xF3;           // 命令字
  cmd[2] = 0xAB;           // 子命令/参数
  cmd[3] = (uint8_t)state; // 是否存储标志
  cmd[4] = snF;            // 控制模式־
  cmd[5] = 0x6B;           // 校验字节

  // 发送指令
  usart_SendCmd(cmd, 6);
}

/**
 * @brief 速度模式控制
 *
 * @param addr 设备地址
 * @param dir  方向：0为CW（顺时针），非0为CCW（逆时针）
 * @param vel  目标速度：范围 0 - 5000 RPM
 * @param acc  加速度：范围 0 - 255，注意：0表示直接停止
 * @param snF  同步运动标志：false为立即执行，true为等待同步命令
 */
void Emm_V5_Vel_Control(uint8_t addr, uint8_t dir, uint16_t vel, uint8_t acc, bool snF)
{
  uint8_t cmd[16] = {0};

  cmd[0] = addr;                // 地址
  cmd[1] = 0xF6;                // 命令字
  cmd[2] = dir;                 // 方向
  cmd[3] = (uint8_t)(vel >> 8); // 速度高8位
  cmd[4] = (uint8_t)(vel >> 0); // 速度低8位
  cmd[5] = acc;                 // 加速度
  cmd[6] = snF;                 // 同步运动标志
  cmd[7] = 0x6B;                // 校验字节

  // 发送指令
  usart_SendCmd(cmd, 8);
}

/**
 * @brief 位置模式控制
 *
 * @param addr 设备地址
 * @param dir  运动方向
 * @param vel  运动速度 (RPM)
 * @param acc  加速度，注意：0表示直接停止
 * @param clk  目标脉冲数
 * @param raF  相对/绝对标志：false为相对运动，true为绝对值运动
 * @param snF  同步运动标志：false为立即执行，true为等待同步命令
 */
void Emm_V5_Pos_Control(uint8_t addr, uint8_t dir, uint16_t vel, uint8_t acc, uint32_t clk, bool raF, bool snF)
{
  uint8_t cmd[16] = {0};

  // 组装指令数据帧
  cmd[0] = addr;                 // 地址
  cmd[1] = 0xFD;                 // 命令字
  cmd[2] = dir;                  // 方向
  cmd[3] = (uint8_t)(vel >> 8);  // 速度高8位
  cmd[4] = (uint8_t)(vel >> 0);  // 速度低8位
  cmd[5] = acc;                  // 加速度
  cmd[6] = (uint8_t)(clk >> 24); // 脉冲数 bit24-31
  cmd[7] = (uint8_t)(clk >> 16); // 脉冲数 bit16-23
  cmd[8] = (uint8_t)(clk >> 8);  // 脉冲数 bit8-15
  cmd[9] = (uint8_t)(clk >> 0);  // 脉冲数 bit0-7
  cmd[10] = raF;                 // 相对/绝对标志
  cmd[11] = snF;                 // 同步运动标志
  cmd[12] = 0x6B;                // 校验字节

  // 发送指令
  usart_SendCmd(cmd, 13);

  // 等待响应或处理接收数据
}

/**
 * @brief 立即停止电机（适用于所有控制模式）
 *
 * @param addr 设备地址
 * @param snF  同步运动标志：false为立即执行，true为等待同步命令
 */
void Emm_V5_Stop_Now(uint8_t addr, bool snF)
{
  uint8_t cmd[16] = {0};

  // 组装指令数据帧
  cmd[0] = addr; // 地址
  cmd[1] = 0xFE; // 命令字
  cmd[2] = 0x98; // 子命令/参数
  cmd[3] = snF;  // 同步运动标志
  cmd[4] = 0x6B; // 校验字节

  // 发送指令
  usart_SendCmd(cmd, 5);
}

/**
 * @brief 触发同步运动
 * @details 当之前发送的命令设置了同步标志(snF=true)时，调用此函数使所有标记为同步的电机同时开始动作
 *
 * @param addr 设备地址
 */
void Emm_V5_Synchronous_motion(uint8_t addr)
{
  uint8_t cmd[16] = {0};

  // 组装指令数据帧
  cmd[0] = addr; // 地址
  cmd[1] = 0xFF; // 命令字
  cmd[2] = 0x66; // 子命令/参数
  cmd[3] = 0x6B; // 校验字节

  // 发送指令
  usart_SendCmd(cmd, 4);
}

/**
 * @brief 设置线圈当前位置为原点
 *
 * @param addr 设备地址
 * @param svF  是否存储标志：false为不存储，true为存储到Flash
 */
void Emm_V5_Origin_Set_O(uint8_t addr, bool svF)
{
  uint8_t cmd[16] = {0};

  // 组装指令数据帧
  cmd[0] = addr; // 地址
  cmd[1] = 0x93; // 命令字
  cmd[2] = 0x88; // 子命令/参数
  cmd[3] = svF;  // 是否存储标志：false为不存储，true为存储到Flash
  cmd[4] = 0x6B; // 校验字节

  // 发送指令
  usart_SendCmd(cmd, 5);
}

/**
 * @brief    修改原点参数配置
 * @param    addr     设备地址
 * @param    svF      是否存储标志，false为不存储，true为存储到Flash
 * @param    o_mode   回零模式：0为线圈A相过零点，1为线圈B相过零点，2为线圈A相位置撞停回零，3为线圈B相位置撞停回零
 * @param    o_dir    回零方向，0为CW（顺时针），非0为CCW（逆时针）
 * @param    o_vel    回零搜索速度，单位：RPM（转/分钟）
 * @param    o_tm     回零超时时间，单位：毫秒
 * @param    sl_vel   到位撞停限制转速，单位：RPM（转/分钟）
 * @param    sl_ma    到位撞停限制电流，单位：mA（毫安）
 * @param    sl_ms    到位撞停限制时间，单位：Ms（毫秒）
 * @param    potF     上电自动执行回零，false为不使能，true为使能
 * @retval   无返回值，通过串口发送指令帧（地址 + 命令字 + 参数数据 + 校验字节）
 */
/**
 * @brief    修改原点参数配置
 * @param    addr     设备地址
 * @param    svF      是否存储标志，false为不存储，true为存储到Flash
 * @param    o_mode   回零模式：0为线圈A相过零点，1为线圈B相过零点，2为线圈A相位置撞停回零，3为线圈B相位置撞停回零
 * @param    o_dir    回零方向，0为CW（顺时针），非0为CCW（逆时针）
 * @param    o_vel    回零搜索速度，单位：RPM（转/分钟）
 * @param    o_tm     回零超时时间，单位：毫秒
 * @param    sl_vel   到位撞停限制转速，单位：RPM（转/分钟）
 * @param    sl_ma    到位撞停限制电流，单位：mA（毫安）
 * @param    sl_ms    到位撞停限制时间，单位：Ms（毫秒）
 * @param    potF     上电自动执行回零，false为不使能，true为使能
 * @retval   无返回值，通过串口发送指令帧（地址 + 命令字 + 参数数据 + 校验字节）
 */
void Emm_V5_Origin_Modify_Params(uint8_t addr, bool svF, uint8_t o_mode, uint8_t o_dir, uint16_t o_vel, uint32_t o_tm, uint16_t sl_vel, uint16_t sl_ma, uint16_t sl_ms, bool potF)
{
  uint8_t cmd[32] = {0};

  // 组装指令数据帧
  cmd[0] = addr;
  cmd[1] = 0x4C;
  cmd[2] = 0xAE;
  cmd[3] = svF;
  cmd[4] = o_mode;
  cmd[5] = o_dir;

  // 设置回零搜索速度（16位，高字节在前）
  cmd[6] = (uint8_t)(o_vel >> 8);
  cmd[7] = (uint8_t)(o_vel >> 0);

  // 设置回零超时时间（32位，大端序）
  cmd[8] = (uint8_t)(o_tm >> 24);
  cmd[9] = (uint8_t)(o_tm >> 16);
  cmd[10] = (uint8_t)(o_tm >> 8);
  cmd[11] = (uint8_t)(o_tm >> 0);

  // 设置到位撞停限制转速（16位，高字节在前）
  cmd[12] = (uint8_t)(sl_vel >> 8);
  cmd[13] = (uint8_t)(sl_vel >> 0);

  // 设置到位撞停限制电流（16位，高字节在前）
  cmd[14] = (uint8_t)(sl_ma >> 8);
  cmd[15] = (uint8_t)(sl_ma >> 0);

  // 设置到位撞停限制时间（16位，高字节在前）
  cmd[16] = (uint8_t)(sl_ms >> 8);
  cmd[17] = (uint8_t)(sl_ms >> 0);

  cmd[18] = potF;
  cmd[19] = 0x6B;

  // 发送指令
  usart_SendCmd(cmd, 20);
}

/**
 * @brief    触发原点返回命令
 * @param    addr    设备地址
 * @param    o_mode  原点模式：0为线圈A相结束点，1为线圈B相结束点，2为线圈A相位置撞墙点，3为线圈B相位置撞墙点
 * @param    snF     同步运动标志：false为不启用，true为启用
 * @retval   无
 */
void Emm_V5_Origin_Trigger_Return(uint8_t addr, uint8_t o_mode, bool snF)
{
  uint8_t cmd[16] = {0};

  // 组装命令数据
  cmd[0] = addr;   // 地址
  cmd[1] = 0x9A;   // 命令字
  cmd[2] = o_mode; // 原点模式：0为线圈A相结束点，1为线圈B相结束点，2为线圈A相位置撞墙点，3为线圈B相位置撞墙点
  cmd[3] = snF;    // 同步运动标志：false为不启用，true为启用
  cmd[4] = 0x6B;   // 校验字节

  // 发送命令
  usart_SendCmd(cmd, 5);
}

/**
 * @brief    强制中断并退出原点返回过程
 * @param    addr    设备地址
 * @retval   无
 */
void Emm_V5_Origin_Interrupt(uint8_t addr)
{
  uint8_t cmd[16] = {0};

  // 组装命令数据帧
  cmd[0] = addr;
  cmd[1] = 0x9C;
  cmd[2] = 0x48;
  cmd[3] = 0x6B;

  // 发送命令
  usart_SendCmd(cmd, 4);
}
