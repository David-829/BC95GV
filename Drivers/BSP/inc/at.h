#ifndef _at_h_
#define _at_h_

#include "stdio.h"
#include "ctype.h"
#include "string.h"
#include "usart.h"
#include "stm32l0xx_hal.h"
#include "common.h"
#include "flash_eraseprogram.h"

/* AT Command strings. Commands start with AT */
#define AT      	 "AT"
#define MODEL			 "+MODEL"
#define RESET      "Z"
#define CFGMOD     "+CFGMOD"
#define DEUI     	 "+DEUI"

#define SERVADDR   "+SERVADDR"
#define URI   		 "+URI"

#define FDR        "+FDR"
#define TDC        "+TDC"
#define PWORD      "+PWORD"
#define CFG        "+CFG"
#define INTMOD		 "+INTMOD"
#define APN        "+APN"

#define CLIENT	 	 "+CLIENT"
#define UNAME			 "+UNAME"
#define PWD				 "+PWD"
#define PUBTOPIC	 "+PUBTOPIC"
#define SUBTOPIC	 "+SUBTOPIC"

#define CLRCOUNT   "+CLRCOUNT"
#define _5VT    	 "+5VT"
#define EXT      	 "+EXT"
#define PRO     	 "+PRO"
#define CFM     	 "+CFM"
#define RXDL     	 "+RXDL"
#define CDP     	 "+CDP"
#define PHCAL      "+PHCAL"

#define LDATA      "+LDATA"
#define TEMPALARM     "+TEMPALARM"
#define PHALARM       "+PHALARM"
#define LDDSALARM     "+LDDSALARM"
#define SOILTEMPALARM     "+SOILTEMPALARM"
#define SOILHUMALARM       "+SOILHUMALARM"
#define SMDD   			"+SMDD"
#define SAL    			"+SAL"
#define SSL    			"+SSL"
#define DQUE    			"+DQUE"
#define CD1EL    			"+CD1EL"
#define CD2EL    			"+CD2EL"
#define GETSENSORVALUE      "+GETSENSORVALUE"
#define FBAND      "+FBAND" 	//Automatically modify the frequency band
#define TR      	 "+TR" 			//Time recording 
#define NOUD     	 "+NOUD"		//Number of uploaded sht data
#define DNSCFG     "+DNSCFG"	//DNS Server
#define POWERIC      "+POWERIC"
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
ATEerror_t at_mod_set(const char *param);
ATEerror_t at_mod_get(const char *param);
ATEerror_t at_pword_get(const char *param);
ATEerror_t at_pword_set(const char *param);
ATEerror_t at_fdr_run(const char *param);
ATEerror_t at_cfg_run(const char *param);

ATEerror_t at_deui_set(const char *param);
ATEerror_t at_deui_get(const char *param);

ATEerror_t at_servaddr_get(const char *param);
ATEerror_t at_servaddr_set(const char *param);

ATEerror_t at_uri_get(const char *param);
ATEerror_t at_uri_set(const char *param);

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
ATEerror_t at_inmod_set(const char *param);
ATEerror_t at_inmod_get(const char *param);
ATEerror_t at_5vt_set(const char *param);
ATEerror_t at_5vt_get(const char *param);
ATEerror_t at_cntfac_set(const char *param);
ATEerror_t at_cntfac_get(const char *param);
ATEerror_t at_pro_set(const char *param);
ATEerror_t at_pro_get(const char *param);
ATEerror_t at_cfm_set(const char *param);
ATEerror_t at_cfm_get(const char *param);

ATEerror_t at_rxdl_set(const char *param);
ATEerror_t at_rxdl_get(const char *param);

ATEerror_t at_cdp_run(const char *param);
ATEerror_t at_cdp_set(const char *param);
ATEerror_t at_fband_get(const char *param);
ATEerror_t at_fband_set(const char *param);

ATEerror_t at_tr_get(const char *param);
ATEerror_t at_tr_set(const char *param);

ATEerror_t at_noud_get(const char *param);
ATEerror_t at_noud_set(const char *param);
ATEerror_t at_ldata_get(const char *param);
ATEerror_t at_dnscfg_get(const char *param);
ATEerror_t at_dnscfg_set(const char *param);
ATEerror_t at_apn_set(const char *param);
ATEerror_t at_apn_get(const char *param);

ATEerror_t at_ph_set(const char *param);
ATEerror_t at_ph_get(const char *param);

ATEerror_t at_return_error(const char *param);
ATEerror_t at_tempalarm_set(const char *param);

ATEerror_t at_tempalarm_get(const char *param);

ATEerror_t at_phalarm_set(const char *param);

ATEerror_t at_phalarm_get(const char *param);

ATEerror_t at_lddsalarm_set(const char *param);

ATEerror_t at_lddsalarm_get(const char *param);

ATEerror_t at_soiltempalarm_set(const char *param);

ATEerror_t at_soiltempalarm_get(const char *param);

ATEerror_t at_soilhumalarm_set(const char *param);

ATEerror_t at_soilhumalarm_get(const char *param);

ATEerror_t at_smdd_set(const char *param);
ATEerror_t at_smdd_get(const char *param);

ATEerror_t at_sal_set(const char *param);
ATEerror_t at_sal_get(const char *param);

ATEerror_t at_ssl_set(const char *param);
ATEerror_t at_ssl_get(const char *param);

ATEerror_t at_query_run(const char *param);

ATEerror_t at_cdel1_set(const char *param);
ATEerror_t at_cdel1_get(const char *param);

ATEerror_t at_cdel2_set(const char *param);
ATEerror_t at_cdel2_get(const char *param);

ATEerror_t at_getsensorvalue_set(const char *param);

ATEerror_t at_poweric_set(const char *param);
ATEerror_t at_poweric_get(const char *param);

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
	/** AT+MODEL **/	
  {		
    .string = AT MODEL,
		.size_string = sizeof(MODEL) - 1,
#ifndef NO_HELP
    .help_string = AT MODEL "   : Get module information",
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
	/** AT+CFGMOD **/	
  {
    .string = AT CFGMOD,
		.size_string = sizeof(CFGMOD) - 1,
#ifndef NO_HELP
    .help_string = AT CFGMOD "  : Working mode selection",
#endif
    .get = at_mod_get,
    .set = at_mod_set,
    .run = at_return_error,
  },
	/** AT+DEUI **/	
  {
    .string = AT DEUI,
		.size_string = sizeof(DEUI) - 1,
#ifndef NO_HELP
    .help_string = AT DEUI "    : Get or set the Device ID",
#endif
    .get = at_deui_get,
    .set = at_deui_set,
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
		/** AT+SERVADDR **/	
	{
    .string = AT SERVADDR,
		.size_string = sizeof(SERVADDR) - 1,
#ifndef NO_HELP
    .help_string = AT SERVADDR ": Get or Set the Server address",
#endif
    .get = at_servaddr_get,
    .set = at_servaddr_set,
    .run = at_return_error,
  },
			/** AT+URI **/	
	{
    .string = AT URI,
		.size_string = sizeof(URI) - 1,
#ifndef NO_HELP
    .help_string = AT URI "     : Get or set CoAP options",
#endif
    .get = at_uri_get,
    .set = at_uri_set,
    .run = at_return_error,
  },
		/** AT+CLIENT **/	
	{
    .string = AT CLIENT,
		.size_string = sizeof(CLIENT) - 1,
#ifndef NO_HELP
    .help_string = AT CLIENT "  : Get or Set the MQTT clientID",
#endif
    .get = at_client_get,
    .set = at_client_set,
    .run = at_return_error,
  },	
	/** AT+UNAME **/	
	{
    .string = AT UNAME,
		.size_string = sizeof(UNAME) - 1,
#ifndef NO_HELP
    .help_string = AT UNAME "   : Get or Set the MQTT Username",
#endif
    .get = at_uname_get,
    .set = at_uname_set,
    .run = at_return_error,
  },
	/** AT+PWD **/	
	{
    .string = AT PWD,
		.size_string = sizeof(PWD) - 1,
#ifndef NO_HELP
    .help_string = AT PWD "     : Get or Set the MQTT password",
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
	/** AT+5VT **/	
	{
    .string = AT _5VT,
		.size_string = sizeof(_5VT) - 1,
#ifndef NO_HELP
    .help_string = AT _5VT "     : Get or Set extend the time of 5V power",
#endif
    .get = at_5vt_get,
    .set = at_5vt_set,
    .run = at_return_error,
  },
			/** AT+PRO **/	
	{
    .string = AT PRO,
		.size_string = sizeof(PRO) - 1,
#ifndef NO_HELP
    .help_string = AT PRO "     : Get or Set usage agreement (1:COAP,2:UDP,3:MQTT,4:TCP)",
#endif
    .get = at_pro_get,
    .set = at_pro_set,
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
			/** AT+CDP **/	
	{
    .string = AT CDP,
		.size_string = sizeof(CDP) - 1,
#ifndef NO_HELP
    .help_string = AT CDP "     : Read or Clear cached data",
#endif
    .get = at_return_error,
    .set = at_cdp_set,
    .run = at_cdp_run,
  },
		/** AT+TR **/	
	{
    .string = AT TR,
		.size_string = sizeof(TR) - 1,
#ifndef NO_HELP
    .help_string = AT TR "      : Get or Set record time",
#endif
    .get = at_tr_get,
    .set = at_tr_set,
    .run = at_return_error,
  },
			/** AT+NOUD **/	
	{
    .string = AT NOUD,
		.size_string = sizeof(NOUD) - 1,
#ifndef NO_HELP
    .help_string = AT NOUD "    : Get or Set the number of data to be uploaded ",
#endif
    .get = at_noud_get,
    .set = at_noud_set,
    .run = at_return_error,
  },
	/** AT+FBAND **/	
	{
    .string = AT FBAND,
		.size_string = sizeof(FBAND) - 1,
#ifndef NO_HELP
    .help_string = AT FBAND "   : Get or Set whether to automatically modify the frequency band",
#endif
    .get = at_fband_get,
    .set = at_fband_set,
    .run = at_return_error,
  },
			/** AT+LDATA **/	
	{
    .string = AT LDATA,
		.size_string = sizeof(LDATA) - 1,
#ifndef NO_HELP
    .help_string = AT LDATA "   : Get the last upload data",
#endif
    .get = at_ldata_get,
    .set = at_return_error,
    .run = at_return_error,
  },

#if NSPH01	
	{
	  .string = AT TEMPALARM,
    .size_string = sizeof(AT TEMPALARM) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT TEMPALARM ":Get or Set alarm of temp\r\n",
#endif
    .get = at_tempalarm_get,
    .set = at_tempalarm_set,
    .run = at_return_error,
	},

		{
	  .string = AT PHALARM,
    .size_string = sizeof(AT PHALARM) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT PHALARM ":Get or Set alarm of PH\r\n",
#endif
    .get = at_phalarm_get,
    .set = at_phalarm_set,
    .run = at_return_error,
	},
#endif
	
#if (NDDS75 || NDDS20 || NDDS45|| NMDS120)	
		{
	  .string = AT LDDSALARM,
    .size_string = sizeof(AT LDDSALARM) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT LDDSALARM ":Get or Set alarm of LDDS and NMDS\r\n",
#endif
    .get = at_lddsalarm_get,
    .set = at_lddsalarm_set,
    .run = at_return_error,
	}, 
#endif	
	
#if NMDS120	
	{
	  .string = AT SMDD,
    .size_string = sizeof(AT SMDD) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT SMDD ":Get or set the maximum detection distance(5:5 meters,10:meters) \r\n\r\n",
#endif
    .get = at_smdd_get,
    .set = at_smdd_set,
    .run = at_return_error,
	},

		{
	  .string = AT SAL,
    .size_string = sizeof(AT SAL) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT SAL ":Get or set the accuracy level(0:10mm,1:5mm,2:2mm)\r\n",
#endif
    .get = at_sal_get,
    .set = at_sal_set,
    .run = at_return_error,
	}, 
	{
	  .string = AT SSL,
    .size_string = sizeof(AT SSL) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT SSL ":Get or set the speed level(0:slower,1:ordinary,2:fastest)\r\n",
#endif
    .get = at_ssl_get,
    .set = at_ssl_set,
    .run = at_return_error,
	},

		{
	  .string = AT DQUE,
    .size_string = sizeof(AT DQUE) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT DQUE ":Query sensor parameters\r\n",
#endif
    .get = at_return_error,
    .set = at_return_error,
    .run = at_query_run,
	}, 
	{
	  .string = AT CD1EL,
    .size_string = sizeof(AT CD1EL) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT CD1EL ":Get or Set Command delay of sensors 1\r\n",
#endif
    .get = at_cdel1_get,
    .set = at_cdel1_set,
    .run = at_return_error,
	},

		{
	  .string = AT CD2EL,
    .size_string = sizeof(AT CD2EL) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT CD2EL ":Get or Set Command delay of sensors 2\r\n",
#endif
    .get = at_cdel2_get,
    .set = at_cdel2_set,
    .run = at_return_error,
	}, 		
#endif	
	
#if NSE01		
	{
	  .string = AT SOILTEMPALARM,
    .size_string = sizeof(AT SOILTEMPALARM) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT SOILTEMPALARM ":Get or Set alarm of soil temp\r\n",
#endif
    .get = at_soiltempalarm_get,
    .set = at_soiltempalarm_set,
    .run = at_return_error,
	},

		{
	  .string = AT SOILHUMALARM,
    .size_string = sizeof(AT SOILHUMALARM) - 1,
#ifndef NO_HELP
    .help_string = "AT"AT SOILHUMALARM ":Get or Set alarm of soil hum\r\n",
#endif
    .get = at_soilhumalarm_get,
    .set = at_soilhumalarm_set,
    .run = at_return_error,
	}, 	
#endif		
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
#if NSPH01	
				/** AT+PHCAL **/	
	{
    .string = AT PHCAL,
		.size_string = sizeof(PHCAL) - 1,
#ifndef NO_HELP
    .help_string = AT PHCAL "  : Get or Set PHCAL",
#endif
    .get = at_ph_get,
    .set = at_ph_set,
    .run = at_return_error,
  },
#endif

				/** AT+POWERIC **/		
		{
	  .string = AT POWERIC,
    .size_string = sizeof(POWERIC) - 1,
#ifndef NO_HELP
    .help_string = AT POWERIC ": Get or set the Power IC flag  \r\n",
#endif
    .get = at_poweric_get,
    .set = at_poweric_set,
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
};

ATEerror_t ATInsPro( char* at);

#endif
