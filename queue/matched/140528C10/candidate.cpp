extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct WeakPtr_140528C10
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    ~WeakPtr_140528C10()
    {
        RefCount_00000001407D5F40* pRef = pRefCount;
        if (pRef && _InterlockedExchangeAdd(&pRef->nWeaks, -1) == 1)
            pRef->DeleteThis();
    }
};

struct Element_140528C10
{
    unsigned char aUnknown00[0x48];
    WeakPtr_140528C10 tFirst;               // 0x48
    unsigned char aUnknown58[0x40];
    WeakPtr_140528C10 tSecond;              // 0x98
    unsigned char aUnknownA8[0x18];
};

// Destroys a range of elements, dropping the two weak references each one holds.
// 0x0000000140528C10
void sub_0000000140528C10(Element_140528C10* pFirst, Element_140528C10* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_140528C10();
}
