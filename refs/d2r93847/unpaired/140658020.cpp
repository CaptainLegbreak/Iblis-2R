// 0x0000000140658020  D2Prism\src\D2Prism.cpp
// D2R-only (D2Prism, D2Prism.cpp line 1793): PrismEndDraw (named by its profiler site): ends the render pass
// of the current frame's command list (picked from the renderer's fixed vector at +0x2E60 by the double-buffer flag
// 0x1433ED6B0) on the main target, then finishes the frame (0x140654900), counts it (0x1433ED6D8) and runs the
// post-frame steps. Profiler scope as in 0x14073E560.
extern "C" unsigned __int64 __rdtsc();
#pragma intrinsic(__rdtsc)


struct ProfilerSite
{
    const char* szSignature;                         // +0x00
    const char* szFunction;                          // +0x08
    const char* szFile;                              // +0x10
    int nLine;                                       // +0x18
};

#pragma pack(push, 1)
struct ProfilerEvent
{
    unsigned char nType;                             // +0x00
    unsigned long long nTicks;                       // +0x01
    const ProfilerSite* pSite;                       // +0x09
    char _unk0x11[0xF];
};
#pragma pack(pop)

struct ProfilerBuffer
{
    char _unk0x00[0x28];
    unsigned long long nCount;                       // +0x28
    char _unk0x30[0x18];
    ProfilerEvent* pEvents;                          // +0x48
};

extern "C" char __iso_volatile_load8(const volatile char*);
extern "C" __int64 __iso_volatile_load64(const volatile __int64*);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(__iso_volatile_load8)
#pragma intrinsic(__iso_volatile_load64)
#pragma intrinsic(_ReadWriteBarrier)

struct AtomicBool
{
    bool bValue;

    bool load() const
    {
        char nByte = __iso_volatile_load8(reinterpret_cast<const volatile char*>(&bValue));
        _ReadWriteBarrier();
        return reinterpret_cast<bool&>(nByte);
    }
};

struct AtomicU64
{
    unsigned long long nValue;

    unsigned long long load() const
    {
        unsigned long long nResult = __iso_volatile_load64(reinterpret_cast<const volatile __int64*>(&nValue));
        _ReadWriteBarrier();
        return nResult;
    }
};

struct ProfilerContext
{
    char _unk0x000[0x118];
    AtomicBool bEnabled;                             // +0x118
    char _unk0x119[0x7];
    AtomicU64 nFrame;                                // +0x120
};

void sub_0000000140078490(ProfilerBuffer* pBuffer, unsigned long long nCount);   // 0x0000000140078490
ProfilerContext* sub_00000001412A5A20();   // 0x00000001412A5A20
ProfilerBuffer* sub_00000001412A5D30();   // 0x00000001412A5D30

struct ProfilerScope
{
    bool bActive;
    unsigned long long nFrame;

    ProfilerScope(const ProfilerSite* pSite)
    {
        if (sub_00000001412A5A20()->bEnabled.load())
        {
            bActive = true;
            const unsigned long long nNow = sub_00000001412A5A20()->nFrame.load();
            ProfilerBuffer* pBuffer = sub_00000001412A5D30();
            const unsigned long long nCount = pBuffer->nCount;
            const unsigned long long nIndex = nCount & 0x7F;
            if (!nIndex)
            {
                sub_0000000140078490(pBuffer, nCount);
            }

            ProfilerEvent* pEvent = &pBuffer->pEvents[nIndex];
            pEvent->nType = 0xD;
            pEvent->nTicks = __rdtsc();
            pEvent->pSite = pSite;
            pBuffer->nCount = nCount + 1;
            nFrame = nNow;
        }
        else
        {
            bActive = false;
        }
    }

    ~ProfilerScope()
    {
        if (bActive && sub_00000001412A5A20()->nFrame.load() == nFrame)
        {
            ProfilerBuffer* pBuffer = sub_00000001412A5D30();
            const unsigned long long nCount = pBuffer->nCount;
            const unsigned long long nIndex = nCount & 0x7F;
            if (!nIndex)
            {
                sub_0000000140078490(pBuffer, nCount);
            }

            ProfilerEvent* pEvent = &pBuffer->pEvents[nIndex];
            pEvent->nType = 0xF;
            pEvent->nTicks = __rdtsc();
            pBuffer->nCount = nCount + 1;
        }
    }
};

class CmdList;
struct PrismRenderTarget;

extern unsigned char g_00000001433ED6B0;   // 0x00000001433ED6B0
extern int g_00000001433ED6D8;   // 0x00000001433ED6D8
extern PrismRenderTarget g_000000014336EDB8;   // 0x000000014336EDB8

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
CmdList** sub_0000000140F1A810(void* pVector, int nIndex, bool bCheck);   // 0x0000000140F1A810
void sub_0000000140653950(CmdList* pCmdList, const PrismRenderTarget* pTarget);   // 0x0000000140653950
void sub_0000000140654900();   // 0x0000000140654900
void sub_0000000141457070();   // 0x0000000141457070
void* sub_00000001409124E0();   // 0x00000001409124E0
void sub_0000000140911A20(void* pSystem);   // 0x0000000140911A20

void PrismEndDraw();

// 0x0000000140658020
void PrismEndDraw()
{
    static const ProfilerSite tSite = { "void __cdecl PrismEndDraw(void)", "PrismEndDraw", "D2Prism\\src\\D2Prism.cpp", 1793 };
    ProfilerScope tScope(&tSite);

    sub_0000000140653950(*sub_0000000140F1A810(sub_0000000140E21140() + 0x2E60, g_00000001433ED6B0 != 0, true), &g_000000014336EDB8);
    sub_0000000140654900();
    ++g_00000001433ED6D8;
    sub_0000000141457070();
    sub_0000000140911A20(sub_00000001409124E0());
}
