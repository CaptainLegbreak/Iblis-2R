// 0x000000014009E7F0  D2Client\src\Unit\CUnit.cpp
// D2Client (CUnit.cpp line 1493): UnitsSinglePlayerSyncToServerState (named by its profiler site): syncs every
// unit of the client's player and monster hash tables (128 buckets each, chained through +0x158) to its server-side
// state (0x1400988B0) in single player. Profiler scope as in 0x14073E560.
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

struct D2UnitStrc
{
    char _unk0x000[0x158];
    D2UnitStrc* pListNext;                           // +0x158
};

typedef D2UnitStrc* D2UnitHashTable[128];

extern D2UnitHashTable g_0000000142A23910[2];   // 0x0000000142A23910

void sub_00000001400988B0(D2UnitStrc* pUnit);   // 0x00000001400988B0

void UnitsSinglePlayerSyncToServerState();

// 0x000000014009E7F0
void UnitsSinglePlayerSyncToServerState()
{
    static const ProfilerSite tSite = { "void __cdecl UnitsSinglePlayerSyncToServerState(void)", "UnitsSinglePlayerSyncToServerState", "D2Client\\src\\Unit\\CUnit.cpp", 1493 };
    ProfilerScope tScope(&tSite);

    for (int i = 0; i < 128; ++i)
    {
        D2UnitStrc* pUnit = g_0000000142A23910[0][i];
        while (pUnit)
        {
            D2UnitStrc* pNext = pUnit->pListNext;
            sub_00000001400988B0(pUnit);
            pUnit = pNext;
        }
    }

    for (int i = 0; i < 128; ++i)
    {
        D2UnitStrc* pUnit = g_0000000142A23910[1][i];
        while (pUnit)
        {
            D2UnitStrc* pNext = pUnit->pListNext;
            sub_00000001400988B0(pUnit);
            pUnit = pNext;
        }
    }
}
