struct sub_0000000140C715E0_Info { char pad[0x30]; int nMode; };
struct Object;
void sub_000000014060C1B0(Object* pObject, unsigned char nMode);   // 0x000000014060C1B0

struct sub_0000000140C715E0_Obj
{
    char pad0[0x168];
    sub_0000000140C715E0_Info** ppInfo;
    char pad170[0x3D0 - 0x170];
    Object* pFirst;
    Object* pSecond;
};

// 0x0000000140C715E0
void sub_0000000140C715E0(sub_0000000140C715E0_Obj* pThis)
{
    if (pThis->pFirst && pThis->pSecond && pThis->ppInfo)
    {
        int nMode = (*pThis->ppInfo)->nMode;
        sub_000000014060C1B0(pThis->pFirst, nMode == 0);
        sub_000000014060C1B0(pThis->pSecond, nMode != 0);
    }
}
