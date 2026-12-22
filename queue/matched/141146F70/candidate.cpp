// iblis: std:c++17
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)
#include <new>
#include <utility>

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct RefCount_1411463E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

inline bool IncrementIfNonZero_1411463E0(RefCount_1411463E0* pRep)
{
    long nCount = pRep->nUses;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

// A counted reference that a copy keeps only while the object is still alive.
struct Ref_1411463E0
{
    void* pObject;                          // 0x00
    RefCount_1411463E0* pRep;               // 0x08

    Ref_1411463E0(const Ref_1411463E0& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (pRep && !IncrementIfNonZero_1411463E0(pRep))
            pObject = nullptr;
    }
    Ref_1411463E0(Ref_1411463E0&& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    ~Ref_1411463E0()
    {
        RefCount_1411463E0* p = pRep;
        if (p)
        {
            if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
            {
                p->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&p->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    p->DeleteThis();
            }
        }
    }
};

// The same reference as the second member's type spells its release (`n - 1 == 0` on the weak count).
struct RefB_1411463E0
{
    void* pObject;                          // 0x00
    RefCount_1411463E0* pRep;               // 0x08

    RefB_1411463E0(const RefB_1411463E0& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (pRep && !IncrementIfNonZero_1411463E0(pRep))
            pObject = nullptr;
    }
    RefB_1411463E0(RefB_1411463E0&& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    ~RefB_1411463E0()
    {
        RefCount_1411463E0* p = pRep;
        if (p)
        {
            if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
            {
                p->Destroy();
                if (_InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
                    p->DeleteThis();
            }
        }
    }
};

struct StringView_1411463E0
{
    const char* pText;
    unsigned long long nLength;
};

// A string with 16 bytes of inline storage.
struct String_1411463E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];                     // 0x18

    explicit String_1411463E0(const StringView_1411463E0& tView) { sub_000000014005CDA0(this, tView.pText, tView.nLength); }
    String_1411463E0(String_1411463E0&& tOther);
    ~String_1411463E0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// Two references, a name and a value.
struct Record_1411463E0
{
    Ref_1411463E0 tFirst;                   // 0x00
    String_1411463E0 tName;                 // 0x10
    RefB_1411463E0 tSecond;                 // 0x38
    int nValue;                             // 0x48

    Record_1411463E0(Ref_1411463E0 tFirstIn, int nValueIn, const StringView_1411463E0& tNameIn, RefB_1411463E0 tSecondIn);   // 0x00000001411463E0
    Record_1411463E0(Record_1411463E0&& tOther)
        : tFirst(std::move(tOther.tFirst)), tName(std::move(tOther.tName)), tSecond(std::move(tOther.tSecond)), nValue(tOther.nValue)
    {
    }
};


// the move constructor of String_1411463E0 is the verified 0x14005D060
struct String_000000014005D060
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
    char aBuffer[16];
    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};
inline String_1411463E0::String_1411463E0(String_1411463E0&& tOther)
{
    new (this) String_000000014005D060(std::move(reinterpret_cast<String_000000014005D060&>(tOther)));
}

struct Element_0000000141148000 { char aData[0x50]; };
struct Deque_0000000141148000;
Element_0000000141148000* sub_0000000141148000(Deque_0000000141148000* pThis);   // 0x0000000141148000
struct Deque_0000000141148000
{
    Element_0000000141148000** ppMap;
    unsigned long long nMapSize, nOffset, nSize;
    void PushBack(Record_1411463E0&& tRecord)
    {
        new (sub_0000000141148000(this)) Record_1411463E0(std::move(tRecord));
    }
};

struct Source_141146F70
{
    char pad00[0x68];
    int nValue;                             // 0x68
    char pad6C[0x14];
    RefB_1411463E0 tSecond;                 // 0x80
};

struct Owner_141146F70
{
    char pad00[0x30];
    Ref_1411463E0 tFirst;                   // 0x30
    Deque_0000000141148000 tDeque;          // 0x40
};

inline void PushBack_141146F70(Deque_0000000141148000* pDeque, Record_1411463E0&& tRecord)
{
    new (sub_0000000141148000(pDeque)) Record_1411463E0(std::move(tRecord));
}

// 0x0000000141146F70
void sub_0000000141146F70(Owner_141146F70* pThis, Source_141146F70* pSource, const StringView_1411463E0& tName)
{
    Deque_0000000141148000& tQueue = pThis->tDeque;
    int const& nValue = pSource->nValue;
    tQueue.PushBack(Record_1411463E0(pThis->tFirst, nValue, tName, pSource->tSecond));
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
}
