struct sub_0000000140A9E990_Src { virtual void A(); virtual void B(); virtual void C(); virtual int Get(); };
struct sub_0000000140A9E990_Obj { char pad[0xC]; int nValue; char pad2[0x20-0x10]; sub_0000000140A9E990_Src* pSrc; };

// 0x0000000140A9E990
int sub_0000000140A9E990(sub_0000000140A9E990_Obj* pThis, int nDefault)
{
    if (pThis->nValue == 0)
        return pThis->nValue = pThis->pSrc->Get();
    return nDefault;
}
