#include <string.h>
#include <ctype.h>
extern "C" __declspec(dllimport) unsigned long FormatMessageA(unsigned long,const void*,unsigned long,unsigned long,char*,unsigned long,void*);

extern char g_0000000141F68000[1024]; // 0x0000000141F68000
// 0x00000001413B30B0
char* sub_00000001413B30B0(unsigned int nError)
{
 memset(g_0000000141F68000,0,1024);
 unsigned int nSize=FormatMessageA(0x1200,nullptr,nError,0x400,g_0000000141F68000,1024,nullptr);
 while(nSize){unsigned long long i=--nSize;if(!isspace((unsigned char)g_0000000141F68000[nSize]))break;g_0000000141F68000[i]=0;}
 return g_0000000141F68000;
}

