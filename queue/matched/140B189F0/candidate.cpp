struct sub_0000000140B189F0_Source
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual int GetCount();
};

struct sub_0000000140B189F0_Lookup;

struct sub_0000000140B189F0_LookupVtbl
{
    void* pUnk00;
    void* pUnk08;
    void* pUnk10;
    int (*Get)(sub_0000000140B189F0_Lookup* pThis, int nIndex);
};

struct sub_0000000140B189F0_Lookup
{
    const sub_0000000140B189F0_LookupVtbl* pVtbl;
};

struct sub_0000000140B189F0_Object
{
    char pad0x00[0x0C];
    int nValue;                                 // 0x0C
    int nRequest;                               // 0x10
    char pad0x14[0x0C];
    sub_0000000140B189F0_Lookup* pLookup;       // 0x20
    sub_0000000140B189F0_Source* pSource;       // 0x28
};

// 0x0000000140B189F0
int sub_0000000140B189F0(sub_0000000140B189F0_Object* pThis, int nRequest)
{
    if (pThis->nValue == 0)
    {
        pThis->nRequest = nRequest;
        int nCount = pThis->pSource->GetCount();
        auto pfnGet = pThis->pLookup->pVtbl->Get;
        pThis->nValue = pfnGet(pThis->pLookup, nCount - 1);
        return pThis->nValue;
    }
    return nRequest;
}
