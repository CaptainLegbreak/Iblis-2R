struct D2Inner140A79840Strc
{
    char pad0x00[0x14];
    int n14;                            // 0x14
};

struct D2Object140A79840Strc
{
    char pad0x00[0x168];
    D2Inner140A79840Strc** ppInner;     // 0x168
};

// 0x0000000140A79840
int sub_0000000140A79840(D2Object140A79840Strc* pObject)
{
    if (pObject->ppInner)
    {
        return (*pObject->ppInner)->n14;
    }
    return 0;
}
