#ifndef _at_h_
#define _at_h_

#include <stdbool.h>
#include "stdio.h"
#include "ctype.h"
#include "string.h"
#include "usart.h"
#include "stm32l0xx_hal.h"
#include "common.h"
#include "flash_eraseprogram.h"

/* AT Command strings. Commands start with AT */
#define AT      	 "AT"
#define VER			   "+VER"
#define RESET      "Z"
#define SLEEP     "+SLEEP"
#define IMEI     	 "+IMEI"
#define IMSI     	 "+IMSI"

#define SERIP   "+SERIP"

#define FDR        "+FDR"
#define TDC        "+TDC"
#define STDC        "+STDC"
#define PWORD      "+PWORD"
#define CFG        "+CFG"
#define INTMOD		 "+INTMOD"
#define APN        "+APN"

#define DEVID	 	 "+DEVID"
#define DEVNAME	 	 "+DEVNAME"
#define PROID			 "+PROID"
#define AUTHINFO				 "+AUTHINFO"
#define PUBTOPIC	 "+PUBTOPIC"
#define SUBTOPIC	 "+SUBTOPIC"

#define RELAY    	 "+RELAY"
#define CFM     	 "+CFM"
#define RXDL     	 "+RXDL"

#define TCUSTOMIZE      "+TCUSTOMIZE"
#define LASTDATA      "+LASTDATA"
#define CH4THR     "+CH4THR"
#define IMSIRST      	 "+IMSIRST" 	 
#define GETSENSORVALUE      "+GETSENSORVALUE"
#define DNSCFG     "+DNSCFG"	//DNS Server
#define FBAND      "+FBAND" 	//Automatically modify the frequency band
#define CSQTIME     "+CSQTIME"
/**********************************************/

typedef enum
{
	AT_OK = 0,
  AT_ERROR,
	AT_PARAM_ERROR,
	AT_BUSY_ERROR,
	AT_TEST_PARAM_OVERFLOW,
	AT_RX_ERROR
}ATEerror_t;

static const char *const ATError_description[] =
{
  "\r\nOK\r\n",
	"\r\nERROR\r\n",
	"\r\nAT_PARAM_ERROR\r\n",
	"\r\nAT_BUSY_ERROR\r\n",
	"\r\nAT_TEST_PARAM_OVERFLOW\r\n",
	"\r\nAT_RX_ERROR\r\n"
};

ATEerror_t at(const char *param);
ATEerror_t at_que(const char *param);
ATEerror_t at_model_get(const char *param);
ATEerror_t at_reset_run(const char *param);
ATEerror_t at_sleep_run(const char *param);
ATEerror_t at_pword_get(const char *param);
ATEerror_t at_pword_set(const char *param);
ATEerror_t at_fdr_run(const char *param);
ATEerror_t at_cfg_run(const char *param);

ATEerror_t at_deui_set(const char *param);
ATEerror_t at_deui_get(const char *param);

ATEerror_t at_imsi_get(const char *param);

ATEerror_t at_servaddr_get(const char *param);
ATEerror_t at_servaddr_set(const char *param);

ATEerror_t at_devid_get(const char *param);
ATEerror_t at_devid_set(const char *param);

ATEerror_t at_client_get(const char *param);
ATEerror_t at_client_set(const char *param);
ATEerror_t at_uname_get(const char *param);
ATEerror_t at_uname_set(const char *param);
ATEerror_t at_pwd_get(const char *param);
ATEerror_t at_pwd_set(const char *param);
ATEerror_t at_pubtopic_get(const char *param);
ATEerror_t at_pubtopic_set(const char *param);
ATEerror_t at_subtopic_get(const char *param);
ATEerror_t at_subtopic_set(const char *param);
ATEerror_t at_tdc_get(const char *param);
ATEerror_t at_tdc_set(const char *param);
ATEerror_t at_stdc_get(const char *param);
ATEerror_t at_stdc_set(const char *param);
ATEerror_t at_inmod_set(const char *param);
ATEerror_t at_inmod_get(const char *param);
ATEerror_t at_5vt_set(const char *param);
ATEerror_t at_5vt_get(const char *param);

ATEerror_t at_cfm_set(const char *param);
ATEerror_t at_cfm_get(const char *param);
ATEerror_t at_rxdl_set(const char *param);
ATEerror_t at_rxdl_get(const char *param);

ATEerror_t at_imsirst_get(const char *param);
ATEerror_t at_imsirst_set(const char *param);

ATEerror_t at_tcus_get(const char *param);
ATEerror_t at_tcus_set(const char *param);

ATEerror_t at_ldata_get(const char *param);
ATEerror_t at_dnscfg_get(const char *param);
ATEerror_t at_dnscfg_set(const char *param);
ATEerror_t at_apn_set(const char *param);
ATEerror_t at_apn_get(const char *param);

ATEerror_t at_return_error(const char *param);

ATEerror_t at_ch4alarm_set(const char *param);
ATEerror_t at_ch4alarm_get(const char *param);

ATEerror_t at_getsensorvalue_set(const char *param);

ATEerror_t at_csqtime_set(const char *param);
ATEerror_t at_csqtime_get(const char *param);
/*Other*/
char *rtrim(char *str);
uint8_t hexDetection(char* str);
void config_Set(void);
void config_Get(void);

struct ATCommand_s 
{
  const char *string;                       /*< command string, after the "AT" */
  const int size_string;                    /*< size of the command string, not including the final \0 */
  ATEerror_t (*get)(const char *param);     /*< =? after the string to get the current value*/
  ATEerror_t (*set)(const char *param);     /*< = (but not =?\0) after the string to set a value */
  ATEerror_t (*run)(const char *param);     /*< \0 after the string - run the command */
#if !defined(NO_HELP)
  const char *help_string;                  /*< to be printed when ? after the string */
#endif
};

static const struct ATCommand_s ATCommand[] =
{
	/** AT+VER **/	
  {		
    .string = AT VER,
		.size_string = sizeof(VER) - 1,
#ifndef NO_HELP
    .help_string = AT VER "   : Get firmware version information",
#endif
    .get = at_model_get,
    .set = at_return_error,
    .run = at_return_error,
  },
	/** ATZ **/	
  {
    .string = AT RESET,
		.size_string = sizeof(RESET) - 1,
#ifndef NO_HELP
    .help_string = AT RESET "        : Trig a reset of the MCU",
#endif
    .get = at_return_error,
    .set = at_return_error,
    .run = at_reset_run,
  },
	/** AT+SLEEP **/	
  {
    .string = AT SLEEP,
		.size_string = sizeof(SLEEP) - 1,
#ifndef NO_HELP
    .help_string = AT SLEEP "  : Entering PSM mode",
#endif
    .get = at_return_error,
    .set = at_return_error,
    .run = at_sleep_run,
  },
			/** AT+IMSIRST **/	
	{
    .string = AT IMSIRST,
		.size_string = sizeof(IMSIRST) - 1,
#ifndef NO_HELP
    .help_string = AT IMSIRST "    : Set the current IMSI",
#endif
    .get = at_return_error,
    .set = at_imsirst_set,
    .run = at_return_error,
  },
	/** AT+IMEI **/	
  {
    .string = AT IMEI,
		.size_string = sizeof(IMEI) - 1,
#ifndef NO_HELP
    .help_string = AT IMEI "    : Get or set IMEI",
#endif
    .get = at_deui_get,
    .set = at_deui_set,
    .run = at_return_error,
  },
	/** AT+IMSI **/	
  {
    .string = AT IMSI,
		.size_string = sizeof(IMSI) - 1,
#ifndef NO_HELP
    .help_string = AT IMSI "    : Get IMSI",
#endif
    .get = at_imsi_get,
    .set = at_return_error,
    .run = at_return_error,
  },	
	/** AT+PWORD **/
	{
    .string = AT PWORD,
		.size_string = sizeof(PWORD) - 1,
#ifndef NO_HELP
    .help_string = AT PWORD "   : Get or set the System password",
#endif
    .get = at_pword_get,
    .set = at_pword_set,
    .run = at_return_error,
  },	
		/** AT+FDR **/	
	{
    .string = AT FDR,
		.size_string = sizeof(FDR) - 1,
#ifndef NO_HELP
    .help_string = AT FDR "     : Reset Parameters to Factory Default",
#endif
    .get = at_return_error,
    .set = at_return_error,
    .run = at_fdr_run,
  },
		/** AT+CFG **/	
	{
    .string = AT CFG,
		.size_string = sizeof(CFG) - 1,
#ifndef NO_HELP
    .help_string = AT CFG "     : Print all settings",
#endif
    .get = at_return_error,
    .set = at_return_error,
    .run = at_cfg_run,
  },
		/** AT+SERIP **/	
	{
    .string = AT SERIP,
		.size_string = sizeof(SERIP) - 1,
#ifndef NO_HELP
    .help_string = AT SERIP ": Get or Set the Server address",
#endif
    .get = at_servaddr_get,
    .set = at_servaddr_set,
    .run = at_return_error,
  },
		/** AT+DEVID **/	
	{
    .string = AT DEVID,
		.size_string = sizeof(DEVID) - 1,
#ifndef NO_HELP
    .help_string = AT DEVID "  : Get or Set the device ID",
#endif
    .get = at_devid_get,
    .set = at_devid_set,
    .run = at_return_error,
  },	
		/** AT+DEVNAME **/	
	{
    .string = AT DEVNAME,
		.size_string = sizeof(DEVNAME) - 1,
#ifndef NO_HELP
    .help_string = AT DEVNAME "  : Get or Set the MQTT clientID",
#endif
    .get = at_client_get,
    .set = at_client_set,
    .run = at_return_error,
  },	
	/** AT+PROID **/	
	{
    .string = AT PROID,
		.size_string = sizeof(PROID) - 1,
#ifndef NO_HELP
    .help_string = AT PROID "   : Get or Set the MQTT Username",
#endif
    .get = at_uname_get,
    .set = at_uname_set,
    .run = at_return_error,
  },
	/** AT+AUTHINFO **/	
	{
    .string = AT AUTHINFO,
		.size_string = sizeof(AUTHINFO) - 1,
#ifndef NO_HELP
    .help_string = AT AUTHINFO "     : Get or Set the MQTT password",
#endif
    .get = at_pwd_get,
    .set = at_pwd_set,
    .run = at_return_error,
  },
	/** AT+PUBTOPIC **/	
	{
    .string = AT PUBTOPIC,
		.size_string = sizeof(PUBTOPIC) - 1,
#ifndef NO_HELP
    .help_string = AT PUBTOPIC ": Get or set MQTT publishing topic",
#endif
    .get = at_pubtopic_get,
    .set = at_pubtopic_set,
    .run = at_return_error,
  },
	/** AT+SUBTOPIC **/	
	{
    .string = AT SUBTOPIC,
		.size_string = sizeof(SUBTOPIC) - 1,
#ifndef NO_HELP
    .help_string = AT SUBTOPIC ": Get or set MQTT subscription topic",
#endif
    .get = at_subtopic_get,
    .set = at_subtopic_set,
    .run = at_return_error,
  },
		/** AT+TDC **/	
	{
    .string = AT TDC,
		.size_string = sizeof(TDC) - 1,
#ifndef NO_HELP
    .help_string = AT TDC "     : Get or set the application data transmission interval in s",
#endif
    .get = at_tdc_get,
    .set = at_tdc_set,
    .run = at_return_error,
  },
		/** AT+STDC **/	
	{
    .string = AT STDC,
		.size_string = sizeof(STDC) - 1,
#ifndef NO_HELP
    .help_string = AT STDC "     : Gets or sets the CH4 alarm transmission interval in s",
#endif
    .get = at_stdc_get,
    .set = at_stdc_set,
    .run = at_return_error,
  },
		/** AT+INTMOD **/	
	{
    .string = AT INTMOD,
		.size_string = sizeof(INTMOD) - 1,
#ifndef NO_HELP
    .help_string = AT INTMOD "  : Get or Set the trigger interrupt mode (0:input,1:falling or rising,2:falling,3:rising)",
#endif
    .get = at_inmod_get,
    .set = at_inmod_set,
    .run = at_return_error,
  },
		/** AT+APN **/	
	{
    .string = AT APN,
		.size_string = sizeof(APN) - 1,
#ifndef NO_HELP
    .help_string = AT APN "     : Get or set the APN",
#endif
    .get = at_apn_get,
    .set = at_apn_set,
    .run = at_return_error,
  },
	/** AT+RELAY **/	
	{
    .string = AT RELAY,
		.size_string = sizeof(RELAY) - 1,
#ifndef NO_HELP
    .help_string = AT RELAY "     : Get or Set extend the time of 5V power",
#endif
    .get = at_5vt_get,
    .set = at_5vt_set,
    .run = at_return_error,
  },
			/** AT+CFM **/	
	{
    .string = AT CFM,
		.size_string = sizeof(CFM) - 1,
#ifndef NO_HELP
    .help_string = AT CFM "     : Get or Set confirmation mode (0: Off 1: On)",
#endif
    .get = at_cfm_get,
    .set = at_cfm_set,
    .run = at_return_error,
  },
			/** AT+RXDL **/	
	{
    .string = AT RXDL,
		.size_string = sizeof(RXDL) - 1,
#ifndef NO_HELP
    .help_string = AT RXDL "    : Get or Set the receiving time",
#endif
    .get = at_rxdl_get,
    .set = at_rxdl_set,
    .run = at_return_error,
  },
			/** AT+LASTDATA **/	
	{
    .string = AT LASTDATA,
		.size_string = sizeof(LASTDATA) - 1,
#ifndef NO_HELP
    .help_string = AT LASTDATA "   : Get the last upload data",
#endif
    .get = at_ldata_get,
    .set = at_return_error,
    .run = at_return_error,
  },
	
	{
	  .string = AT CH4THR,
    .size_string = sizeof(AT CH4THR) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT CH4THR ":Get or Set alarm of CH4\r\n",
#endif
    .get = at_ch4alarm_get,
    .set = at_ch4alarm_set,
    .run = at_return_error,
	},

			/** AT+GETSENSORVALUE **/	
	{
    .string = AT GETSENSORVALUE,
		.size_string = sizeof(GETSENSORVALUE) - 1,
#ifndef NO_HELP
    .help_string = AT GETSENSORVALUE "     : Returns the current sensor measurement",
#endif
    .get = at_return_error,
    .set = at_getsensorvalue_set,
    .run = at_return_error,
  },
				/** AT+DNSCFG **/	
	{
    .string = AT DNSCFG,
		.size_string = sizeof(DNSCFG) - 1,
#ifndef NO_HELP
    .help_string = AT DNSCFG "  : Get or Set DNS Server",
#endif
    .get = at_dnscfg_get,
    .set = at_dnscfg_set,
    .run = at_return_error,
  },
				/** AT+CSQTIME **/	
	{
    .string = AT CSQTIME,
		.size_string = sizeof(CSQTIME) - 1,
#ifndef NO_HELP
    .help_string = AT CSQTIME "  : Get or Set the time to join the network ",
#endif
    .get = at_csqtime_get,
    .set = at_csqtime_set,
    .run = at_return_error,
  },
				/** AT+TCUSTOMIZE **/	
	{
    .string = AT TCUSTOMIZE,
		.size_string = sizeof(TCUSTOMIZE) - 1,
#ifndef NO_HELP
    .help_string = AT TCUSTOMIZE "  : Get or Set TDC & STDCk ",
#endif
    .get = at_tcus_get,
    .set = at_tcus_set,
    .run = at_return_error,
  },
};

ATEerror_t ATInsPro( char* at);

#endif
