// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void* (*AllocFn1401B05F0)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl1401B05F0 { void* pSlot0; AllocFn1401B05F0 pfnAlloc; };

// A 0x70-byte element; copied by its own constructor.
struct Elem_1401B05F0
{
    char aData[0x70];

    Elem_1401B05F0(const Elem_1401B05F0& tOther);   // 0x00000001408F88A0
};

// An array: 63-bit capacity, top bit set while the storage is not the array's own.
struct Array_1401B05F0
{
    Elem_1401B05F0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void MoveFrom(Array_1401B05F0&& tOther);

    void Assign(const Elem_1401B05F0* pFrom, const Elem_1401B05F0* pEnd)
    {
        long long nCount = pEnd - pFrom;
        if ((unsigned long long)nCount > nCapacity || !bNotOwned)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            AllocFn1401B05F0 pfnAlloc = (*(AllocatorVtbl1401B05F0**)pAllocator)->pfnAlloc;
            pData = (Elem_1401B05F0*)pfnAlloc(pAllocator, nCount * sizeof(Elem_1401B05F0), 0x10);
            nCapacity = nCount;
        }
        Elem_1401B05F0* pTo = pData;
        for (; pFrom != pEnd; ++pFrom, ++pTo)
            new (pTo) Elem_1401B05F0(*pFrom);
        nSize = nCount;
    }
};

// Move-constructs in place: takes the other array's own storage, or copies its elements when the storage is not its own.
// 0x00000001401B05F0
void Array_1401B05F0::MoveFrom(Array_1401B05F0&& tOther)
{
    if (!tOther.bNotOwned)
    {
        pData = tOther.pData;
        bNotOwned = 0;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.pData = nullptr;
        tOther.nSize = 0;
        tOther.nCapacity = 0;
    }
    else
    {
        nSize = 0;
        Assign(tOther.pData, tOther.pData + tOther.nSize);
    }
}
