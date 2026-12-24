// iblis: std:c++17
#include <optional>
#include <ctime>
// Non-original timestamp value models the observed nontrivial optional temporary lifetime; its sole payload is the actual signed64 timestamp.
struct Time{long long value;Time()=default;Time(long long n):value(n){}~Time(){}};struct Event{long long time;};
Event* sub_0000000140279E90(long long,int); // 0x0000000140279E90
Event* sub_000000014027A0E0(long long); // 0x000000014027A0E0
std::optional<Time> sub_000000014027AE60(Event*,long long); // 0x000000014027AE60
namespace Logger{typedef char* va_list_140279340;extern "C" void __cdecl __va_start(va_list_140279340*,...);
#pragma intrinsic(__va_start)
__declspec(noinline) static void sub_0000000140279340(void*,const char*,...);}
// Actual complete verified19B logger, internal noinline exposes real clobbers.
// 0x0000000140279340
void Logger::sub_0000000140279340(void* pA,const char* szFormat,...){va_list_140279340 args;__va_start(&args,szFormat);args=nullptr;}
// 0x000000014027AF80
std::optional<Time> sub_000000014027AF80(){auto now=_time64(nullptr);auto config=sub_0000000140279E90(now,0);if(!config){Logger::sub_0000000140279340((void*)"Desecrate","DesecrateGetUpcomingBreakStartTime - No config found.");return std::nullopt;}auto result=sub_000000014027AE60(config,now);auto next=sub_000000014027A0E0(config->time);while(next&&!result){auto nextResult=sub_000000014027AE60(next,next->time);if(nextResult)result=std::move(nextResult);next=sub_000000014027A0E0(next->time);}return result;}
