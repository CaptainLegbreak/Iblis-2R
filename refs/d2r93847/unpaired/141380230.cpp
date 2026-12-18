// 0x0000000141380230  D2BackendServices\src\D2SchedulerService.cpp
// D2R-only (backend services): D2BackendServices::D2SchedulerService::Process (named by its profiler site, D2SchedulerService.cpp): runs
// 0x1413BB9B0 on the service at +0x50D230 of the block 0x14139DC70 returns (as 0x14137FA30). Profiler scope as in
// 0x14073E560.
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

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D230];
    char tMember50D230;                                  // +0x50D230
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413BB9B0(void* pMember);   // 0x00000001413BB9B0

namespace D2BackendServices
{
class D2SchedulerService
{
public:
    static void Process();
};
}

// 0x0000000141380230
void D2BackendServices::D2SchedulerService::Process()
{
    static const ProfilerSite tSite = { "void __cdecl D2BackendServices::D2SchedulerService::Process(void)", "D2BackendServices::D2SchedulerService::Process", "D2BackendServices\\src\\D2SchedulerService.cpp", 21 };
    ProfilerScope tScope(&tSite);

    sub_00000001413BB9B0(&sub_000000014139DC70()->tMember50D230);
}
