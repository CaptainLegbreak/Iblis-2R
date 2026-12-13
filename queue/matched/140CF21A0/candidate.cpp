struct sub_0000000140CF21A0_Info { char pad[0x30]; int nMode; };
struct Object;
void sub_000000014067BB50(Object* pObject, unsigned char nMode);   // 0x000000014067BB50

struct sub_0000000140CF21A0_Obj
{
    char pad0[0x168];
    sub_0000000140CF21A0_Info** ppInfo;
    char pad170[0x3D0 - 0x170];
    Object* pFirst;
    Object* pSecond;
};

// 0x0000000140CF21A0
void sub_0000000140CF21A0(sub_0000000140CF21A0_Obj* pThis)
{
    if (pThis->pFirst && pThis->pSecond && pThis->ppInfo)
    {
        int nMode = (*pThis->ppInfo)->nMode;
        sub_000000014067BB50(pThis->pFirst, nMode == 0);
        sub_000000014067BB50(pThis->pSecond, nMode != 0);
    }
}
