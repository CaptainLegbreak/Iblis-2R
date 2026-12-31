#include <xlocinfo>
#include "stdarg.h"
#include <atomic>
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_141321A40
{

struct Source_141321F90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release(void* pItem);
};
extern Source_141321F90* g_0000000141D21388;   // 0x0000000141D21388
extern std::atomic<bool> g_0000000141D205DA;   // 0x0000000141D205DA
#pragma pack(push, 1)
struct Message_141321A40
{
    unsigned char nKind;                    // 0x00
    int nValue;                             // 0x01
};
#pragma pack(pop)
void* sub_0000000141321590(unsigned char nType, bool bWait, unsigned int nSize, Message_141321A40** ppData, int* pIndex);   // 0x0000000141321590
void sub_00000001413216E0(void* pItem, int nIndex);   // 0x00000001413216E0

// Sends the five-byte answer through the source.
// 0x0000000141321A40
static __declspec(noinline) void sub_0000000141321A40(unsigned char nKind, int nValue)
{
    if (!g_0000000141D205DA)
        return;
    int nIndex = 0;
    Message_141321A40* pData = nullptr;
    void* pItem = sub_0000000141321590(2, true, sizeof(Message_141321A40), &pData, &nIndex);
    if (pItem)
    {
        Message_141321A40* p = pData; const int n = nIndex; p->nValue = nValue; p->nKind = nKind;
        sub_00000001413216E0(pItem, n);
        g_0000000141D21388->Release(pItem);
    }
}

template<class A0, class A1> __forceinline void Call(A0&& a0, A1&& a1)
{
    sub_0000000141321A40((unsigned char)a0, (int)a1);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x145333910) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17


namespace dbg_140367A90 {
struct D2ClientGlobalsStrc
{
    char _unk0x00[0x08];
};

extern D2ClientGlobalsStrc g_0000000149D2B8B8;

static __forceinline D2ClientGlobalsStrc* GetGlobalInitParams()
{
    return &g_0000000149D2B8B8;
}

}
namespace dbg_143AAE740 {
static __forceinline int sub_0000000143AAE740(const char* pArg1, const char* pArg2, const char* pArg3, const char* pArg4, const _Collvec* pArg5)
{
    return _Strcoll(pArg1, pArg2, pArg3, pArg4, pArg5);
}

}
namespace dbg_140905B10 {
struct Object_140905B10;
struct Object_140905B10
{
    void* p00;                          // 0x00
};

static __forceinline void* sub_0000000140367A90() { return (void*)dbg_140367A90::GetGlobalInitParams(); }
static __forceinline int sub_0000000143AAE740(void* a0, void* a1, void* a2, void* a3, void* a4) { return (int)dbg_143AAE740::sub_0000000143AAE740((const char*)a0, (const char*)a1, (const char*)a2, (const char*)a3, (const _Collvec*)a4); }

static __forceinline int sub_0000000140905B10(void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    return (int)sub_0000000143AAE740(((Object_140905B10*)sub_0000000140367A90())->p00, pArg1, pArg2, pArg3, pArg4);
}

}
namespace dbg_1417D5050 {
static __forceinline int sub_0000000140905B10(void* a0, void* a1, void* a2, void* a3) { return (int)dbg_140905B10::sub_0000000140905B10((void*)a0, (void*)a1, (void*)a2, (void*)a3); }
extern "C" void* __acrt_iob_func(unsigned int);

static __forceinline int sub_00000001417D5050(void* pArg1, ...)
{
    char* pLocal1;
    va_start(pLocal1, pArg1);
    void* pLocal2 = pLocal1;
    void* pLocal3 = __acrt_iob_func(1);
    int nLocal4 = sub_0000000140905B10(pLocal3, pArg1, 0, pLocal2);
    pLocal1 = 0;
    return nLocal4;
}

}
namespace dbg_1453336E0 {
extern "C" __declspec(dllimport) void Sleep(int);

static __forceinline void sub_00000001453336E0(int nArg1)
{
    Sleep(nArg1);
}

}
struct Object_145333280;
struct Object_145333280
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*);
};

struct Source_141321F90;
extern unsigned char g_0000000141D205D9;   // 0x0000000141D205D9
extern unsigned char g_0000000141D205DB;   // 0x0000000141D205DB
int sub_0000000140A40480(void*, ...);   // 0x0000000140A40480
// iblis: differs the debug build's source gives it this prototype
static __forceinline void sub_00000001453336E0(int a0) { dbg_1453336E0::sub_00000001453336E0(a0); }
void* sub_0000000141321BF0();   // 0x0000000141321BF0
int sub_0000000141321FE0(void*);   // 0x0000000141321FE0
bool sub_00000001413218B0();   // 0x00000001413218B0
static __forceinline void Ask_sub_0000000141321A40(unsigned char a0, int a1) { ::Known_141321A40::Call(a0, a1); }
struct Item_141322870;
Item_141322870* sub_0000000141322630();   // 0x0000000141322630
static __forceinline void* Call_sub_0000000141322630() { return (void*)sub_0000000141322630(); }

// 0x00000001413221F0
int sub_00000001413221F0(void* pArg1)
{
    int nLocal1 = 0;

    while (!*(volatile bool*)&g_0000000141D205DB)
    {
        void* pLocal2 = Call_sub_0000000141322630();
        if (pLocal2)
            (*(Object_145333280**)&(*(Source_141321F90**)&::Known_141321A40::g_0000000141D21388))->Slot2(pLocal2);
        if (!*(volatile bool*)&g_0000000141D205D9)
        {
            sub_00000001453336E0(1000);
            continue;
        }
        g_0000000141D205D9 = 0;
        if (!sub_00000001413218B0())
        {

            Ask_sub_0000000141321A40(2, 0);
            continue;
        }
        void* pLocal3 = sub_0000000141321BF0();
        if (!pLocal3)
        {

            continue;
        }
        nLocal1 = sub_0000000141321FE0(pLocal3);
        Ask_sub_0000000141321A40(1, nLocal1);
    }

    return nLocal1;
}
