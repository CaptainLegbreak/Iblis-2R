
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template<class T> __forceinline T LoadB(const T& r) { _ReadWriteBarrier(); const T n = r; _ReadWriteBarrier(); return n; }
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14057DAC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Quad_14057DAC0
{
    int a[4];
};

struct Entry_14057DAC0
{
    void* p00;                              // 0x00
    void* pObject;                          // 0x08
    RefCount_14057DAC0* pRep;               // 0x10, weak reference
    double f18;                             // 0x18
    int n20;                                // 0x20
    Quad_14057DAC0 t24;                     // 0x24

    Entry_14057DAC0& operator=(Entry_14057DAC0&& tOther);
};

// Move assignment: takes the other entry's weak reference (dropping this entry's old one) and copies the rest.
// 0x000000014057DAC0
Entry_14057DAC0& Entry_14057DAC0::operator=(Entry_14057DAC0&& tOther)
{
    p00 = tOther.p00;
    RefCount_14057DAC0* pNewRep = tOther.pRep;
    void* pNewObject = tOther.pObject;
    tOther.pRep = 0;
    pObject = pNewObject;
    RefCount_14057DAC0* pOld = pRep;
    pRep = pNewRep;
    if (pOld && _InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
        pOld->DeleteThis();
    f18 = LoadB(tOther.f18);
    n20 = tOther.n20;
    t24 = tOther.t24;
    return *this;
}
