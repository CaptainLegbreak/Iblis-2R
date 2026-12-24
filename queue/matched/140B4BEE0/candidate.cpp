#include <malloc.h>
#include <string.h>
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned,unsigned,const char*,int,wchar_t*,int);
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileAttributesW(const wchar_t*);
// Tests whether a UTF-8 path names an existing non-directory file.
// 0x0000000140B4BEE0
bool sub_0000000140B4BEE0(const char* path){auto length=strlen(path);auto wide=(wchar_t*)_alloca((length+1)*sizeof(wchar_t));MultiByteToWideChar(65001,0,path,-1,wide,0x3fffffff);auto attributes=GetFileAttributesW(wide);return attributes!=~0ul&&!(attributes&16);}
