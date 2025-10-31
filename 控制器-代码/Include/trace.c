#include "DataStruct.h"
#include "trace.h"
#include "LmcTime.h"
#include "Ram.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "Func.h"

const char * _fileshortname(const char * filename)
{
	int i;
	for (i=strlen(filename)-1;i>=0;i--) {
		if(filename[i]=='\\')
		{
			return &filename[i+1];
		}
	}

	return filename;
}

#ifdef _MAIN_CPU
	extern void soe_AddTraceSOE(TTraceSOE * pSoe);
#endif

void x_assert(const char * msg, const char * filename, int line)
{
	TTraceSOE soe;
	soe.time=Now();
	soe.line_num=line;
	strncpy(soe.filename, _fileshortname(filename), FILENAME_MAXLEN);
	soe.type=TRACE_TYPE_ERR;
	strncpy(soe.desc, msg, DESC_MAXLEN);
	
#ifdef _MAIN_CPU
	soe_AddTraceSOE(&soe);
#endif
}

void x_trace(const char * filename, int line, const char * format, ...)
{
	TTraceSOE soe;

	char * pStr;
	va_list args;
	va_start(args, format);
    pStr = ivsprintf(format, args);
	va_end(args);
	//生成SOE
	
	soe.time=Now();
	soe.line_num=line;
	strncpy(soe.filename, _fileshortname(filename), FILENAME_MAXLEN);
	soe.type=TRACE_TYPE_MSG;
	strncpy(soe.desc, pStr, DESC_MAXLEN);
	
#ifdef _MAIN_CPU
	soe_AddTraceSOE(&soe);
#endif
}

//VC++ 6.0下为了保证兼容性定义
void x_trace2(const char * format, ...)
{
#ifdef _DEBUG
	char * pStr;
	va_list args;
	va_start(args, format);
    pStr = ivsprintf(format, args);
	va_end(args);
#endif
}
