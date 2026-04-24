#ifndef __EPS32_H__
#define __EPS32_H__

#include "main.h"
void Eps32_Init();
HAL_StatusTypeDef Eps32_SentCmd(uint8_t *cmd,uint8_t *exp_cmd);

#endif /* __EPS32_H__ */