// Two handles name the same thing when both are set, share a kind, their ranges overlap and their sources resolve
// to the same object.
struct Resolved_140A5AFC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();                         // 0x10
};
struct Source_140A5AFC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Resolve(Resolved_140A5AFC0** ppOut);   // 0x38
};
struct Handle_140A5AFC0
{
    Source_140A5AFC0* pSource;                  // 0x00
    int nKind;                                  // 0x08
    unsigned int nFirstA : 4;                   // 0x0C
    unsigned int nLastA : 4;
    unsigned int nFirstB : 11;
    unsigned int nLastB : 11;
};

// 0x0000000140A5AFC0
bool sub_0000000140A5AFC0(const Handle_140A5AFC0* pThis, const Handle_140A5AFC0* pOther)
{
    if (!pThis->pSource || !pOther->pSource || pThis->nKind != pOther->nKind)
        return false;
    bool bApart = (pOther->nLastB < pThis->nFirstB) | (pOther->nFirstB > pThis->nLastB)
        | (pOther->nLastA < pThis->nFirstA) | (pOther->nFirstA > pThis->nLastA);
    if (bApart)
        return false;
    Resolved_140A5AFC0* pMine;
    pThis->pSource->Resolve(&pMine);
    pMine->Release();
    Resolved_140A5AFC0* pTheirs;
    pOther->pSource->Resolve(&pTheirs);
    pTheirs->Release();
    return pMine == pTheirs;
}
