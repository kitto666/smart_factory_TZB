///////////////////////////////////////////////////////////////
//	文 件 名 : trace.h
//	文件功能 : 模拟trace和assert的函数
//	作    者 : yws
//	创建时间 : 2009年5月11日
//	项目名称 : LcmMain
//	操作系统 : 
//	备    注 :
//	历史记录 : 
///////////////////////////////////////////////////////////////
#ifndef _TRACE_H
#define _TRACE_H
/************************************************************************/
// L_ASSERT	用于调试时产生断言
// L_TRACE	用于调试时输出字符串
// R_ASSERT	用于发布/调试时都产生断言
// R_TRACE	用于发布/调试时都输出字符串
/************************************************************************/


#ifdef __cplusplus
   extern "C" void x_assert(const char *, const char *, int);
   extern "C" void  x_trace(const char *, int, const char *, ...);
   extern "C" void  x_trace2(const char *, ...);
#else
   extern void x_assert(const char *, const char *, int);
   extern void  x_trace(const char *, int, const char *, ...);
   extern void  x_trace2(const char *, ...);
#endif

#ifndef WIN32
#ifdef _DEBUG
#	define L_ASSERT(e) ((e) ? (void)0 : x_assert(#e, __FILE__, __LINE__))
#	define L_TRACE(...) (x_trace(__FILE__, __LINE__, ## __VA_ARGS__))
#	define R_ASSERT L_ASSERT
#	define R_TRACE  L_TRACE
#else
#	define L_ASSERT(ignore) ((void)0)
#	define TRACE_X(...) (x_trace(__FILE__, __LINE__, ## __VA_ARGS__))
#	define L_TRACE 1 ? (void)0 : TRACE_X
#	define R_ASSERT(e) ((e) ? (void)0 : x_assert(#e, __FILE__, __LINE__))
#	define R_TRACE(...) (x_trace(__FILE__, __LINE__, ## __VA_ARGS__))
#endif
#else
#ifdef _DEBUG
#  define L_ASSERT(e) ((e) ? (void)0 : x_assert(#e, __FILE__, __LINE__))
#  define L_XTRACE x_trace2
#	define R_ASSERT L_ASSERT
#	define R_TRACE  L_TRACE
#else
#	define L_ASSERT(ignore) ((void)0)
#	define L_TRACE x_trace2
#	define R_ASSERT L_ASSERT
#	define R_TRACE  L_TRACE
#endif
#endif


#endif


/* End of trace.h -----------------------------------------------------------------------------------------------------------------*/

