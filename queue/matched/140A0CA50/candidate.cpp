struct Info_140A0CA50
{
    int nKind;                              // 0x00
    char unk0x04[4];
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    void* pThird;                           // 0x18
};

struct Object_140A0CA50
{
    char unk0x000[0x3D0];
    Info_140A0CA50* pInfo;                  // 0x3D0
};

// Copies the fields of the info block at 0x3D0 to each non-null output. Without a block the outputs are cleared,
// except the third, which is left as it is. Always returns 0.
// 0x0000000140A0CA50
int sub_0000000140A0CA50(Object_140A0CA50* pThis, int* pKind, void** ppFirst, void** ppSecond, void** ppThird)
{
    if (pThis->pInfo)
    {
        if (pKind)
            *pKind = pThis->pInfo->nKind;
        if (ppFirst)
            *ppFirst = pThis->pInfo->pFirst;
        if (ppSecond)
            *ppSecond = pThis->pInfo->pSecond;
        if (ppThird)
            *ppThird = pThis->pInfo->pThird;
    }
    else
    {
        if (pKind)
            *pKind = 0;
        if (ppFirst)
            *ppFirst = 0;
        if (ppThird)
            *ppThird = 0;
    }
    return 0;
}
