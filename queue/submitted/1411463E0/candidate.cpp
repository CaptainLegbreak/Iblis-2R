// Source by chat 2r-cl07 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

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
    ~Ref_1411463E0()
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
    ~RefB_1411463E0()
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
};

// Two references, a name and a value.
struct Record_1411463E0
{
    Ref_1411463E0 tFirst;                   // 0x00
    String_1411463E0 tName;                 // 0x10
    RefB_1411463E0 tSecond;                 // 0x38
    int nValue;                             // 0x48

    Record_1411463E0(Ref_1411463E0 tFirstIn, int nValueIn, const StringView_1411463E0& tNameIn, RefB_1411463E0 tSecondIn);
};

// 0x00000001411463E0
Record_1411463E0::Record_1411463E0(Ref_1411463E0 tFirstIn, int nValueIn, const StringView_1411463E0& tNameIn, RefB_1411463E0 tSecondIn)
    : tFirst(tFirstIn), tName(tNameIn), tSecond(tSecondIn), nValue(nValueIn)
{
}
