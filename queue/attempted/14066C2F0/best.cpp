// Moves every entry of the array into the new storage (the callable through its move-to), destroys what is left in
// the old entries, then frees the old block when the array owned it.
#include <new>
#include <cstring>
struct IAllocator_1404CEF10
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1404CEF10* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Callable_14066C2F0
{
    virtual void Destroy(int nFlags);       // 0x00
    virtual void Slot1();
    virtual void MoveTo(void* pDest);       // 0x10
    char aStorage[0x38];
};

struct Optional_14066C2F0
{
    union { Callable_14066C2F0 tValue; char aRaw[0x40]; };   // 0x00
    bool bEngaged;                          // 0x40
    Optional_14066C2F0() { memset(this, 0, 0x48); }
    void Reset()
    {
        if (bEngaged)
            tValue.Destroy(0);
        bEngaged = false;
    }
    ~Optional_14066C2F0() {}
};

struct Entry_14066C2F0
{
    unsigned char nKind;                    // 0x00
    int nValue;                             // 0x04
    Optional_14066C2F0 tHandler;            // 0x08
};

struct Array_14066C2F0
{
    Entry_14066C2F0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    void MoveTo(Entry_14066C2F0* pDest);
};

// 0x000000014066C2F0
void Array_14066C2F0::MoveTo(Entry_14066C2F0* pDest)
{
    for (Entry_14066C2F0* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
    {
        pDest->nKind = p->nKind;
        pDest->nValue = p->nValue;
        new (&pDest->tHandler) Optional_14066C2F0();
        if (p->tHandler.bEngaged)
        {
            p->tHandler.tValue.MoveTo(&pDest->tHandler);
            p->tHandler.Reset();
            pDest->tHandler.bEngaged = true;
        }
    }
    for (Entry_14066C2F0* p = pData, *pEnd = pData + nSize; p != pEnd; ++p)
        p->tHandler.Reset();
    if (nCapacity >= 0)
    {
        Entry_14066C2F0* pOld = pData;
        sub_000000014066C7B0()->Free(pOld);
        pData = nullptr;
    }
}
