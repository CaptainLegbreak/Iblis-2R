struct D2Object140FA70D0Strc
{
    char pad0x00[0x1B8];
    int nMode;                          // 0x1B8
};

// 0x0000000140FA70D0
int sub_0000000140FA70D0(D2Object140FA70D0Strc* pObject)
{
    return (unsigned int)(pObject->nMode - 1) > 3 ? 2 : 0;
}
