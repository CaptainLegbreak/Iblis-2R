struct D2Object140B36F00Strc
{
    char pad0x00[0x30];
    unsigned char nType;                // 0x30
    char pad0x31[0xA8 - 0x31];
    int nA8;                            // 0xA8
};

// 0x0000000140B36F00
int sub_0000000140B36F00(D2Object140B36F00Strc* pObject)
{
    if (pObject->nType == 0 || pObject->nType == 14)
    {
        return pObject->nA8;
    }

    return 0;
}
