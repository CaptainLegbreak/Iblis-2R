#include <stdarg.h>
#include <string.h>
void* sub_000000014005F3D0(); // 0x000000014005F3D0
void sub_000000014157A6F0(); // 0x000000014157A6F0
unsigned long long sub_0000000140238060(char*,const char*,unsigned long long); // 0x0000000140238060
extern const char g_00000001415F6C40[]; // 0x00000001415F6C40
extern const char g_0000000141781450[]; // 0x0000000141781450
extern "C" __declspec(dllimport) int WriteFile(void*,const void*,unsigned long,unsigned long*,void*);
extern "C" __declspec(dllimport) unsigned long GetLastError();
using Format_BD26C0=void(*)(unsigned long long,char*,unsigned long long,const char*,void*,va_list);
struct Stream_BD26C0{void*handle;};
// Non-original Win64 formatting adapter retains canonical untyped runtime declaration and observed six-argument formatter ABI. This unit is compiled only, never executed.
// 0x0000000140BD26C0
unsigned long sub_0000000140BD26C0(Stream_BD26C0*p,const char*format,...){const char* normalized=format?format:g_00000001415F6C40;format=normalized;va_list args;va_start(args,format);char buffer[512];auto options=(unsigned long long*)sub_000000014005F3D0();reinterpret_cast<Format_BD26C0>(sub_000000014157A6F0)(*options|1,buffer,509,normalized,nullptr,args);buffer[509]=0;sub_0000000140238060(buffer,g_0000000141781450,512);unsigned long written;unsigned long length=(unsigned long)strlen(buffer);unsigned long result=WriteFile(p->handle,buffer,length,&written,nullptr);if(!result)result=GetLastError();va_end(args);return result;}

