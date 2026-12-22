extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14057E0B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C

    void DecWeak()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
};

// A weak reference; moving it takes the other's reference count and clears only that.
struct WeakRef_14057E0B0
{
    void* pObject;                          // 0x00
    RefCount_14057E0B0* pRep;               // 0x08

    WeakRef_14057E0B0(WeakRef_14057E0B0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pRep = nullptr;
    }
    WeakRef_14057E0B0& operator=(WeakRef_14057E0B0&& tOther)
    {
        RefCount_14057E0B0* pNewRep = tOther.pRep;
        void* pNewObject = tOther.pObject;
        tOther.pRep = nullptr;
        pObject = pNewObject;
        RefCount_14057E0B0* pOldRep = pRep;
        pRep = pNewRep;
        if (pOldRep)
            pOldRep->DecWeak();
        return *this;
    }
};

struct Pair2_14057E0B0
{
    float fA;
    float fB;
};

struct Quad_14057E0B0
{
    float fA;
    float fB;
    float fC;
    float fD;
};

struct Entry_14057E0B0
{
    int n00;                                // 0x00
    Pair2_14057E0B0 t04;                    // 0x04
    int n0C;                                // 0x0C
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    unsigned char b20;                      // 0x20
    unsigned char b21;                      // 0x21
    unsigned char b22;                      // 0x22
    unsigned char b23;                      // 0x23
    Quad_14057E0B0 t24;                     // 0x24
    int n34;                                // 0x34
    Pair2_14057E0B0 t38;                    // 0x38
    int n40;                                // 0x40
    char pad44[4];
    WeakRef_14057E0B0 tWeak;                // 0x48
    int n58;                                // 0x58

    Entry_14057E0B0(Entry_14057E0B0&& tOther)
        : n00(tOther.n00), t04(tOther.t04), n0C(tOther.n0C), p10(tOther.p10), p18(tOther.p18), b20(tOther.b20),
          b21(tOther.b21), b22(tOther.b22), b23(tOther.b23), t24(tOther.t24), n34(tOther.n34), t38(tOther.t38),
          n40(tOther.n40), tWeak(static_cast<WeakRef_14057E0B0&&>(tOther.tWeak)), n58(tOther.n58)
    {
    }
    ~Entry_14057E0B0()
    {
        if (tWeak.pRep)
            tWeak.pRep->DecWeak();
    }
    Entry_14057E0B0& operator=(Entry_14057E0B0&& tOther);   // 0x000000014057E0B0
};

struct List_14057A990
{
    char pad00[0x38];
    Entry_14057E0B0* pEntries;              // 0x38

    void sub_000000014057A990(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two entries.
// 0x000000014057A990
void List_14057A990::sub_000000014057A990(unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_14057E0B0& tA = pEntries[nFirst];
    Entry_14057E0B0& tB = pEntries[nSecond];
    Entry_14057E0B0 tTemp(static_cast<Entry_14057E0B0&&>(tA));
    tA = static_cast<Entry_14057E0B0&&>(tB);
    tB = static_cast<Entry_14057E0B0&&>(tTemp);
}
