struct D2Object140D5F800Strc
{
    char pad0x00[0x1F0];
    int n1F0;                           // 0x1F0
};

// 0x0000000140D5F800
int sub_0000000140D5F800(D2Object140D5F800Strc* pObject, int* ppOut)
{
    if (!ppOut)
    {
        return 0x25;
    }

    *ppOut = pObject->n1F0;
    return 0;
}
