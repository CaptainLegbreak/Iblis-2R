// Binds the source: when the source reports itself ready the binding is cleared, otherwise
// the three value pairs are pointed at their own storage and reset.
struct Source_14139CF00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool IsReady();
};

struct Binding_14139CF00
{
    void* pVtbl;                  // 0x00
    long long nA;                 // 0x08
    long long nB;                 // 0x10
    long long* pA;                // 0x18
    long long* pB;                // 0x20
    long long nC;                 // 0x28
    long long nD;                 // 0x30
    long long* pC;                // 0x38
    long long* pD;                // 0x40
    int nE;                       // 0x48
    int nF;                       // 0x4C
    int* pE;                      // 0x50
    int* pF;                      // 0x58
    char unk0x60[0x08];
    Source_14139CF00* pSource;    // 0x68
};

// 0x000000014139CF00
void sub_000000014139CF00(Binding_14139CF00* pThis, Source_14139CF00* pSource)
{
    if (pSource->IsReady())
    {
        pThis->pSource = 0;
        return;
    }
    pThis->pSource = pSource;
    pThis->pA = &pThis->nA;
    pThis->pB = &pThis->nB;
    pThis->pC = &pThis->nC;
    pThis->pD = &pThis->nD;
    pThis->pE = &pThis->nE;
    pThis->pF = &pThis->nF;
    *pThis->pB = 0;
    *pThis->pD = 0;
    *pThis->pF = 0;
    *pThis->pA = 0;
    *pThis->pC = 0;
    *pThis->pE = 0;
}
