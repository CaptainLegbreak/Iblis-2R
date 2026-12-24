extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct Counted_141526BF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int n8;
    long volatile nRefs;            // 0x0C
};
struct Entry_141526BF0
{
    void* p0;                       // 0x00
    Counted_141526BF0* pObject;     // 0x08
    char aRest[0x20];
};

extern Entry_141526BF0* g_0000000141D27728;   // 0x0000000141D27728
extern unsigned long long g_0000000141D27730;   // 0x0000000141D27730
extern unsigned long long g_0000000141D27738;   // 0x0000000141D27738

// Tears down a global array: drops each entry's reference (destroying the object on the last one), then frees the
// array's heap storage unless the capacity marks it as fixed.
// 0x0000000141526BF0
void sub_0000000141526BF0()
{
    for (Entry_141526BF0* p = g_0000000141D27728, *pEnd = g_0000000141D27728 + g_0000000141D27730; p != pEnd; ++p)
    {
        Counted_141526BF0* pObject = p->pObject;
        if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
            pObject->Destroy();
    }
    if ((g_0000000141D27738 & 0x8000000000000000ULL) == 0)
    {
        void* pMemory = g_0000000141D27728;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141D27728 = nullptr;
    }
}
