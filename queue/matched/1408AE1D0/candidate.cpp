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

void sub_00000001408869A0(void* pMember);   // 0x00000001408869A0
// iblis: differs it takes the object to release (rcx is set for the call here)
void sub_00000001408DDF30(void* pMember);   // 0x00000001408DDF30
// iblis: differs it takes the object to release (rcx is set for the call here)

template <void (*Release)(void*)>
struct UniquePtr_1408AE1D0
{
    void* pObject;                          // 0x00

    UniquePtr_1408AE1D0(UniquePtr_1408AE1D0&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
    ~UniquePtr_1408AE1D0()
    {
        if (pObject)
            Release(pObject);
    }
};

struct Entry_1408AE1D0
{
    UniquePtr_1408AE1D0<sub_00000001408DDF30> t00;  // 0x00
    int n08;                                // 0x08
    UniquePtr_1408AE1D0<sub_00000001408869A0> t10;  // 0x10
    int n18;                                // 0x18

    Entry_1408AE1D0(Entry_1408AE1D0&&) = default;
};

struct Vector_00000001408AE1D0
{
    Entry_1408AE1D0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x00000001408AE1D0
void Vector_00000001408AE1D0::Reserve(unsigned long long nRequired)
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
        Entry_1408AE1D0* pNew = (Entry_1408AE1D0*)pfnAllocate(pAllocator, nNew * sizeof(Entry_1408AE1D0), 16);
        Entry_1408AE1D0* pOut = pNew;
        Entry_1408AE1D0* pEnd = pData + nSize;
        for (Entry_1408AE1D0* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Entry_1408AE1D0(static_cast<Entry_1408AE1D0&&>(*p));
        pEnd = pData + nSize;
        for (Entry_1408AE1D0* p = pData; p != pEnd; ++p)
            p->~Entry_1408AE1D0();
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
