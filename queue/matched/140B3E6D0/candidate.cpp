typedef void* HMODULE;typedef long long(__stdcall*FARPROC)();
extern "C" __declspec(dllimport) HMODULE __stdcall LoadLibraryW(const wchar_t*);
extern "C" __declspec(dllimport) FARPROC __stdcall GetProcAddress(HMODULE,const char*);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HMODULE);
extern const wchar_t g_000000014169ADD0[]; // 0x000000014169ADD0
extern unsigned long long g_0000000141CFBEF8; // 0x0000000141CFBEF8
struct ProcessorPowerInfo{unsigned long number,maxMhz,currentMhz,mhzLimit,maxIdleState,currentIdleState;};
// Non-original record names use documented24B PROCESSOR_POWER_INFORMATION, observed4-record output96 andMaxMhz→Hz.
// 0x0000000140B3E6D0
int sub_0000000140B3E6D0(){int result=0;auto module=LoadLibraryW(g_000000014169ADD0);if(module){using Query=long(__stdcall*)(int,void*,unsigned long,void*,unsigned long);auto query=reinterpret_cast<Query>(GetProcAddress(module,"CallNtPowerInformation"));if(query){ProcessorPowerInfo info[4];if(query(11,nullptr,0,info,sizeof(info))==0){g_0000000141CFBEF8=static_cast<unsigned long long>(info[0].maxMhz)*1000000;result=1;}}FreeLibrary(module);}return result;}
