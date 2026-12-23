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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct UniquePtr_1408B6DF0
{
    void* pObject;                          // 0x00

    UniquePtr_1408B6DF0(UniquePtr_1408B6DF0&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
};

struct SharedPointer_1408B50C0
{
    UniquePtr_1408B6DF0 tPointer;                   // 0x00

    SharedPointer_1408B50C0(SharedPointer_1408B50C0&&) = default;
};
void sub_00000001408B50C0(SharedPointer_1408B50C0* pFirst, SharedPointer_1408B50C0* pLast);   // 0x00000001408B50C0

struct Vector_00000001408B6DF0
{
    SharedPointer_1408B50C0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x00000001408B6DF0
void Vector_00000001408B6DF0::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        SharedPointer_1408B50C0* pNew = (SharedPointer_1408B50C0*)pfnAllocate(pAllocator, nNew * sizeof(SharedPointer_1408B50C0), 16);
        SharedPointer_1408B50C0* pOut = pNew;
        SharedPointer_1408B50C0* pEnd = pData + nSize;
        for (SharedPointer_1408B50C0* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) SharedPointer_1408B50C0(static_cast<SharedPointer_1408B50C0&&>(*p));
        sub_00000001408B50C0(pData, pData + nSize);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
