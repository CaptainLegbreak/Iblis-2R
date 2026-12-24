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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)
#include <new>
#include <utility>

void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct RefCount_1410C1DA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

inline bool IncrementIfNonZero_1410C1DA0(RefCount_1410C1DA0* pRep)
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
struct Ref_1410C1DA0
{
    void* pObject;                          // 0x00
    RefCount_1410C1DA0* pRep;               // 0x08

    Ref_1410C1DA0(const Ref_1410C1DA0& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (pRep && !IncrementIfNonZero_1410C1DA0(pRep))
            pObject = nullptr;
    }
    Ref_1410C1DA0(Ref_1410C1DA0&& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    ~Ref_1410C1DA0()
    {
        RefCount_1410C1DA0* p = pRep;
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
struct RefB_1410C1DA0
{
    void* pObject;                          // 0x00
    RefCount_1410C1DA0* pRep;               // 0x08

    RefB_1410C1DA0(const RefB_1410C1DA0& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (pRep && !IncrementIfNonZero_1410C1DA0(pRep))
            pObject = nullptr;
    }
    RefB_1410C1DA0(RefB_1410C1DA0&& tOther)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    ~RefB_1410C1DA0()
    {
        RefCount_1410C1DA0* p = pRep;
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

struct StringView_1410C1DA0
{
    const char* pText;
    unsigned long long nLength;
};

// A string with 16 bytes of inline storage.
struct String_1410C1DA0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];                     // 0x18

    explicit String_1410C1DA0(const StringView_1410C1DA0& tView) { sub_000000014005CDB0(this, tView.pText, tView.nLength); }
    String_1410C1DA0(String_1410C1DA0&& tOther);
    ~String_1410C1DA0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// Two references, a name and a value.
struct Record_1410C1DA0
{
    Ref_1410C1DA0 tFirst;                   // 0x00
    String_1410C1DA0 tName;                 // 0x10
    RefB_1410C1DA0 tSecond;                 // 0x38
    int nValue;                             // 0x48

    Record_1410C1DA0(Ref_1410C1DA0 tFirstIn, int nValueIn, const StringView_1410C1DA0& tNameIn, RefB_1410C1DA0 tSecondIn);   // 0x00000001410C1DA0
    Record_1410C1DA0(Record_1410C1DA0&& tOther)
        : tFirst(std::move(tOther.tFirst)), tName(std::move(tOther.tName)), tSecond(std::move(tOther.tSecond)), nValue(tOther.nValue)
    {
    }
};


// the move constructor of String_1410C1DA0 is the verified 0x14005D040
struct String_000000014005D040
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
    char aBuffer[16];
    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};
inline String_1410C1DA0::String_1410C1DA0(String_1410C1DA0&& tOther)
{
    new (this) String_000000014005D040(std::move(reinterpret_cast<String_000000014005D040&>(tOther)));
}

struct Element_00000001410C39C0 { char aData[0x50]; };
struct Deque_00000001410C39C0;
Element_00000001410C39C0* sub_00000001410C39C0(Deque_00000001410C39C0* pThis);   // 0x00000001410C39C0
struct Deque_00000001410C39C0
{
    Element_00000001410C39C0** ppMap;
    unsigned long long nMapSize, nOffset, nSize;
    void PushBack(Record_1410C1DA0&& tRecord)
    {
        new (sub_00000001410C39C0(this)) Record_1410C1DA0(std::move(tRecord));
    }
};

struct Source_1410C2930
{
    char pad00[0x68];
    int nValue;                             // 0x68
    char pad6C[0x14];
    RefB_1410C1DA0 tSecond;                 // 0x80
};

struct Owner_1410C2930
{
    char pad00[0x30];
    Ref_1410C1DA0 tFirst;                   // 0x30
    Deque_00000001410C39C0 tDeque;          // 0x40
};

inline void PushBack_1410C2930(Deque_00000001410C39C0* pDeque, Record_1410C1DA0&& tRecord)
{
    new (sub_00000001410C39C0(pDeque)) Record_1410C1DA0(std::move(tRecord));
}

// 0x00000001410C2930
void sub_00000001410C2930(Owner_1410C2930* pThis, Source_1410C2930* pSource, const StringView_1410C1DA0& tName)
{
    Deque_00000001410C39C0& tQueue = pThis->tDeque;
    int const& nValue = pSource->nValue;
    tQueue.PushBack(Record_1410C1DA0(pThis->tFirst, nValue, tName, pSource->tSecond));
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
}
