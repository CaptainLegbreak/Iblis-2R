extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct WeakPtr_140597540
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    ~WeakPtr_140597540()
    {
        RefCount_0000000140847080* pRef = pRefCount;
        if (pRef && _InterlockedExchangeAdd(&pRef->nWeaks, -1) == 1)
            pRef->DeleteThis();
    }
};

struct Element_140597540
{
    unsigned char aUnknown00[0x48];
    WeakPtr_140597540 tFirst;               // 0x48
    unsigned char aUnknown58[0x40];
    WeakPtr_140597540 tSecond;              // 0x98
    unsigned char aUnknownA8[0x18];
};

// Destroys a range of elements, dropping the two weak references each one holds.
// 0x0000000140597540
void sub_0000000140597540(Element_140597540* pFirst, Element_140597540* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_140597540();
}
