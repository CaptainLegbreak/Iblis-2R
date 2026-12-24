struct sub_0000000140A9E920_Src { virtual void A(); virtual void B(); virtual void C(); virtual int Get(); };
struct sub_0000000140A9E920_Obj { char pad[0xC]; int nValue; char pad2[0x18-0x10]; sub_0000000140A9E920_Src* pSrc; };

// 0x0000000140A9E920
int sub_0000000140A9E920(sub_0000000140A9E920_Obj* pThis, int nDefault)
{
    if (pThis->nValue == 0)
        return pThis->nValue = pThis->pSrc->Get();
    return nDefault;
}
