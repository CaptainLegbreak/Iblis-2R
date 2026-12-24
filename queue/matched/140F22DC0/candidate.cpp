struct D2Object140F22DC0Strc
{
    char pad0x00[0x1B8];
    int nMode;                          // 0x1B8
};

// 0x0000000140F22DC0
int sub_0000000140F22DC0(D2Object140F22DC0Strc* pObject)
{
    return (unsigned int)(pObject->nMode - 3) > 2 ? 2 : 0;
}
