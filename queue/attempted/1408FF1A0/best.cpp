// Creates the singleton held in g_0000000142091B00 on first use: allocates and zeroes it through the
// default allocator, initializes its lock, its two member arrays and its two named strings.

#include <cstring>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct IAllocator_1408FF1A0;
struct IAllocatorVtbl_1408FF1A0
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_1408FF1A0* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_1408FF1A0
{
    IAllocatorVtbl_1408FF1A0* pVtbl;
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator_1408FF1A0* g_0000000141F2E780;   // 0x0000000141F2E780

struct Obj14009A980
{
    void* p0;
    void* p8;
    void* p10;
};
Obj14009A980* sub_000000014009A980(Obj14009A980* pThis);   // 0x000000014009A980

struct Rec { void* p0; unsigned char kind; void* p10; void* p18; void* p20; int n28; void* p30; void* p38; void* p40; };
Rec* sub_00000001408FF870(Rec* r);   // 0x00000001408FF870

#pragma pack(push, 4)
struct Entry_1408FF1A0
{
    unsigned short wFlags;                      // 0x00
    unsigned long long aValues[3];              // 0x04
    int nPad1C;                                 // 0x1c
    unsigned long long aCounts[5];              // 0x20
    char* pText;                                // 0x48
    unsigned long long nLength;                 // 0x50
    unsigned long long nCapacity : 63;          // 0x58
    unsigned long long bNotOwned : 1;
    char szBuffer[0x60];                        // 0x60
};
#pragma pack(pop)

struct Singleton_1408FF1A0
{
    _RTL_SRWLOCK tLock;                         // 0x000
    Obj14009A980 aLists[3];                     // 0x008
    Rec aRecs[3];                               // 0x050
    unsigned long long aValues[3];              // 0x128
    Entry_1408FF1A0 aEntries[2];                // 0x140
    float fScale;                               // 0x2c0
    unsigned short wState;                      // 0x2c4
    unsigned char bState;                       // 0x2c6

    Singleton_1408FF1A0();
};

extern Singleton_1408FF1A0* g_0000000142091B00;   // 0x0000000142091B00

inline IAllocator_1408FF1A0* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator_1408FF1A0*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

inline void InitEntry(Entry_1408FF1A0* pEntry)
{
    pEntry->wFlags = 0;
    pEntry->aValues[0] = 0;
    pEntry->aValues[1] = 0;
    pEntry->aValues[2] = 0;
    for (int i = 0; i < 5; ++i)
        pEntry->aCounts[i] = 0;
    pEntry->pText = pEntry->szBuffer;
    pEntry->nLength = 0;
    pEntry->szBuffer[0] = 0;
    pEntry->nCapacity = 0x5f;
    pEntry->bNotOwned = 1;
}

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

inline Singleton_1408FF1A0::Singleton_1408FF1A0()
{
    memset(this, 0, sizeof(Singleton_1408FF1A0));
    InitializeSRWLock(&tLock);
    for (int i = 0; i < 3; ++i)
        sub_000000014009A980(&aLists[i]);
    for (int i = 0; i < 3; ++i)
        sub_00000001408FF870(&aRecs[i]);
    aValues[0] = 0;
    aValues[1] = 0;
    aValues[2] = 0;
    InitEntry(&aEntries[0]);
    InitEntry(&aEntries[1]);
    fScale = 0.5f;
    wState = 0;
    bState = 0;
}

// 0x00000001408FF1A0
Singleton_1408FF1A0** sub_00000001408FF1A0()
{
    IAllocator_1408FF1A0* pAllocator = GetAllocator();
    void* pMemory = pAllocator->pVtbl->Alloc(pAllocator, sizeof(Singleton_1408FF1A0), 0x10);
    g_0000000142091B00 = new (pMemory) Singleton_1408FF1A0;
    return &g_0000000142091B00;
}
