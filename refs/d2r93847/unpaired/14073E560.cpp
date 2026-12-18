// 0x000000014073E560  D2Prism\src\Translation\unit_translation.cpp
// D2R-only (D2Prism unit translation): an inner lambda of UnitTranslationLayer::SimulationTick: runs the Vfx
// attributes pass (0x140790920) inside a profiler scope named "Unit Translation: Vfx Attributes" (line 9590) and
// returns true. The context's enabled flag and frame are std::atomic (MSVC STL load: __iso_volatile_load + compiler
// barrier); plain volatile members give rcx instead of the original's rax for both loads.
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
        if (!sub_00000001412A5A20()->bEnabled.load())
        {
            bActive = false;
            return;
        }

        bActive = true;
        nFrame = sub_00000001412A5A20()->nFrame.load();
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


void sub_0000000140790920();   // 0x0000000140790920

// 0x000000014073E560
bool sub_000000014073E560()
{
    static const ProfilerSite tSite = { "Unit Translation: Vfx Attributes", "UnitTranslationLayer::SimulationTick::<lambda_e706c326f80fcece07dc0775b4e4d796>::()::<lambda_03a76645a08477cf542a282e95abe3e5>::operator ()", "D2Prism\\src\\Translation\\unit_translation.cpp", 9590 };
    ProfilerScope tScope(&tSite);
    sub_0000000140790920();
    return true;
}
