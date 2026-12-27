// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140B4BD10
{

extern const char g_00000001415C32E8[];   // 0x00000001415C32E8

// Writes bytes as lower-case hex text (an empty text when they do not fit) and returns the length that all of them need.
// 0x0000000140B4BD10
static __declspec(noinline) long long sub_0000000140B4BD10(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize)
{
    unsigned long long nNeeded = nSize * 2;
    if (szOut && nCapacity)
    {
        char* pOut = szOut;
        char* const pEnd = szOut + nCapacity - 1;
        long long i = 0;
        while (pOut < pEnd)
        {
            if (i >= nSize || pEnd - pOut < 2)
                break;
            *pOut++ = g_00000001415C32E8[pSource[i] >> 4];
            *pOut++ = g_00000001415C32E8[pSource[i] & 0xF];
            ++i;
        }
        if (pOut != szOut + nNeeded)
            *szOut = 0;
        else
            *pOut = 0;
    }
    return nNeeded;
}

template<class A0, class A1, class A2, class A3> __forceinline long long Call(A0&& a0, A1&& a1, A2&& a2, A3&& a3)
{
    return sub_0000000140B4BD10((char*)a0, (unsigned long long)a1, (const unsigned char*)a2, (unsigned long long)a3);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x1435F5E30) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140FAF2F0 {
static __forceinline int sub_0000000140FAF2F0(void* pArg1)
{
    return 16;
}

}
namespace dbg_1435F0A00 {
struct Object_1435F0A00;
struct Object_1435F0A00
{
    unsigned char n00;                  // 0x00
};

static __forceinline int sub_0000000140FAF2F0(void* a0) { return dbg_140FAF2F0::sub_0000000140FAF2F0((void*)a0); }
namespace cas {
static __forceinline long long Ask_sub_0000000140B4BD10(char* a0, unsigned long long a1, unsigned char const* a2, unsigned long long a3) { return (long long)::Known_140B4BD10::Call(a0, a1, a2, a3); }
}

static __forceinline long long sub_00000001435F0A00(void* dst, unsigned long long dstLen, Object_1435F0A00* key)
{
    return cas::Ask_sub_0000000140B4BD10((char*)dst, dstLen, (unsigned char const*)(&key->n00), (unsigned long long)(unsigned int)sub_0000000140FAF2F0(&key->n00));
}

}
namespace dbg_1435FAEE0 {
static __forceinline void* sub_00000001435F0A00(void* a0, void* a1, void* a2) { return (void*)(unsigned long long)dbg_1435F0A00::sub_00000001435F0A00((void*)a0, (unsigned long long)(unsigned long long)a1, (dbg_1435F0A00::Object_1435F0A00*)a2); }

static __forceinline void* sub_00000001435FAEE0(void* pArg1, void* pArg2)
{
    return sub_00000001435F0A00(pArg1, (void*)33, pArg2);
}

}
struct Object_1435F5E30;
struct Object_1435F5E30
{
    char _unk0x00[0x28];
};

static __forceinline void* sub_00000001435FAEE0(void* a0, void* a1) { return (void*)dbg_1435FAEE0::sub_00000001435FAEE0((void*)a0, (void*)a1); }
int sub_0000000140AECE80(void*, void*);   // 0x0000000140AECE80
static __forceinline int Call_sub_0000000140AECE80(void* a0, void* a1, int a2, unsigned char a3) { return sub_0000000140AECE80(a0, a1); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

// 0x0000000140AE2CB0
void sub_0000000140AE2CB0(void* pArg1, void* pArg2, void** pArg3)
{
    LogRelease((char const*)"casc", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\casc\\1.4.28\\src\\dynamic.cpp", 279, (char const*)"Missing archive detected for offset '%llu'", *pArg3);
    int nLocal1 = Call_sub_0000000140AECE80(pArg1, pArg2, 1, 0);
    if (nLocal1 != 0)
    {
        Object_1435F5E30 tLocal2;
        sub_00000001435FAEE0(&tLocal2, pArg2);
        LogRelease((char const*)"casc", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\casc\\1.4.28\\src\\dynamic.cpp", 286, (char const*)"Failed to delete key %s after missing archive detected.", &tLocal2);
    }
}
