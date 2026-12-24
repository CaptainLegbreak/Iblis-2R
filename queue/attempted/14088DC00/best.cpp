// Creates the singleton held in g_0000000141FA24F0 on first use: allocates and zeroes it through the
// default allocator, initializes its lock, its two member arrays and its two named strings.

#include <cstring>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

struct IAllocator_14088DC00;
struct IAllocatorVtbl_14088DC00
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_14088DC00* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_14088DC00
{
    IAllocatorVtbl_14088DC00* pVtbl;
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator_14088DC00* g_0000000141E3F510;   // 0x0000000141E3F510

struct Obj14008A280
{
    void* p0;
    void* p8;
    void* p10;
};
Obj14008A280* sub_000000014008A280(Obj14008A280* pThis);   // 0x000000014008A280

struct Rec { void* p0; unsigned char kind; void* p10; void* p18; void* p20; int n28; void* p30; void* p38; void* p40; };
Rec* sub_000000014088E2D0(Rec* r);   // 0x000000014088E2D0

#pragma pack(push, 4)
struct Entry_14088DC00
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

struct Singleton_14088DC00
{
    _RTL_SRWLOCK tLock;                         // 0x000
    Obj14008A280 aLists[3];                     // 0x008
    Rec aRecs[3];                               // 0x050
    unsigned long long aValues[3];              // 0x128
    Entry_14088DC00 aEntries[2];                // 0x140
    float fScale;                               // 0x2c0
    unsigned short wState;                      // 0x2c4
    unsigned char bState;                       // 0x2c6

    Singleton_14088DC00();
};

extern Singleton_14088DC00* g_0000000141FA24F0;   // 0x0000000141FA24F0

inline IAllocator_14088DC00* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator_14088DC00*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

inline void InitEntry(Entry_14088DC00* pEntry)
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

inline Singleton_14088DC00::Singleton_14088DC00()
{
    memset(this, 0, sizeof(Singleton_14088DC00));
    InitializeSRWLock(&tLock);
    for (int i = 0; i < 3; ++i)
        sub_000000014008A280(&aLists[i]);
    for (int i = 0; i < 3; ++i)
        sub_000000014088E2D0(&aRecs[i]);
    aValues[0] = 0;
    aValues[1] = 0;
    aValues[2] = 0;
    InitEntry(&aEntries[0]);
    InitEntry(&aEntries[1]);
    fScale = 0.5f;
    wState = 0;
    bState = 0;
}

// 0x000000014088DC00
Singleton_14088DC00** sub_000000014088DC00()
{
    IAllocator_14088DC00* pAllocator = GetAllocator();
    void* pMemory = pAllocator->pVtbl->Alloc(pAllocator, sizeof(Singleton_14088DC00), 0x10);
    g_0000000141FA24F0 = new (pMemory) Singleton_14088DC00;
    return &g_0000000141FA24F0;
}
