extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};

struct Array_000000014078BEF0
{
    unsigned int nHeader;   // count, top bit set when the elements are on the heap
    void* pHeap;   // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};

struct Slot_14077D500;
void sub_000000014077D500(Slot_14077D500* pSlots, int nFirst, int nLast);   // 0x000000014077D500
void sub_000000014077BB60(Array_000000014078BEF0* pArray);   // 0x000000014077BB60
// iblis: differs the same small-buffer array, seen through the header view that 0x14078BEF0 also uses

extern const char g_00000001416C41E8[];   // 0x00000001416C41E8
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0

struct Object_140EEB2C0
{
    const void* pVtbl;                      // 0x00
    char aPad08[0x10];
    char aMember18[0x38];                   // 0x18
    Shared_00000001405A5060* pShared;       // 0x50
    Array_000000014078BEF0 tSlots;          // 0x58
};

inline void DestroyArray_140EEB2C0(Array_000000014078BEF0* pThis)
{
    if (pThis->Data())
    {
        unsigned int nCount = pThis->nHeader & 0x7FFFFFFF;
        sub_000000014077D500(static_cast<Slot_14077D500*>(pThis->Data()), 0, nCount);
    }
    sub_000000014077BB60(pThis);
}

// Destructor: empties and frees the slot array, drops the shared reference (destroyed and freed on its last
// reference), then runs the base class's destructor on its member.
// 0x0000000140EEB2C0
void sub_0000000140EEB2C0(Object_140EEB2C0* pThis)
{
    pThis->pVtbl = g_00000001416C41E8;
    DestroyArray_140EEB2C0(&pThis->tSlots);
    Shared_00000001405A5060* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pThis->aMember18);
}
