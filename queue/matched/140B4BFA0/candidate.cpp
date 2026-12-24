#include <string.h>
#include <malloc.h>
extern "C" __declspec(dllimport) int MultiByteToWideChar(unsigned int,unsigned long,const char*,int,wchar_t*,int);
extern "C" __declspec(dllimport) int DeleteFileW(const wchar_t*);
extern "C" __declspec(dllimport) int SetFileAttributesW(const wchar_t*,unsigned long);
extern "C" __declspec(dllimport) unsigned long GetLastError();
extern const int g_000000014157AB8C; // 0x000000014157AB8C
// Non-original inferred UTF8 file-removal wrapper; this candidate is compiled only, never executed.
// 0x0000000140B4BFA0
unsigned long sub_0000000140B4BFA0(const char*path){unsigned long long length=strlen(path);auto wide=(wchar_t*)_alloca((length+1)*sizeof(wchar_t));MultiByteToWideChar(65001,0,path,-1,wide,0x3fffffff);if(DeleteFileW(wide))return g_000000014157AB8C;if(GetLastError()==5){SetFileAttributesW(wide,128);if(DeleteFileW(wide))return g_000000014157AB8C;}return GetLastError();}
