struct D2Object140DE3AD0Strc
{
    char pad0x00[0x1F0];
    int n1F0;                           // 0x1F0
};

// 0x0000000140DE3AD0
int sub_0000000140DE3AD0(D2Object140DE3AD0Strc* pObject, int* ppOut)
{
    if (!ppOut)
    {
        return 0x25;
    }

    *ppOut = pObject->n1F0;
    return 0;
}
