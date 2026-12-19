extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Counted_1415B5370
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int n8;
    long volatile nRefs;            // 0x0C
};
struct Entry_1415B5370
{
    void* p0;                       // 0x00
    Counted_1415B5370* pObject;     // 0x08
    char aRest[0x20];
};

extern Entry_1415B5370* g_0000000141E169A8;   // 0x0000000141E169A8
extern unsigned long long g_0000000141E169B0;   // 0x0000000141E169B0
extern unsigned long long g_0000000141E169B8;   // 0x0000000141E169B8

// Tears down a global array: drops each entry's reference (destroying the object on the last one), then frees the
// array's heap storage unless the capacity marks it as fixed.
// 0x00000001415B5370
void sub_00000001415B5370()
{
    for (Entry_1415B5370* p = g_0000000141E169A8, *pEnd = g_0000000141E169A8 + g_0000000141E169B0; p != pEnd; ++p)
    {
        Counted_1415B5370* pObject = p->pObject;
        if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
            pObject->Destroy();
    }
    if ((g_0000000141E169B8 & 0x8000000000000000ULL) == 0)
    {
        void* pMemory = g_0000000141E169A8;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_0000000141E169A8 = nullptr;
    }
}
