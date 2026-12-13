struct Path_1401CD760
{
    unsigned int nFlags;                    // 0x00
    int nValue04;                           // 0x04
    int nValue08;                           // 0x08
    int nValue0C;                           // 0x0C
};

struct Data_1401CD760
{
    char unk0x00[0x448];
    Path_1401CD760* pPath;                  // 0x448
};

struct Unit_1401CD760
{
    char unk0x00[0x78];
    Data_1401CD760* pData;                  // 0x78
};

char* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pTarget, Unit_1401CD760* const* pValue);   // 0x00000001400780C0
// iblis: differs pushes the unit pointer (passed by address) onto the list at +0x368

// 0x00000001401CD760
void sub_00000001401CD760(Unit_1401CD760* pUnit)
{
    if (pUnit)
    {
        if (pUnit->pData && pUnit->pData->pPath)
            pUnit->pData->pPath->nFlags &= ~0x10u;
        if (pUnit->pData && pUnit->pData->pPath)
        {
            Path_1401CD760* pPath = pUnit->pData->pPath;
            pPath->nValue04 = 0;
            pPath->nValue08 = 0;
            pPath->nValue0C = 0;
        }
    }
    sub_00000001400780C0(sub_000000014028B4C0() + 0x368, &pUnit);
}
