// The Debug build's source for this function (Iblis-2R-Debug 0x143280A10) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "intrin.h"
namespace dbg_141017520 {
static __forceinline int sub_0000000141017520(void* pArg1)
{
    return 0x400;
}

}
namespace dbg_143284F70 {
static __forceinline bool sub_0000000143284F70(int nArg1)
{
    return nArg1 == 0;
}

}
namespace dbg_143284FC0 {
static __forceinline int sub_0000000143284FC0(int nValue)
{
    return nValue;
}

}
namespace dbg_143285000 {
static __forceinline int sub_0000000143285000(int nArg1, int nArg2)
{
    return nArg1 & nArg2;
}

}
namespace dbg_143781E10 {
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent();

static __forceinline bool sub_0000000143781E10_IsDebuggerPresent()
{
    return IsDebuggerPresent() != 0;
}

}
struct Object_143280A10;
struct Object_143280A10
{
    long long _unk0x00[128];
};

static __forceinline int sub_0000000141017520(void* a0) { return dbg_141017520::sub_0000000141017520((void*)a0); }
void sub_00000001409A2790(void*, void*, unsigned char, void*, void*, int, void*);   // 0x00000001409A2790
// iblis: differs the debug build's source gives it this prototype
static __forceinline bool sub_0000000143284F70(int a0) { return dbg_143284F70::sub_0000000143284F70(a0); }
static __forceinline int sub_0000000143284FC0(int a0) { return dbg_143284FC0::sub_0000000143284FC0(a0); }
static __forceinline int sub_0000000143285000(int a0, int a1) { return dbg_143285000::sub_0000000143285000(a0, a1); }
void sub_0000000140B53460(char const*);   // 0x0000000140B53460
static __forceinline bool bcIsDebuggerPresent() { return dbg_143781E10::sub_0000000143781E10_IsDebuggerPresent(); }
extern "C" int fflush(void*);
extern "C" void* __acrt_iob_func(unsigned int);   // 0x00000001414F8118
// iblis: differs the debug build's source gives it this prototype
extern "C" int fputs(const char*, void*);

namespace pmDefaultLogHandler {
// 0x00000001409A26D0
void OnEvent(void* pArg1, unsigned char level, void* function, void* r, int flags, void* message)
{
    Object_143280A10 buf;
    sub_00000001409A2790(&buf, (void*)(unsigned long long)(unsigned int)sub_0000000141017520(&buf), level, function, r, 1, message);
    if (bcIsDebuggerPresent() && sub_0000000143284F70(sub_0000000143285000(flags, 1)))
    {
        sub_0000000140B53460((char const*)(&buf));
    }
    else
    {
        fputs((const char*)(&buf), __acrt_iob_func(1));
        fflush(__acrt_iob_func(1));
    }
    if (bcIsDebuggerPresent() && sub_0000000143284FC0(sub_0000000143285000(flags, 2)))
    {
        __debugbreak();
    }
}
}
