// iblis: std:c++17
#include <optional>
using Time=long long;
Time common_time(Time*); // 0x000000014157A840
// Non-original config time prefix; fields follow actual scheduling arithmetic.
struct Config_1402C4160{Time start,end;unsigned minutes,extra;};
Config_1402C4160* sub_00000001402C2F80(Time,int); // 0x00000001402C2F80
Time* sub_00000001402C31D0(Time); // 0x00000001402C31D0
namespace Desecrate{static __declspec(noinline) void sub_00000001402C2420(void*,const char*,...);}
// Full actual verified logger body, private noinline to retain native call and true register effects.
typedef char* va_list_1402C2420;
extern "C" void __cdecl __va_start(va_list_1402C2420*, ...);
#pragma intrinsic(__va_start)

// 0x00000001402C2420
void Desecrate::sub_00000001402C2420(void* pA, const char* szFormat, ...)
{
    va_list_1402C2420 args;
    __va_start(&args, szFormat);
    args = nullptr;   // non-original: stands in for va_end
}
// 0x00000001402C3E20
std::optional<Time> sub_00000001402C3E20(){auto now=common_time(nullptr);auto config=sub_00000001402C2F80(now,0);if(!config){Desecrate::sub_00000001402C2420((void*)"Desecrate","DesecrateGetNextZoneStartTime - No config found.");auto fallback=sub_00000001402C31D0(now);if(fallback)return *fallback;return std::nullopt;}Time period=(config->minutes+config->extra)*60u;Time elapsed=now-config->start;Time quotient=(elapsed<0?elapsed-period+1:elapsed)/period;int index=quotient<=-1?-1:(int)quotient;if(index<0){Desecrate::sub_00000001402C2420((void*)"Desecrate","DesecrateGetNextZoneStartTime - Attempting to get the start time of desecrateNum %d. Resetting to 0.",index);index=0;}else ++index;Time result=config->start+(Time)index*((config->minutes+config->extra)*60u);if(result>=config->end)return config->end;return result;}
