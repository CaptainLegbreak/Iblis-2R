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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1404B0A80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    ~Inner_1404B0A80()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

class RefCount_1400869B0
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

struct SharedPtr_1400869B0
{
    void* pObject;                          // 0x00
    RefCount_1400869B0* pRep;               // 0x08

    SharedPtr_1400869B0(SharedPtr_1400869B0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    ~SharedPtr_1400869B0()
    {
        if (pRep)
            pRep->DecrementUses();
    }
};
// The verified tree names the shared pointer's move assignment as this pair's move constructor (same code).
struct OwnedPair_14050F400
{
    void* pFirst;                               // 0x00
    void* pSecond;                              // 0x08

    OwnedPair_14050F400(OwnedPair_14050F400&& tOther);   // 0x00000001400869B0
};

struct Entry_1408A4C10
{
    unsigned int nKey;                      // 0x00
    SharedPtr_1400869B0 tObject;            // 0x08
    float fValue;                           // 0x18
    Inner_1404B0A80 tName;                  // 0x20

    Entry_1408A4C10(Entry_1408A4C10&& tOther)
        : nKey(tOther.nKey), tObject(static_cast<SharedPtr_1400869B0&&>(tOther.tObject)), fValue(tOther.fValue),
          tName(static_cast<Inner_1404B0A80&&>(tOther.tName))
    {
    }
    Entry_1408A4C10& operator=(Entry_1408A4C10&& tOther)
    {
        nKey = tOther.nKey;
        new (&tObject) OwnedPair_14050F400(static_cast<OwnedPair_14050F400&&>(*(OwnedPair_14050F400*)&tOther.tObject));
        fValue = tOther.fValue;
        ((String_14007A040*)&tName)->MoveFrom(*(String_14007A040*)&tOther.tName);
        return *this;
    }
};

// Sift-down then sift-up of a heap of entries ordered by key (eastl::adjust_heap with the start position as the top).
// 0x00000001408A4C10
void sub_00000001408A4C10(Entry_1408A4C10* first, long long position, long long heapSize, Entry_1408A4C10&& value)
{
    const long long topPosition = position;
    long long childPosition = (2 * position) + 2;
    for (; childPosition < heapSize; childPosition = (2 * childPosition) + 2)
    {
        if (first[childPosition].nKey < first[childPosition - 1].nKey)
            --childPosition;
        first[position] = static_cast<Entry_1408A4C10&&>(first[childPosition]);
        position = childPosition;
    }
    if (childPosition == heapSize)
    {
        first[position] = static_cast<Entry_1408A4C10&&>(first[childPosition - 1]);
        position = childPosition - 1;
    }
    for (long long parentPosition = (position - 1) >> 1; (position > topPosition) && (first[parentPosition].nKey < value.nKey); parentPosition = (position - 1) >> 1)
    {
        first[position] = static_cast<Entry_1408A4C10&&>(first[parentPosition]);
        position = parentPosition;
    }
    first[position] = static_cast<Entry_1408A4C10&&>(value);
}
