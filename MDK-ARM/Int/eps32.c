#include "eps32.h"

uint8_t espTostm[1024]={0};
void Esp32_Init()
{   
    
    uint16_t bytes=0;
    uint8_t *cmd="AT+RST\r\n";
    HAL_UART_Transmit(&huart2,cmd,strlen(cmd),1000);
    

    while(1)
    {
        HAL_UARTEx_ReceiveToIdle(&huart2,espTostm,1024,&bytes,UINT32_MAX);
    
        if((strstr(espTostm,"OK"))!=NULL)
        {
            printf("初始化成功\n");
            memset(espTostm,0,1024);
            return;
        }
        else
        {
            printf("失败");
            return;
        }
    }    


}

HAL_StatusTypeDef Eps32_SentCmd(uint8_t *cmd, uint8_t *exp_cmd)
{
    uint16_t bytes=0;
    HAL_UART_Transmit(&huart2,cmd,strlen(cmd),UINT32_MAX);
    uint32_t timeout=UINT32_MAX;
    while(1)
    {   timeout--;
        HAL_UARTEx_ReceiveToIdle(&huart2,espTostm,1024,&bytes,UINT32_MAX);
        if((strstr((const char*)espTostm,(const char*)exp_cmd))!=NULL)
        {   
            memset(espTostm,0,1024);
            return HAL_OK;
        }
        if((strstr((const char*)espTostm,(const char*)"ERROR"))!=NULL)
        {   
            printf("失败\n");
            memset(espTostm,0,1024);
            return HAL_ERROR;
        }
        if((strstr((const char*)espTostm,(const char*)"busy p..."))!=NULL)
        {   
            printf("繁忙\n");
            memset(espTostm,0,1024);
            return HAL_BUSY;
        }
        if(timeout==0)
        {
            return HAL_TIMEOUT ;
        }
    }    
}

