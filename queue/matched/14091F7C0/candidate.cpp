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

void sub_00000001408F7D90(void* pMember);   // 0x00000001408F7D90
// iblis: differs it takes the object to release (rcx is set for the call here)
void sub_000000014094F860(void* pMember);   // 0x000000014094F860
// iblis: differs it takes the object to release (rcx is set for the call here)

template <void (*Release)(void*)>
struct UniquePtr_14091F7C0
{
    void* pObject;                          // 0x00

    UniquePtr_14091F7C0(UniquePtr_14091F7C0&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
    ~UniquePtr_14091F7C0()
    {
        if (pObject)
            Release(pObject);
    }
};

struct Entry_14091F7C0
{
    UniquePtr_14091F7C0<sub_000000014094F860> t00;  // 0x00
    int n08;                                // 0x08
    UniquePtr_14091F7C0<sub_00000001408F7D90> t10;  // 0x10
    int n18;                                // 0x18

    Entry_14091F7C0(Entry_14091F7C0&&) = default;
};

struct Vector_000000014091F7C0
{
    Entry_14091F7C0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x000000014091F7C0
void Vector_000000014091F7C0::Reserve(unsigned long long nRequired)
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
        Entry_14091F7C0* pNew = (Entry_14091F7C0*)pfnAllocate(pAllocator, nNew * sizeof(Entry_14091F7C0), 16);
        Entry_14091F7C0* pOut = pNew;
        Entry_14091F7C0* pEnd = pData + nSize;
        for (Entry_14091F7C0* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Entry_14091F7C0(static_cast<Entry_14091F7C0&&>(*p));
        pEnd = pData + nSize;
        for (Entry_14091F7C0* p = pData; p != pEnd; ++p)
            p->~Entry_14091F7C0();
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
