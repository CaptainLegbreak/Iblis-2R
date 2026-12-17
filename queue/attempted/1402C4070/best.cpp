// iblis: std:c++17
#include <optional>
#include <ctime>
// Non-original timestamp value models the observed nontrivial optional temporary lifetime; its sole payload is the actual signed64 timestamp.
struct Time{long long value;Time()=default;Time(long long n):value(n){}~Time(){}};struct Event{long long time;};
Event* sub_00000001402C2F80(long long,int); // 0x00000001402C2F80
Event* sub_00000001402C31D0(long long); // 0x00000001402C31D0
std::optional<Time> sub_00000001402C3F50(Event*,long long); // 0x00000001402C3F50
namespace Logger{typedef char* va_list_1402C2420;extern "C" void __cdecl __va_start(va_list_1402C2420*,...);
#pragma intrinsic(__va_start)
__declspec(noinline) static void sub_00000001402C2420(void*,const char*,...);}
// Actual complete verified19B logger, internal noinline exposes real clobbers.
// 0x00000001402C2420
void Logger::sub_00000001402C2420(void* pA,const char* szFormat,...){va_list_1402C2420 args;__va_start(&args,szFormat);args=nullptr;}
// 0x00000001402C4070
std::optional<Time> sub_00000001402C4070(){auto now=_time64(nullptr);auto config=sub_00000001402C2F80(now,0);if(!config){Logger::sub_00000001402C2420((void*)"Desecrate","DesecrateGetUpcomingBreakStartTime - No config found.");return std::nullopt;}auto result=sub_00000001402C3F50(config,now);auto next=sub_00000001402C31D0(config->time);while(next&&!result){auto nextResult=sub_00000001402C3F50(next,next->time);if(nextResult)result=std::move(nextResult);next=sub_00000001402C31D0(next->time);}return result;}
