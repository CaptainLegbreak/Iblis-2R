#include <new>
struct IAllocator_14053A230
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Block_14053A230
{
    unsigned long long a, b, c, d;
};

struct alignas(16) Value_14053A230
{
    void* pData;                   // 0x00
    unsigned long long nSize;      // 0x08
    Block_14053A230 tBlock;        // 0x10

    Value_14053A230(Value_14053A230&& tOther)
        : pData(tOther.pData), nSize(tOther.nSize)
    {
        tOther.pData = nullptr;
        tOther.nSize = 0;
        tBlock = tOther.tBlock;
    }
};

struct Entry_14053A230
{
    void* pKey;                    // 0x00
    Value_14053A230 tValue;        // 0x10

    Entry_14053A230(Entry_14053A230&& tOther)
        : pKey(tOther.pKey), tValue(static_cast<Value_14053A230&&>(tOther.tValue))
    {
    }
};

struct Array_14053A230
{
    Entry_14053A230* pData;        // 0x00
    unsigned long long nCount;     // 0x08
    unsigned long long nCapacity;  // 0x10, top bit: storage not owned

    Array_14053A230(Array_14053A230&& tOther);
};

// Move-constructs an array of 64-byte entries: owned storage is taken over, borrowed storage is copied into a new
// allocation entry by entry.
// 0x000000014053A230
Array_14053A230::Array_14053A230(Array_14053A230&& tOther)
    : pData(nullptr), nCount(0), nCapacity(0)
{
    Entry_14053A230* pSource = tOther.pData;
    if ((long long)tOther.nCapacity >= 0)
    {
        pData = pSource;
        nCount = tOther.nCount;
        nCapacity = tOther.nCapacity & 0x7FFFFFFFFFFFFFFFull;
        tOther.nCapacity &= 0x8000000000000000ull;
        tOther.pData = nullptr;
        tOther.nCount = 0;
        return;
    }
    Entry_14053A230* pEnd = pSource + tOther.nCount;
    long long nNew = pEnd - pSource;
    Entry_14053A230* pTarget = (Entry_14053A230*)reinterpret_cast<IAllocator_14053A230*>(sub_0000000140BB4BD0())->Alloc(nNew * sizeof(Entry_14053A230), 16);
    pData = pTarget;
    nCapacity = nNew & 0x7FFFFFFFFFFFFFFFull;
    for (; pSource != pEnd; ++pSource, ++pTarget)
        new (pTarget) Entry_14053A230(static_cast<Entry_14053A230&&>(*pSource));
    nCount = nNew;
}
