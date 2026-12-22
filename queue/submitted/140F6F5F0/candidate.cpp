extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};

struct Array_00000001407FD010
{
    unsigned int nHeader;   // count, top bit set when the elements are on the heap
    void* pHeap;   // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};

struct Slot_1407EE620;
void sub_00000001407EE620(Slot_1407EE620* pSlots, int nFirst, int nLast);   // 0x00000001407EE620
void sub_00000001407ECC80(Array_00000001407FD010* pArray);   // 0x00000001407ECC80
// iblis: differs the same small-buffer array, seen through the header view that 0x1407FD010 also uses

extern const char g_00000001417B17B8[];   // 0x00000001417B17B8
extern const char g_00000001417560E8[];   // 0x00000001417560E8
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0

struct Object_140F6F5F0
{
    const void* pVtbl;                      // 0x00
    char aPad08[0x10];
    char aMember18[0x38];                   // 0x18
    Shared_0000000140614050* pShared;       // 0x50
    Array_00000001407FD010 tSlots;          // 0x58
};

inline void DestroyArray_140F6F5F0(Array_00000001407FD010* pThis)
{
    if (pThis->Data())
    {
        unsigned int nCount = pThis->nHeader & 0x7FFFFFFF;
        sub_00000001407EE620(static_cast<Slot_1407EE620*>(pThis->Data()), 0, nCount);
    }
    sub_00000001407ECC80(pThis);
}

// Destructor: empties and frees the slot array, drops the shared reference (destroyed and freed on its last
// reference), then runs the base class's destructor on its member.
// 0x0000000140F6F5F0
void sub_0000000140F6F5F0(Object_140F6F5F0* pThis)
{
    pThis->pVtbl = g_00000001417B17B8;
    DestroyArray_140F6F5F0(&pThis->tSlots);
    Shared_0000000140614050* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->aMember18);
}
