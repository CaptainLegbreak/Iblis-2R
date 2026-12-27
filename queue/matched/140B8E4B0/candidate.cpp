// The Debug build's source for this function (Iblis-2R-Debug 0x143CA1AE0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <cstring>
namespace dbg_140336270 {
struct Interface_1416D7770
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
static __forceinline void* Call_sub_0000000140B3AC60() { return (void*)sub_0000000140B3AC60(); }

static __forceinline void sub_0000000140336270(void* pArg1, void* pArg2)
{
    void* pLocal1 = Call_sub_0000000140B3AC60();
    ((Interface_1416D7770*)pLocal1)->vf4(pArg2);
}

}
namespace dbg_1403359D0 {
struct Object_1403359D0;
struct Object_1403359D0
{
    void* p00;                              // 0x00
    char _unk0x08[0x8];
    unsigned long long n10;                 // 0x10
};

static __forceinline void sub_0000000140336270(void* a0, void* a1) { dbg_140336270::sub_0000000140336270((void*)a0, (void*)a1); }

static __forceinline void sub_00000001403359D0(Object_1403359D0* pArg1)
{
    if (!(pArg1->n10 >> 63 & 1))
        sub_0000000140336270(pArg1, pArg1->p00);
}

}
namespace dbg_140335510 {
struct UNIT;

static __forceinline UNIT* sub_00000001403359D0(UNIT* a0) { dbg_1403359D0::sub_00000001403359D0((dbg_1403359D0::Object_1403359D0*)a0); return (UNIT*)0; }

static __forceinline UNIT* sub_0000000140335510(UNIT* pUnit)
{
    return sub_00000001403359D0(pUnit);
}

}
namespace dbg_140336310 {
static __forceinline void* sub_0000000140336310(char* pArg1)
{
    return *pArg1 ? (void*)strlen(pArg1) : nullptr;
}

}
namespace dbg_140384160 {
struct Object_140384160;
struct Object_140384160
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
};

static __forceinline void* sub_0000000140336310(void* a0) { return (void*)dbg_140336310::sub_0000000140336310((char*)a0); }

namespace blz { namespace string {
static __forceinline void* from_c_str(Object_140384160* pArg1, void* pArg2)
{
    pArg1->p00 = pArg2;
    pArg1->p08 = sub_0000000140336310(pArg2);
    return pArg1;
}
}}

}
namespace dbg_140387B90 {
struct LootFilterString;

static __forceinline void* sub_0000000140336310(void* a0) { return (void*)dbg_140336310::sub_0000000140336310((char*)a0); }
void assign(LootFilterString*, char const*, unsigned long long);   // 0x00000001400648B0
// iblis: differs the debug build's source gives it this prototype

static __forceinline void* sub_0000000140387B90(LootFilterString* pArg1, void* pArg2)
{
    assign(pArg1, (char const*)pArg2, (unsigned long long)sub_0000000140336310(pArg2));
    return pArg1;
}

}
namespace dbg_1403975D0 {
struct Object_140E9CB30;
struct Object_140E9CB30
{
    char _unk0x00[0x8];
    void* p08;                              // 0x08
};

static __forceinline bool sub_00000001403975D0(Object_140E9CB30* pArg1)
{
    return !pArg1->p08;
}

}
namespace dbg_14033DC20 {
static __forceinline long long sub_000000014033DC20(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140F44550 {
extern void* g_00000001419018F8;   // 0x00000001419018F8
static __forceinline void* sub_000000014033DC20(void* a0) { return (void*)(unsigned long long)dbg_14033DC20::sub_000000014033DC20((char*)a0); }
void* sub_0000000140477C70(unsigned short, void*);   // 0x0000000140477C70
static __forceinline void* Call_sub_0000000140477C70(short a0, void* a1) { return (void*)sub_0000000140477C70((unsigned short)a0, (void*)a1); }

static __forceinline void* sub_0000000140F44550(unsigned short nArg1)
{
    return Call_sub_0000000140477C70(nArg1, sub_000000014033DC20(((char*)&g_00000001419018F8)));
}

}
struct Buffer;
struct LootFilterString;
struct Object_143CA1AE0;
struct Object_143CA1AE0_1;
struct Object_143CA1AE0_2;
struct Object_143CA1AE0_3;
struct Object_143CA1AE0_3
{
    short n00;                              // 0x00
    char _unk0x02[0x2];
};
struct Object_143CA1AE0_2
{
    char _unk0x00[0x10];
};
struct Object_143CA1AE0_1
{
    char _unk0x00[0x10];
};
struct Object_143CA1AE0
{
    char _unk0x00[0x8];
    int n08;                                // 0x08
    char _unk0x0C[0x4];
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
};
struct Buffer
{
    char _unk0x00[0x28];
};

extern Object_143CA1AE0_3 g_000000014169EAB0[];   // 0x000000014169EAB0
static __forceinline void FreeBuffer(Buffer& a0) { dbg_140335510::sub_0000000140335510((dbg_140335510::UNIT*)&a0); }
static __forceinline void* sub_0000000140384160(void* a0, void* a1) { return (void*)dbg_140384160::blz::string::from_c_str((dbg_140384160::Object_140384160*)a0, (void*)a1); }
static __forceinline void* sub_0000000140387B90(LootFilterString* a0, void* a1) { return (void*)dbg_140387B90::sub_0000000140387B90((dbg_140387B90::LootFilterString*)a0, (void*)a1); }
static __forceinline bool sub_00000001403975D0(void* a0) { return dbg_1403975D0::sub_00000001403975D0((dbg_1403975D0::Object_140E9CB30*)a0); }
void* MoveFrom(void*, void*);   // 0x000000014007A040
// iblis: differs the debug build's source gives it this prototype
void* sub_0000000140084AD0(void*, void*, ...);   // 0x0000000140084AD0
// iblis: differs the debug build's source gives it this prototype
static __forceinline void* sub_0000000140F44550(unsigned short a0) { return (void*)dbg_140F44550::sub_0000000140F44550((unsigned short)a0); }
struct StringView_1401A9400;
void* sub_0000000140477D70(StringView_1401A9400 const*);   // 0x0000000140477D70
static __forceinline void* Call_sub_0000000140477D70(void* a0) { return (void*)sub_0000000140477D70((StringView_1401A9400 const*)a0); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))
void* sub_0000000140B8E690(void*, void*, void*, void*);   // 0x0000000140B8E690

// 0x0000000140B8E4B0
unsigned char sub_0000000140B8E4B0(void* pArg1, Object_143CA1AE0* pArg2, LootFilterString* pArg3)
{
    bool bLocal1 = pArg2->n28 == 0 && !pArg2->p10;
    if (!bLocal1)
    {
        Buffer tLocal2;
        MoveFrom(pArg3, sub_0000000140B8E690(pArg1, &tLocal2, pArg2->p10, pArg2->p18));
        FreeBuffer(tLocal2);
        if (sub_00000001403975D0(pArg3) && pArg2->n08 >= 0 && pArg2->n08 < 26)
        {
            if (pArg2->n28 == 21 && pArg2->p20 > nullptr)
            {
                if (pArg2->n08 == 9)
                {
                    void* pLocal3 = pArg2->p20;
                    Object_143CA1AE0_1 tLocal4;
                    Object_143CA1AE0_1* pLocal5 = &tLocal4;
                    void* pLocal6 = Call_sub_0000000140477D70(sub_0000000140384160(pLocal5, (void*)"GameCreateTimeRemainingFormatString"));
                    sub_0000000140084AD0(pArg3, pLocal6, pLocal3);
                }
                else if (pArg2->n08 == 10)
                {
                    void* pLocal7 = pArg2->p20;
                    Object_143CA1AE0_2 tLocal8;
                    Object_143CA1AE0_2* pLocal9 = &tLocal8;
                    void* pLocal10 = Call_sub_0000000140477D70(sub_0000000140384160(pLocal9, (void*)"GameJoinTimeRemainingFormatString"));
                    sub_0000000140084AD0(pArg3, pLocal10, pLocal7);
                }
            }
            else
                sub_0000000140387B90(pArg3, sub_0000000140F44550(g_000000014169EAB0[pArg2->n08].n00));
        }
        if (!pArg2->p10)
            LogRelease((char const*)"D2BackendServices", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2BackendServices\\src\\D2BackendServiceSystem.cpp", 738, (char const*)"Got error with no error code. BackendResponseType: %d BackendErrorResult: %d", pArg2->n08, pArg2->n28);
        if (sub_00000001403975D0(pArg3))
            sub_0000000140387B90(pArg3, sub_0000000140F44550(0x14FC));
    }
    return bLocal1;
}
