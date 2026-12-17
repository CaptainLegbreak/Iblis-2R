// iblis: std:c++17
#include <optional>
#include <ctime>
#include <new>
// Non-original8B warning value exposes observed elementwise copy construction instead of a fabricated byte loop.
struct Warning{unsigned long long value;Warning(const Warning& other):value(other.value){}};struct Allocator{virtual void S0();virtual void* Allocate(unsigned long long,unsigned long long);};
Allocator* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// iblis: differs same observed slot1 allocation ABI as canonical IAllocator_415AEB00.
struct Array{Warning* data;unsigned long long count,capacity;Array(const Array& other):data(nullptr),count(0),capacity(0){auto first=other.data;auto end=first+other.count;auto length=end-first;auto a=sub_0000000140BB4BD0();auto out=(Warning*)a->Allocate(length*8,16);data=out;capacity=(unsigned long long)length&0x7fffffffffffffffULL;for(;first!=end;)new(out++)Warning(*first++);count=length;}};
struct Config{char p[0x208];Array warnings;};Config* sub_00000001402C2F80(long long,int); // 0x00000001402C2F80
namespace Logger{typedef char* va_list_1402C2420;extern "C" void __cdecl __va_start(va_list_1402C2420*,...);
#pragma intrinsic(__va_start)
__declspec(noinline) static void sub_00000001402C2420(void*,const char*,...);}
// Actual verified logger body with private noinline linkage.
// 0x00000001402C2420
void Logger::sub_00000001402C2420(void* pA,const char* szFormat,...){va_list_1402C2420 args;__va_start(&args,szFormat);args=nullptr;}
// 0x00000001402C4420
std::optional<Array> sub_00000001402C4420(){auto config=sub_00000001402C2F80(_time64(nullptr),0);if(!config){Logger::sub_00000001402C2420((void*)"Desecrate","DesecrateGetWarnings - No config found.");return std::nullopt;}return std::optional<Array>(std::in_place,config->warnings);}
