extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(CRITICAL_SECTION* lpCriticalSection, unsigned long dwSpinCount);
extern void* g_00000001417B0E60[];   // 0x00000001417B0E60

#pragma pack(push, 4)
struct Lock_140F69F50
{
    CRITICAL_SECTION tSection; // 0x00
    int nDepth;                // 0x28
};
#pragma pack(pop)

struct Pool_140F69F50
{
    const void* pVtbl;    // 0x00
    int nCapacity;        // 0x08
    int nCount;           // 0x0C
    void* p10;            // 0x10
    void* p18;            // 0x18
    int n20;              // 0x20
    void* p28;            // 0x28
    void* p30;            // 0x30
    void* p38;            // 0x38
    void* p40;            // 0x40
    Lock_140F69F50 tLock; // 0x48
    int n74;              // 0x74
};

inline void Finish_140F69F50(Pool_140F69F50* pPool)
{
    pPool->n74 = 0;
    if (pPool->nCapacity == 0)
        pPool->nCapacity = 0x400;
}

// Constructor (the destructor is 0x140F69FC0): everything cleared, the lock made with a spin count of 32, and a
// capacity of 0 taken as 1024.
// 0x0000000140F69F50
Pool_140F69F50* sub_0000000140F69F50(Pool_140F69F50* pPool, int nCapacity)
{
    pPool->nCapacity = nCapacity;
    pPool->nCount = 0;
    pPool->pVtbl = (const char*)g_00000001417B0E60;
    pPool->p10 = nullptr;
    pPool->p18 = nullptr;
    pPool->n20 = 0;
    pPool->p28 = nullptr;
    pPool->p30 = nullptr;
    pPool->p38 = nullptr;
    pPool->p40 = nullptr;
    InitializeCriticalSectionAndSpinCount(&pPool->tLock.tSection, 0x20);
    pPool->tLock.nDepth = 0;
    _ReadWriteBarrier();   // non-original: keeps the stores around it apart
    if (pPool->nCapacity == 0)
        pPool->nCapacity = 0x400;
    pPool->n74 = 0;
    return pPool;
}
