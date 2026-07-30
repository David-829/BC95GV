/*******************************************************************************
 * @file    command.c
 * @author  MCD Application Team
 * @version V1.0
 * @date    10-July-2018
 * @brief   main command driver dedicated to command AT
 ******************************************************************************
 * @attention
 *
 * <h2><center>&copy; Copyright (c) 2017 STMicroelectronics International N.V.
 * All rights reserved.</center></h2>
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted, provided that the following conditions are met:
 *
 * 1. Redistribution of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 * 3. Neither the name of STMicroelectronics nor the names of other
 *    contributors to this software may be used to endorse or promote products
 *    derived from this software without specific written permission.
 * 4. This software, including modifications and/or derivative works of this
 *    software, must execute solely and exclusively on microcontroller or
 *    microprocessor devices manufactured by or for STMicroelectronics.
 * 5. Redistribution and use of this software other than as permitted under
 *    this license is void and will automatically terminate your rights under
 *    this license.
 *
 * THIS SOFTWARE IS PROVIDED BY STMICROELECTRONICS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS, IMPLIED OR STATUTORY WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A
 * PARTICULAR PURPOSE AND NON-INFRINGEMENT OF THIRD PARTY INTELLECTUAL PROPERTY
 * RIGHTS ARE DISCLAIMED TO THE FULLEST EXTENT PERMITTED BY LAW. IN NO EVENT
 * SHALL STMICROELECTRONICS OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA,
 * OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
 * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
 * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include <stdlib.h>
#include "at.h"
#include "hw.h"
#include "command.h"
#include "nb.h"

/* comment the following to have help message */
/* #define NO_HELP */
/* #define NO_KEY_ADDR_EUI */

/* Private typedef -----------------------------------------------------------*/
/**
 * @brief  Structure defining an AT Command
 */
struct ATCommand_s {
  const char *string;                       /*< command string, after the "AT" */
  const int size_string;                    /*< size of the command string, not including the final \0 */
  ATEerror_t (*get)(const char *param);     /*< =? after the string to get the current value*/
  ATEerror_t (*set)(const char *param);     /*< = (but not =?\0) after the string to set a value */
  ATEerror_t (*run)(const char *param);     /*< \0 after the string - run the command */
#if !defined(NO_HELP)
  const char *help_string;                  /*< to be printed when ? after the string */
#endif
};

/* Private define ------------------------------------------------------------*/
#define CMD_SIZE 128
extern uint8_t parse_flag;
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

/**
 * @brief  Array corresponding to the description of each possible AT Error
 */
static const char *const ATError_description[] =
{
  "\r\nOK\r\n",                     /* AT_OK */
  "\r\nAT_ERROR\r\n",               /* AT_ERROR */
  "\r\nAT_PARAM_ERROR\r\n",         /* AT_PARAM_ERROR */
  "\r\nAT_BUSY_ERROR\r\n",          /* AT_BUSY_ERROR */
  "\r\nAT_PARAM_OVERFLOW\r\n",      /* AT_PARAM_OVERFLOW */
	"\r\nAT_PAYLOAD_SIZE_ERROR\r\n",
  "\r\nAT_NO_NETWORK_JOINED\r\n",   /* AT_NO_NET_JOINED */
	"\r\nAT_INVALID_MODE\r\n",
  "\r\nAT_RX_ERROR\r\n",            /* AT_RX_ERROR */
  "\r\nerror unknown\r\n",          /* AT_MAX */
};

/**
 * @brief  Array of all supported AT Commands
 */
static const struct ATCommand_s ATCommand[] =
{
	{
    .string = ATZ,
    .size_string = sizeof(ATZ) - 1,
#ifndef NO_HELP
    .help_string = "AT"ATZ ": Trig a reset of the MCU\r\n",
#endif
    .get = at_return_error,
    .set = at_return_error,
    .run = at_reset,
  },

	{
	  .string = AT_DEVID,
    .size_string = sizeof(AT_DEVID) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_DEVID ": Get or set the Device ID,1 to 16 numbers or letters\r\n",
#endif
    .get = at_Device_ID_get,
    .set = at_Device_ID_set,
    .run = at_return_error,
  },

	{
	  .string = AT_PROID,
    .size_string = sizeof(AT_PROID) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_PROID ": Get or set the Product ID,1 to 16 numbers or letters\r\n",
#endif
    .get = at_Product_ID_get,
    .set = at_Product_ID_set,
    .run = at_return_error,
  },

	{
	  .string = AT_AUTHINFO,
    .size_string = sizeof(AT_AUTHINFO) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_AUTHINFO ": Get or set the Auth info,1 to 32 numbers or letters\r\n",
#endif
    .get = at_AuthInfo_get,
    .set = at_AuthInfo_set,
    .run = at_return_error,
  },
	
	{
	  .string = AT_SERIP,
    .size_string = sizeof(AT_SERIP) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_SERIP ": Get or set the Server IP Address and port\r\n",
#endif
    .get = at_Server_IP_get,
    .set = at_Server_IP_set,
    .run = at_return_error,
  },
		
	{
    .string = AT_TDC,
    .size_string = sizeof(AT_TDC) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_TDC ": Get or set the application data transmission interval in ms\r\n",
#endif
    .get = at_TDC_get,
    .set = at_TDC_set,
    .run = at_return_error,
  },

	{
    .string = AT_STDC,
    .size_string = sizeof(AT_STDC) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_STDC ": Get or set the Data collection time in ms\r\n",
#endif
    .get = at_STDC_get,
    .set = at_STDC_set,
    .run = at_return_error,
  },
	
	{
	  .string = AT_FDR,
    .size_string = sizeof(AT_FDR) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_FDR ": Reset Parameters to Factory Default(TDC,RJTDC,PORT,CFM)\r\n",
#endif
    .get = at_return_error,
    .set = at_return_error,
    .run = at_FDR,
  },
	
	{
    .string = AT_VER,
    .size_string = sizeof(AT_VER) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_VER ": Get current image version and Frequency Band\r\n",
#endif
    .get = at_version_get,
    .set = at_return_error,
    .run = at_return_error,
  },

	{
	  .string = AT_DATE,
    .size_string = sizeof(AT_DATE) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_DATE ": Get or Set real time\r\n",
#endif
    .get = at_DATE_get,
    .set = at_DATE_set,
    .run = at_return_error,
	},

	{
    .string = AT_DISAT,
    .size_string = sizeof(AT_DISAT) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_DISAT ": Disable AT commands\r\n",
#endif
    .get = at_return_error,
    .set = at_return_error,
    .run = at_ATDISABLE,
  },
	
	{
    .string = AT_PWORD,
    .size_string = sizeof(AT_PWORD) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_PWORD ": Set password, max 9 digits\r\n",
#endif
    .get = at_PASSWORD_get,
    .set = at_PASSWORD_set,
    .run = at_return_error,
  },
	
	{
	  .string = AT_SLEEP,
    .size_string = sizeof(AT_SLEEP) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_SLEEP ": Set sleep mode\r\n",
#endif
    .get = at_return_error,
    .set = at_return_error,
    .run = at_sleep,
	},
	
	{
	  .string = AT_CTANGLE,
    .size_string = sizeof(AT_CTANGLE) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_CTANGLE ": Get or set the angle change threshold\r\n",
#endif
    .get = at_CTANGLE_get,
    .set = at_CTANGLE_set,
    .run = at_return_error,
	},
	
	{
	  .string = AT_ICANGLE,
    .size_string = sizeof(AT_ICANGLE) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_ICANGLE ": Get the internal comparison angle\r\n",
#endif
    .get = at_ICANGLE_get,
    .set = at_return_error,
    .run = at_return_error,
	},
	
	{
	  .string = AT_CICANGLE,
    .size_string = sizeof(AT_CICANGLE) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_CICANGLE ": Clear the angle of internal comparison\r\n",
#endif
    .get = at_return_error,
    .set = at_return_error,
    .run = at_CICANGLE,
	},
	
	{
	  .string = AT_EXTI,
    .size_string = sizeof(AT_EXTI) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_EXTI ": Get or set the EXTI status\r\n",
#endif
    .get = at_EXTI_get,
    .set = at_EXTI_set,
    .run = at_return_error,
	},
	
	{
	  .string = AT_ITYP,
    .size_string = sizeof(AT_ITYP) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_ITYP ": Set the installation type of module.(0=Herizon, 1=Vertical)\r\n",
#endif
    .get = at_return_error,
    .set = at_ITYP_set,
    .run = at_return_error,
	},
	
	{
	  .string = AT_WTRT,
    .size_string = sizeof(AT_WTRT) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_WTRT ": WT module automatic sleep after working 29S\r\n",
#endif
    .get = at_return_error,
    .set = at_return_error,
    .run = at_WTRT,
	},
	
	{
	  .string = AT_BAT,
    .size_string = sizeof(AT_BAT) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_BAT ": Get the current battery voltage in mV\r\n",
#endif
    .get = at_BAT_get,
    .set = at_return_error,
    .run = at_return_error,
	},
	
//	{
//	  .string = AT_TMODE,
//    .size_string = sizeof(AT_TMODE) - 1,
//#ifndef NO_HELP
//    .help_string = "AT"AT_TMODE ": Get or set TMODE\r\n",
//#endif
//    .get = at_TMODE_get,
//    .set = at_TMODE_set,
//    .run = at_return_error,
//	},
	
	{
	  .string = AT_TCUSTOMIZE,
    .size_string = sizeof(AT_TCUSTOMIZE) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_TCUSTOMIZE ": Get or set STDC&TDC\r\n",
#endif
    .get = at_TCUSTOMIZE_get,
    .set = at_TCUSTOMIZE_set,
    .run = at_return_error,
	},
	
	{
	  .string = AT_SIMLOCK,
    .size_string = sizeof(AT_SIMLOCK) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_SIMLOCK ": Get or set SIMLOCK\r\n",
#endif
    .get = at_SIMLOCK_get,
    .set = at_SIMLOCK_set,
    .run = at_return_error,
	},
	{
	  .string = AT_APN,
    .size_string = sizeof(AT_APN) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_APN ": Get or set APN\r\n",
#endif
    .get = at_userapn_get,
    .set = at_userapn_set,
    .run = at_return_error,
  },
	{
	  .string = AT_QCOPS,
    .size_string = sizeof(AT_QCOPS) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT_QCOPS ": Get or set COPS\r\n",
#endif
    .get = at_usercops_get,
    .set = at_usercops_set,
    .run = at_return_error,
  },
};


/* Private function prototypes -----------------------------------------------*/

/**
 * @brief  Print a string corresponding to an ATEerror_t
 * @param  The AT error code
 * @retval None
 */
static void com_error(ATEerror_t error_type);

/**
 * @brief  Parse a command and process it
 * @param  The command
 * @retval None
 */
static void parse_cmd(const char *cmd);

/* Exported functions ---------------------------------------------------------*/
static void CMD_GetChar( uint8_t* rxChar);
static char command[CMD_SIZE];
static unsigned i = 0;  
static FlagStatus IsCharReceived=RESET;  

void CMD_Init(void)
{
  vcom_ReceiveInit( CMD_GetChar );
  IsCharReceived=RESET;
}

static void CMD_GetChar( uint8_t* rxChar)
{
  command[i] = *rxChar;
  IsCharReceived=SET;
}

void CMD_Process(void)
{
/* Process all commands */
  if (IsCharReceived==SET)
  {
    //ENTER_CRITICAL
    IsCharReceived=RESET;

    //EXIT CRITICAL
#if 0 /* echo On    */
  PRINTF("%c", command[i]);
#endif

    if (command[i] == AT_ERROR_RX_CHAR)
    {
      i = 0;
      com_error(AT_RX_ERROR);
    }
    else if ((command[i] == '\r') || (command[i] == '\n'))
    {
      if (i != 0)
      {
        command[i] = '\0';
				i = 0;				
				
        if(parse_flag==1)
				{
          parse_cmd(command);
				}
				else
				{
					at_PASSWORD_comp(command);
				}
      }
    }
    else if (i == (CMD_SIZE - 1))
    {
      i = 0;
      com_error(AT_PARAM_OVERFLOW);
    }
    else
    {
      i++;
    }
  }
}

/* Private functions ---------------------------------------------------------*/

static void com_error(ATEerror_t error_type)
{
  if (error_type > AT_MAX)
  {
    error_type = AT_MAX;
  }
  AT_PRINTF(ATError_description[error_type]);
}


static void parse_cmd(const char *cmd)
{
	uint8_t store_config_status=0;
  ATEerror_t status = AT_OK;
	uint8_t cmd_len;
  const struct ATCommand_s *Current_ATCommand;
  int i;
  bool lpuart1_send=0;
	
  if ((cmd[0] != 'A') || (cmd[1] != 'T'))
  {
    status = AT_ERROR;
  }
  else
  if (cmd[2] == '\0')
  {
    /* status = AT_OK; */
  }
  else
  if (cmd[2] == '?')
  {
#ifdef NO_HELP
#else
    PPRINTF("AT+<CMD>?        : Help on <CMD>\r\n"
              "AT+<CMD>         : Run <CMD>\r\n"
              "AT+<CMD>=<value> : Set the value\r\n"
              "AT+<CMD>=?       : Get the value\r\n");
    for (i = 0; i < (sizeof(ATCommand) / sizeof(struct ATCommand_s)); i++)
    {
      PPRINTF(ATCommand[i].help_string);
    }
#endif
  }
  else
  {
    /* point to the start of the command, excluding AT */
    status = AT_ERROR;
    cmd += 2;
    for (i = 0; i < (sizeof(ATCommand) / sizeof(struct ATCommand_s)); i++)
    {
      if (strncmp(cmd, ATCommand[i].string, ATCommand[i].size_string) == 0)
      {
				lpuart1_send=0;
        Current_ATCommand = &(ATCommand[i]);
        /* point to the string after the command to parse it */
        cmd += Current_ATCommand->size_string;

        /* parse after the command */
        switch (cmd[0])
        {
          case '\0':    /* nothing after the command */
            status = Current_ATCommand->run(cmd);
            break;
          case '=':
            if ((cmd[1] == '?') && (cmd[2] == '\0'))
            {
              status = Current_ATCommand->get(cmd + 1);
            }
            else
            {
              status = Current_ATCommand->set(cmd + 1);
							if(strcmp(cmd,AT_DATE) == 0 || strcmp(cmd,AT_ITYP) == 0)
							{
								store_config_status=1;
							}							
							if(store_config_status==0)
							{
								if(status==AT_OK)
								{
									EEPROM_Store_Config();
									EEPROM_Store_key();
								}
							}
            }
            break;
          case '?':
#ifndef NO_HELP
            AT_PRINTF(Current_ATCommand->help_string);
#endif
            status = AT_OK;
            break;
          default:
            /* not recognized */
            break;
        }

        /* we end the loop as the command was found */
        break;
      }
			else
			{
				lpuart1_send=1;
			}
    }
  }
	
  if(lpuart1_send==0)
  {
    com_error(status);
  }
	else
	{
		cmd_len=AT_VPRINTF("%s%s%s",AT_HEADER,cmd,AT_TAIL);
		at_cmd_send(cmd_len);
	}
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
