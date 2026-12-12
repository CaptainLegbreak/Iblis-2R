struct D2Inner140AF35D0Strc
{
    char pad0x00[0x14];
    int n14;                            // 0x14
};

struct D2Object140AF35D0Strc
{
    char pad0x00[0x168];
    D2Inner140AF35D0Strc** ppInner;     // 0x168
};

// 0x0000000140AF35D0
int sub_0000000140AF35D0(D2Object140AF35D0Strc* pObject)
{
    if (pObject->ppInner)
    {
        return (*pObject->ppInner)->n14;
    }
    return 0;
}
