extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefBlock_140895CB0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();

    long volatile nUses;                    // 0x08
    long volatile nRefs;                    // 0x0C
};

// A counted reference that can be moved from.
struct Ref_140895CB0
{
    void* pObject;                          // 0x00
    RefBlock_140895CB0* pBlock;             // 0x08

    Ref_140895CB0(Ref_140895CB0&& tOther) : pObject(tOther.pObject), pBlock(tOther.pBlock)
    {
        tOther.pBlock = nullptr;
    }
    Ref_140895CB0& operator=(Ref_140895CB0&& tOther)
    {
        RefBlock_140895CB0* pMoved = tOther.pBlock;
        tOther.pBlock = nullptr;
        RefBlock_140895CB0* pOld = pBlock;
        pObject = tOther.pObject;
        pBlock = pMoved;
        if (pOld)
        {
            long nRefs = _InterlockedExchangeAdd(&pOld->nRefs, -1);
            if (nRefs - 1 == 0)
                pOld->Release();
        }
        return *this;
    }
    ~Ref_140895CB0()
    {
        if (pBlock && _InterlockedExchangeAdd(&pBlock->nRefs, -1) == 1)
            pBlock->Release();
    }
};

struct Entry_140895CB0
{
    Ref_140895CB0 tRef;                     // 0x00
    bool bFlag;                             // 0x10
};

template <class T>
inline void Swap_140895CB0(T& tLeft, T& tRight)
{
    T tTemp(static_cast<T&&>(tLeft));
    tLeft = static_cast<T&&>(tRight);
    tRight = static_cast<T&&>(tTemp);
}

class Table_140895CB0
{
public:
    void SwapEntries(unsigned long long nFirst, unsigned long long nSecond);

    char unk0x00[0x38];
    Entry_140895CB0* pEntries;              // 0x38
};

// Swaps two entries (a counted reference and a flag).
// 0x0000000140895CB0
void Table_140895CB0::SwapEntries(unsigned long long nFirst, unsigned long long nSecond)
{
    Swap_140895CB0(pEntries[nFirst], pEntries[nSecond]);
}
