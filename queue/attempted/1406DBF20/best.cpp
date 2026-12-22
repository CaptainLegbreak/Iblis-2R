// Moves every entry of the array into the new storage (the callable through its move-to), destroys what is left in
// the old entries, then frees the old block when the array owned it.
#include <new>
#include <cstring>
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Callable_1406DBF20
{
    virtual void Destroy(int nFlags);       // 0x00
    virtual void Slot1();
    virtual void MoveTo(void* pDest);       // 0x10
    char aStorage[0x38];
};

struct Optional_1406DBF20
{
    union { Callable_1406DBF20 tValue; char aRaw[0x40]; };   // 0x00
    bool bEngaged;                          // 0x40
    Optional_1406DBF20() { memset(this, 0, 0x48); }
    void Reset()
    {
        if (bEngaged)
            tValue.Destroy(0);
        bEngaged = false;
    }
    ~Optional_1406DBF20() {}
};

struct Entry_1406DBF20
{
    unsigned char nKind;                    // 0x00
    int nValue;                             // 0x04
    Optional_1406DBF20 tHandler;            // 0x08
};

struct Array_1406DBF20
{
    Entry_1406DBF20* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    void MoveTo(Entry_1406DBF20* pDest);
};

// 0x00000001406DBF20
void Array_1406DBF20::MoveTo(Entry_1406DBF20* pDest)
{
    for (Entry_1406DBF20* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
    {
        pDest->nKind = p->nKind;
        pDest->nValue = p->nValue;
        new (&pDest->tHandler) Optional_1406DBF20();
        if (p->tHandler.bEngaged)
        {
            p->tHandler.tValue.MoveTo(&pDest->tHandler);
            p->tHandler.Reset();
            pDest->tHandler.bEngaged = true;
        }
    }
    for (Entry_1406DBF20* p = pData, *pEnd = pData + nSize; p != pEnd; ++p)
        p->tHandler.Reset();
    if (nCapacity >= 0)
    {
        Entry_1406DBF20* pOld = pData;
        sub_00000001406DC3E0()->Free(pOld);
        pData = nullptr;
    }
}
