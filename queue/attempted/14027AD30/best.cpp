// iblis: std:c++17
#include <optional>
using Time=long long;
Time common_time(Time*); // 0x00000001414E7F94
// Non-original config time prefix; fields follow actual scheduling arithmetic.
struct Config_14027B070{Time start,end;unsigned minutes,extra;};
Config_14027B070* sub_0000000140279E90(Time,int); // 0x0000000140279E90
Time* sub_000000014027A0E0(Time); // 0x000000014027A0E0
namespace Desecrate{static __declspec(noinline) void sub_0000000140279340(void*,const char*,...);}
// Full actual verified logger body, private noinline to retain native call and true register effects.
typedef char* va_list_140279340;
extern "C" void __cdecl __va_start(va_list_140279340*, ...);
#pragma intrinsic(__va_start)

// 0x0000000140279340
void Desecrate::sub_0000000140279340(void* pA, const char* szFormat, ...)
{
    va_list_140279340 args;
    __va_start(&args, szFormat);
    args = nullptr;   // non-original: stands in for va_end
}
// 0x000000014027AD30
std::optional<Time> sub_000000014027AD30(){auto now=common_time(nullptr);auto config=sub_0000000140279E90(now,0);if(!config){Desecrate::sub_0000000140279340((void*)"Desecrate","DesecrateGetNextZoneStartTime - No config found.");auto fallback=sub_000000014027A0E0(now);if(fallback)return *fallback;return std::nullopt;}Time period=(config->minutes+config->extra)*60u;Time elapsed=now-config->start;Time quotient=(elapsed<0?elapsed-period+1:elapsed)/period;int index=quotient<=-1?-1:(int)quotient;if(index<0){Desecrate::sub_0000000140279340((void*)"Desecrate","DesecrateGetNextZoneStartTime - Attempting to get the start time of desecrateNum %d. Resetting to 0.",index);index=0;}else ++index;Time result=config->start+(Time)index*((config->minutes+config->extra)*60u);if(result>=config->end)return config->end;return result;}
