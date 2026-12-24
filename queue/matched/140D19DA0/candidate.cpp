struct D2Object140D19DA0Strc
{
    char pad0x00[0x28];
    void* p28;                          // 0x28
};

// 0x0000000140D19DA0
int sub_0000000140D19DA0(D2Object140D19DA0Strc* pObject, void** ppOut)
{
    if (!ppOut)
    {
        return 0x25;
    }

    *ppOut = pObject->p28;
    return 0;
}
