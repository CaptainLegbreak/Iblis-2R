#include <optional>
// iblis: std:c++17
typedef char* va_list_140279340;
extern "C" void __cdecl __va_start(va_list_140279340*, ...);
#pragma intrinsic(__va_start)

namespace{
__declspec(noinline)
// 0x0000000140279340
static void sub_0000000140279340(void* pA, const char* szFormat, ...)
{
    va_list_140279340 args;
    __va_start(&args, szFormat);
    args = nullptr;   // non-original: stands in for va_end
}
}
struct Config{long long start,end;unsigned activeMinutes,breakMinutes;};struct OptionalTime{long long value;bool valid;};
inline long long FloorDivide(long long value,long long divisor){if(value<0){value-=divisor;++value;}return value/divisor;}
// 0x000000014027AE60
std::optional<long long> sub_000000014027AE60(Config*config,long long now){if(!config){sub_0000000140279340(const_cast<char*>("Desecrate"),"DesecrateGetUpcomingBreakStartTime - No config found.");return std::nullopt;}if(!config->breakMinutes){return std::nullopt;}unsigned cycle=(config->activeMinutes+config->breakMinutes)*60;long long quotient=FloorDivide(now-config->start,cycle);int index=quotient<=-1?-1:static_cast<int>(quotient);if(index<0){sub_0000000140279340(const_cast<char*>("Desecrate"),"DesecrateGetUpcomingBreakStartTime - Attempting to get the break start time of desecrateNum %d. Resetting to 0.",index);index=0;}cycle=(config->activeMinutes+config->breakMinutes)*60;unsigned offset=config->activeMinutes*60;long long next=static_cast<unsigned>(index)*static_cast<unsigned long long>(cycle)+offset+config->start;if(now>next)next=static_cast<long long>(index+1)*cycle+offset+config->start;if(now>next){sub_0000000140279340(const_cast<char*>("Desecrate"),"DesecrateGetUpcomingBreakStartTime - Could not find valid upcoming break start time. Aborting.");return std::nullopt;}if(next>=config->end){sub_0000000140279340(const_cast<char*>("Desecrate"),"DesecrateGetUpcomingBreakStartTime - Next break time on this config is past the end time. Aborting.");return std::nullopt;}return next;}
