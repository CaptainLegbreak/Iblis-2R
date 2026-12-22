#include <string.h>
[[nodiscard]] inline void* __cdecl operator new[](size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Allocator_140D2E700
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern const char g_000000014179F920[];   // 0x000000014179F920
void* sub_000000014066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

struct Slot_1401895E0
{
    char aData[0x28];

    Slot_1401895E0();   // 0x000000014005EF60
};

// A string with a 256-byte local buffer: the top bit of the capacity marks the local buffer.
struct LocalString_140D509C0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aBuffer[0x100];                // 0x18
};

// The head of an intrusive tree: empty, both links point at itself.
struct TreeHead_140D509C0
{
    void* pRoot;                        // 0x00
    TreeHead_140D509C0* pFirst;         // 0x08
    TreeHead_140D509C0* pLast;          // 0x10
    bool b18;                           // 0x18
    void* p20;                          // 0x20
};

struct Object_140D509C0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    void* p180;                             // 0x180
    void* p188;                             // 0x188
    void* p190;                             // 0x190
    void* p198;                             // 0x198
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
    Slot_1401895E0 aFirstSlots[3];          // 0x1B0
    void* p228;                             // 0x228
    void* p230;                             // 0x230
    void* a238[3];                          // 0x238
    Slot_1401895E0 aSecondSlots[5];         // 0x250
    int n318;                               // 0x318
    char unk0x31C[0x320 - 0x31C];
    void* a320[2];                          // 0x320
    short n330;                             // 0x330
    char unk0x332[0x340 - 0x332];
    void* p340;                             // 0x340
    void* p348;                             // 0x348
    LocalString_140D509C0 tName;            // 0x350
    void* p468;                             // 0x468
    TreeHead_140D509C0 tTree;               // 0x470
    void* p498;                             // 0x498
};

inline Object_140D509C0* Construct_140D509C0(Object_140D509C0* pThis, void* pFirst, void* pSecond)
{
    sub_000000014066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_000000014179F920;
    pThis->p168 = 0;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->p180 = 0;
    pThis->p188 = 0;
    pThis->p190 = 0;
    pThis->p198 = 0;
    pThis->p1A0 = 0;
    pThis->p1A8 = 0;
    new (pThis->aFirstSlots) Slot_1401895E0[3];
    pThis->p228 = 0;
    pThis->p230 = 0;
    memset(pThis->a238, 0, sizeof(pThis->a238));
    new (pThis->aSecondSlots) Slot_1401895E0[5];
    pThis->n318 = 0;
    memset(pThis->a320, 0, sizeof(pThis->a320));
    pThis->n330 = 0;
    pThis->p340 = 0;
    pThis->p348 = 0;
    pThis->tName.nSize = 0;
    pThis->tName.pData = pThis->tName.aBuffer;
    pThis->tName.aBuffer[0] = 0;
    pThis->tName.nCapacity = 0x80000000000000FF;
    TreeHead_140D509C0* pTree = &pThis->tTree;
    pTree->pRoot = 0;
    pTree->pFirst = pTree;
    pTree->pLast = pTree;
    pTree->b18 = false;
    pTree->p20 = 0;
    pThis->p468 = 0;
    pThis->p498 = 0;
    return pThis;
}

// Allocates the 0x4A0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140D509C0
Object_140D509C0* sub_0000000140D509C0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140D2E700*>(g_0000000141A87F18)->Alloc(0x4A0, 4);
    return pMemory ? Construct_140D509C0((Object_140D509C0*)pMemory, pFirst, pSecond) : 0;
}
