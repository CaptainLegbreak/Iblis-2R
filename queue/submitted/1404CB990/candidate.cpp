// iblis: std:c++17
#include <new>
struct IAllocator_1404CB990
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct Block_1404CB990
{
    unsigned long long a, b, c, d;
};

struct alignas(16) Value_1404CB990
{
    void* pData;                   // 0x00
    unsigned long long nSize;      // 0x08
    Block_1404CB990 tBlock;        // 0x10

    Value_1404CB990(Value_1404CB990&& tOther)
        : pData(tOther.pData), nSize(tOther.nSize)
    {
        tOther.pData = nullptr;
        tOther.nSize = 0;
        tBlock = tOther.tBlock;
    }
};

struct Entry_1404CB990
{
    void* pKey;                    // 0x00
    Value_1404CB990 tValue;        // 0x10

    Entry_1404CB990(Entry_1404CB990&& tOther)
        : pKey(tOther.pKey), tValue(static_cast<Value_1404CB990&&>(tOther.tValue))
    {
    }
};

struct Array_1404CB990
{
    Entry_1404CB990* pData;        // 0x00
    unsigned long long nCount;     // 0x08
    unsigned long long nCapacity;  // 0x10, top bit: storage not owned

    Array_1404CB990(Array_1404CB990&& tOther);
};

// Move-constructs an array of 64-byte entries: owned storage is taken over, borrowed storage is copied into a new
// allocation entry by entry.
// 0x00000001404CB990
Array_1404CB990::Array_1404CB990(Array_1404CB990&& tOther)
    : pData(nullptr), nCount(0), nCapacity(0)
{
    // non-original: a struct of one member; it decides which register the value is kept in.
    struct Kept_pSource
    {
        Entry_1404CB990* v;
    };
    Kept_pSource tPSource;
    tPSource.v = tOther.pData;
    Entry_1404CB990*& pSource = tPSource.v;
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
    // non-original: a struct of one member; it decides which register the value is kept in.
    struct Kept_pEnd
    {
        Entry_1404CB990* v;
    };
    Kept_pEnd tPEnd;
    tPEnd.v = pSource + tOther.nCount;
    long long nNew = tPEnd.v - pSource;
    Entry_1404CB990* pTarget = (Entry_1404CB990*)reinterpret_cast<IAllocator_1404CB990*>(sub_0000000140B3AC60())->Alloc(nNew * sizeof(Entry_1404CB990), 16);
    pData = pTarget;
    nCapacity = nNew & 0x7FFFFFFFFFFFFFFFull;
    for (; pSource != tPEnd.v; ++pSource, ++pTarget)
        new (pTarget) Entry_1404CB990(static_cast<Entry_1404CB990&&>(*pSource));
    // non-original: an empty loop that leaves no code; it makes the target weigh more in the choice of registers
    if (pTarget)
    {
        for (int nOnce = 1; nOnce; --nOnce)
        {
        }
    }
    nCount = nNew;
}
