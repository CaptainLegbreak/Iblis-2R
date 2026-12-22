// iblis: std:c++17
#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_14051EDB0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    ~Inner_14051EDB0()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

class RefCount_140097000
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    void DecrementWeaks()
    {
        long nCount = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nCount - 1 == 0)
            DeleteThis();
    }

    void DecrementUses()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            DecrementWeaks();
        }
    }
};

struct SharedPtr_140097000
{
    void* pObject;                          // 0x00
    RefCount_140097000* pRep;               // 0x08

    SharedPtr_140097000(SharedPtr_140097000&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    ~SharedPtr_140097000()
    {
        if (pRep)
            pRep->DecrementUses();
    }
};
// The verified tree names the shared pointer's move assignment as this pair's move constructor (same code).
struct OwnedPair_14057DE10
{
    void* pFirst;                               // 0x00
    void* pSecond;                              // 0x08

    OwnedPair_14057DE10(OwnedPair_14057DE10&& tOther);   // 0x0000000140097000
};

struct Entry_140916230
{
    unsigned int nKey;                      // 0x00
    SharedPtr_140097000 tObject;            // 0x08
    float fValue;                           // 0x18
    Inner_14051EDB0 tName;                  // 0x20

    Entry_140916230(Entry_140916230&& tOther)
        : nKey(tOther.nKey), tObject(static_cast<SharedPtr_140097000&&>(tOther.tObject)), fValue(tOther.fValue),
          tName(static_cast<Inner_14051EDB0&&>(tOther.tName))
    {
    }
    Entry_140916230& operator=(Entry_140916230&& tOther)
    {
        nKey = tOther.nKey;
        new (&tObject) OwnedPair_14057DE10(static_cast<OwnedPair_14057DE10&&>(*(OwnedPair_14057DE10*)&tOther.tObject));
        fValue = tOther.fValue;
        ((String_140088E90*)&tName)->MoveFrom(*(String_140088E90*)&tOther.tName);
        return *this;
    }
};

// Sift-down then sift-up of a heap of entries ordered by key (eastl::adjust_heap with the start position as the top).
// 0x0000000140916230
void sub_0000000140916230(Entry_140916230* first, long long position, long long heapSize, Entry_140916230&& value)
{
    const long long topPosition = position;
    long long childPosition = (2 * position) + 2;
    for (; childPosition < heapSize; childPosition = (2 * childPosition) + 2)
    {
        if (first[childPosition].nKey < first[childPosition - 1].nKey)
            --childPosition;
        first[position] = static_cast<Entry_140916230&&>(first[childPosition]);
        position = childPosition;
    }
    if (childPosition == heapSize)
    {
        first[position] = static_cast<Entry_140916230&&>(first[childPosition - 1]);
        position = childPosition - 1;
    }
    for (long long parentPosition = (position - 1) >> 1; (position > topPosition) && (first[parentPosition].nKey < value.nKey); parentPosition = (position - 1) >> 1)
    {
        first[position] = static_cast<Entry_140916230&&>(first[parentPosition]);
        position = parentPosition;
    }
    first[position] = static_cast<Entry_140916230&&>(value);
}
