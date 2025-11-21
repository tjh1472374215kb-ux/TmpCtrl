#include "MappUART.h"


uint8_t modbus_slave_addr = 1;      //从机ID号
uint8_t modbus_Tx_buff[100] = { 0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19 };        //发送缓冲区
uint8_t UART_RX_BUF[100];
uint8_t modbus_time = 0;

uint16_t UART_RX_STA = 0;           //bit15     接收完成标志位
                                    //bit14     开始接收标志位
                                    //bit13~0   接收到的有效字节数目
uint16_t modbus_virtual_register[30] = { 0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0a,0x0b,0x0c,0x0d,0x0e,0x0f,0x10,0x11,0x12 };   //虚拟寄存器





uint16_t crc_check(uint8_t *pdata,uint8_t k)
{
    uint8_t i,j;
    uint32_t m;
    uint16_t crc_value=65535;
    
    for(i=0;i<k;i++)
    {
        crc_value=crc_value^pdata[i];
        for(j=0;j<8;j++)
        {
            m=crc_value>>1;
            if(crc_value&0x0001) 
                crc_value=m^0xa001;
            else                 
                crc_value=m; 
        }
    } 
//      crc_value_h=crc_value/256;
//      crc_value_l=crc_value%256;
    
    return crc_value;
}


void modbus_send_data(uint8_t *buff,uint8_t len)
{
    uint16_t i;
    
    P_U1COM_CS_H;
    
    for(i = 0;i < len;i++)
    {
        while(!(UART0->LSR & 0x40));
        UART0->THR = buff[i];
        while(!(UART0->LSR & 0x40));
    }
    
    
    
    P_U1COM_CS_L;
}




void modbus_service(void)
{
    uint16_t data_CRC_value;        //从机收到的CRC校验码
    uint16_t data_len;              //从机收到的modbus数据长度  字节数
    uint16_t CRC_check_result;      //从机根据收到的数据计算出来的CRC校验码
    
    if(UART_RX_STA&0X8000)          //串口接收完成标志位
    {
        data_len = UART_RX_STA & 0x3fff;        //将前面的0~13位取出
        CRC_check_result = crc_check(UART_RX_BUF,data_len - 2);    //将收到的数据进行CRC校验，长度减去最后两个字节的校验码
        data_CRC_value = UART_RX_BUF[data_len - 1] << 8 | ((uint16_t)UART_RX_BUF[data_len - 2]);    //CRC的接收，先接收低位，再接受高位
        if(CRC_check_result == data_CRC_value)
        {
            if(UART_RX_BUF[0] == modbus_slave_addr)
            {
                switch(UART_RX_BUF[1])
                {
                    case 03:                //读单个或多个寄存器
                    {
                        modbus_03_function();
                        break;
                    }
                    case 06:                //写单个寄存器
                    {
                        modbus_06_function();
                        break;
                    }
                }
            }
        }
        UART_RX_STA = 0;        //清零，开始下一次接收
    }
    
}


void modbus_03_function(void)
{
	uint16_t i;
    uint16_t arr_start = 3;     //从机回复寄存器的数据从 发送数组的第3位开始
    uint16_t register_len;      //查询寄存器的数量
    uint16_t register_start;    //查询寄存器的起始地址
    
    modbus_Tx_buff[0] = modbus_slave_addr;
    modbus_Tx_buff[1] = 0x03;
    register_len = UART_RX_BUF[5]|( ((uint16_t)UART_RX_BUF[4]) << 8);
    modbus_Tx_buff[2] = register_len * 2;
    register_start = UART_RX_BUF[3]|( ((uint16_t)UART_RX_BUF[2]) << 8);
    
    for(i = 0; register_len > i; i++,register_start++)
    {
        modbus_Tx_buff[arr_start] = modbus_virtual_register[register_start] >> 8 & 0xFF;    //前面是8位数组，后面是16位数组
        arr_start++;
        modbus_Tx_buff[arr_start] = modbus_virtual_register[register_start] & 0xFF;
        arr_start++;
    }
    arr_start = crc_check(modbus_Tx_buff, register_len*2 + 3);
    modbus_Tx_buff[register_len*2 + 3] = (arr_start) & 0xFF;
    modbus_Tx_buff[register_len*2 + 4] = (arr_start >> 8) & 0xFF;
    modbus_send_data(modbus_Tx_buff, register_len*2 + 5);
    
}


void modbus_06_function(void)
{
    uint16_t register_addr;             //主机要修改从机的寄存器地址
    uint16_t CRC_result;
    
    modbus_Tx_buff[0] = UART_RX_BUF[0];
    modbus_Tx_buff[1] = UART_RX_BUF[1];
    modbus_Tx_buff[2] = UART_RX_BUF[2];
    modbus_Tx_buff[3] = UART_RX_BUF[3];
    modbus_Tx_buff[4] = UART_RX_BUF[4];
    modbus_Tx_buff[5] = UART_RX_BUF[5];
    
    register_addr = UART_RX_BUF[3]|( ((uint16_t)UART_RX_BUF[2]) << 8 );
    modbus_virtual_register[register_addr] = UART_RX_BUF[5]|( ((uint16_t)UART_RX_BUF[4]) << 8 );
    
    CRC_result = crc_check(modbus_Tx_buff,6);
    modbus_Tx_buff[6] = CRC_result&0xff;
    modbus_Tx_buff[7] = (CRC_result >> 8)&0xff;
    
    modbus_send_data(modbus_Tx_buff,8);
}


