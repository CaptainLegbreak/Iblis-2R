#include <atomic>
#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct UniquePtr_140845970
{
    void* pObject;                          // 0x00

    UniquePtr_140845970(UniquePtr_140845970&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
};

struct SharedPointer_140843CC0
{
    UniquePtr_140845970 tPointer;                   // 0x00

    SharedPointer_140843CC0(SharedPointer_140843CC0&&) = default;
};
void sub_0000000140843CC0(SharedPointer_140843CC0* pFirst, SharedPointer_140843CC0* pLast);   // 0x0000000140843CC0

struct Vector_0000000140845970
{
    SharedPointer_140843CC0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x0000000140845970
void Vector_0000000140845970::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        SharedPointer_140843CC0* pNew = (SharedPointer_140843CC0*)pfnAllocate(pAllocator, nNew * sizeof(SharedPointer_140843CC0), 16);
        SharedPointer_140843CC0* pOut = pNew;
        SharedPointer_140843CC0* pEnd = pData + nSize;
        for (SharedPointer_140843CC0* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) SharedPointer_140843CC0(static_cast<SharedPointer_140843CC0&&>(*p));
        sub_0000000140843CC0(pData, pData + nSize);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
