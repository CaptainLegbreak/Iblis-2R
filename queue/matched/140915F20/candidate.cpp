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
struct Entry_140915CF0;
void sub_0000000140915CF0(Entry_140915CF0* pA, Entry_140915CF0* pB);   // 0x0000000140915CF0
inline void Swap(Entry_140916230& tLeft, Entry_140916230& tRight) { sub_0000000140915CF0(reinterpret_cast<Entry_140915CF0*>(&tLeft), reinterpret_cast<Entry_140915CF0*>(&tRight)); }
struct Less
{
    char cUnused;                           // 0x00, passed along and never read

    Less(char c) : cUnused(c) {}
};
void sub_0000000140916230(Entry_140916230* pFirst, long long nHole, long long nCount, Entry_140916230&& tValue, Less tLess);   // 0x0000000140916230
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
            sub_0000000140916230(pFirst, nHole, nCount, static_cast<T&&>(tValue), tLess);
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
        sub_0000000140916230(pFirst, 0, pLast - pFirst, static_cast<T&&>(tValue), tLess);
    }
}

// Sorts with a heap: the whole range is made one, then its largest entry goes to the end each time.
// 0x0000000140915F20
void sub_0000000140915F20(Entry_140916230* pFirst, Entry_140916230* pLast, Less tLess)
{
    MakeHeap(pFirst, pLast, tLess);
}
