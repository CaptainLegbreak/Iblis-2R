struct D2Object140FA70B0Strc
{
    char pad0x00[0x1B8];
    int nMode;                          // 0x1B8
};

// 0x0000000140FA70B0
int sub_0000000140FA70B0(D2Object140FA70B0Strc* pObject)
{
    return (unsigned int)(pObject->nMode - 1) > 4 ? 2 : 0;
}
