struct Type_1403AE7F0
{
    short nType;                    // 0x00
};

struct Inner_1403AE7F0
{
    Type_1403AE7F0* pType;          // 0x00
    char aPad08[0x3C];
    int nId;                        // 0x44
};

struct Holder_1403AE7F0
{
    char aPad00[0x18];
    Inner_1403AE7F0* pInner;        // 0x18
};

struct Arg2_1403AE7F0
{
    int nFlag;                      // 0x00
    char aPad04[0xFC];
    Holder_1403AE7F0* pHolder;      // 0x100
};

int sub_00000001403AE3C0(void* pArg1, Arg2_1403AE7F0* pArg2, Inner_1403AE7F0* pInner, int nId);   // 0x00000001403AE3C0
int sub_00000001403AE8A0(Arg2_1403AE7F0* pArg2, int nValue);   // 0x00000001403AE8A0
int sub_0000000140295CA0(unsigned char nByte, int nArg3, int nArg4);   // 0x0000000140295CA0

// 0x00000001403AE7F0
int sub_00000001403AE7F0(void* pArg1, Arg2_1403AE7F0* pArg2, int nArg3, int nArg4)
{
    if (pArg2 == nullptr || pArg2->nFlag != 0)
        return 1;
    if (pArg2->pHolder != nullptr)
    {
        Inner_1403AE7F0* pInner = pArg2->pHolder->pInner;
        if (pInner != nullptr)
        {
            if (pInner->pType->nType == nArg3)
            {
                int nId = pInner->nId;
                if (nId != -1)
                    return sub_00000001403AE3C0(pArg1, pArg2, pInner, nId);
            }
        }
    }
    int nResult = sub_0000000140295CA0(((unsigned char*)pArg1)[0x106], nArg3, nArg4);
    if (nResult <= 0)
        return 0;
    return sub_00000001403AE8A0(pArg2, nResult);
}
