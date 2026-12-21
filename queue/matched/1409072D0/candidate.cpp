extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefBlock_1409072D0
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
struct Ref_1409072D0
{
    void* pObject;                          // 0x00
    RefBlock_1409072D0* pBlock;             // 0x08

    Ref_1409072D0(Ref_1409072D0&& tOther) : pObject(tOther.pObject), pBlock(tOther.pBlock)
    {
        tOther.pBlock = nullptr;
    }
    Ref_1409072D0& operator=(Ref_1409072D0&& tOther)
    {
        RefBlock_1409072D0* pMoved = tOther.pBlock;
        tOther.pBlock = nullptr;
        RefBlock_1409072D0* pOld = pBlock;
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
    ~Ref_1409072D0()
    {
        if (pBlock && _InterlockedExchangeAdd(&pBlock->nRefs, -1) == 1)
            pBlock->Release();
    }
};

struct Entry_1409072D0
{
    Ref_1409072D0 tRef;                     // 0x00
    bool bFlag;                             // 0x10
};

template <class T>
inline void Swap_1409072D0(T& tLeft, T& tRight)
{
    T tTemp(static_cast<T&&>(tLeft));
    tLeft = static_cast<T&&>(tRight);
    tRight = static_cast<T&&>(tTemp);
}

class Table_1409072D0
{
public:
    void SwapEntries(unsigned long long nFirst, unsigned long long nSecond);

    char unk0x00[0x38];
    Entry_1409072D0* pEntries;              // 0x38
};

// Swaps two entries (a counted reference and a flag).
// 0x00000001409072D0
void Table_1409072D0::SwapEntries(unsigned long long nFirst, unsigned long long nSecond)
{
    Swap_1409072D0(pEntries[nFirst], pEntries[nSecond]);
}
