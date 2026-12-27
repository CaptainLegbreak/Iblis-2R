// Two handles name the same thing when both are set, share a kind, their ranges overlap and their sources resolve
// to the same object.
struct Resolved_1409E82D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();                         // 0x10
};
struct Source_1409E82D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Resolve(Resolved_1409E82D0** ppOut);   // 0x38
};
struct Range_1409E82D0
{
    unsigned int nFirstA : 4;
    unsigned int nLastA : 4;
    unsigned int nFirstB : 11;
    unsigned int nLastB : 11;
};
struct Handle_1409E82D0
{
    Source_1409E82D0* pSource;                  // 0x00
    int nKind;                                  // 0x08
    Range_1409E82D0 tRange;                     // 0x0C
};

// Whether neither range meets the other. Every bit is combined, as in the original, and no test is skipped.
static __forceinline bool Apart(const Range_1409E82D0& x, const Range_1409E82D0& y)
{
    return (y.nLastB < x.nFirstB) | (y.nFirstB > x.nLastB) | (y.nLastA < x.nFirstA) | (y.nFirstA > x.nLastA);
}

// 0x00000001409E82D0
bool sub_00000001409E82D0(const Handle_1409E82D0* pThis, const Handle_1409E82D0* pOther)
{
    if (!pThis->pSource || !pOther->pSource || pThis->nKind != pOther->nKind)
        return false;
    const bool bApart = Apart(pOther->tRange, pThis->tRange);
    if (bApart)
        return false;
    Resolved_1409E82D0* pMine;
    pThis->pSource->Resolve(&pMine);
    pMine->Release();
    Resolved_1409E82D0* pTheirs;
    pOther->pSource->Resolve(&pTheirs);
    pTheirs->Release();
    return pMine == pTheirs;
}
