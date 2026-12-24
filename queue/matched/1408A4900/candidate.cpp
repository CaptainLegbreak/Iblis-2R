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
struct Entry_1408A46D0;
void sub_00000001408A46D0(Entry_1408A46D0* pA, Entry_1408A46D0* pB);   // 0x00000001408A46D0
inline void Swap(Entry_1408A4C10& tLeft, Entry_1408A4C10& tRight) { sub_00000001408A46D0(reinterpret_cast<Entry_1408A46D0*>(&tLeft), reinterpret_cast<Entry_1408A46D0*>(&tRight)); }
struct Less
{
    char cUnused;                           // 0x00, passed along and never read

    Less(char c) : cUnused(c) {}
};
void sub_00000001408A4C10(Entry_1408A4C10* pFirst, long long nHole, long long nCount, Entry_1408A4C10&& tValue, Less tLess);   // 0x00000001408A4C10
// iblis: differs the same function under this sort's names for its entry and its comparison
template<class T, class L> __forceinline void MakeHeap(T* pFirst, T* pLast, L tLess)
{
    const long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        long long nHole = (nCount >> 1) - 1;
        for (;;)
        {
            T tValue(static_cast<T&&>(pFirst[nHole]));
            sub_00000001408A4C10(pFirst, nHole, nCount, static_cast<T&&>(tValue), tLess);
            if (nHole == 0)
                break;
            --nHole;
        }
    }
}
template<class T, class L> __forceinline void SortHeap(T* pFirst, T* pLast, L tLess)
{
    while (pLast - pFirst > 1)
    {
        --pLast;
        T tValue(static_cast<T&&>(*pLast));
        *pLast = static_cast<T&&>(*pFirst);
        sub_00000001408A4C10(pFirst, 0, pLast - pFirst, static_cast<T&&>(tValue), tLess);
    }
}

// Sorts with a heap: the whole range is made one, then its largest entry goes to the end each time.
// 0x00000001408A4900
void sub_00000001408A4900(Entry_1408A4C10* pFirst, Entry_1408A4C10* pLast, Less tLess)
{
    MakeHeap(pFirst, pLast, tLess);
}
