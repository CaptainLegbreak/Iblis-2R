struct D2Object140280AE0Strc
{
    char pad0x00[0x128];
    unsigned int dwFlags;               // 0x128
};

// 0x0000000140280AE0
int sub_0000000140280AE0(D2Object140280AE0Strc* pObject)
{
    if (!pObject)
    {
        return 0;
    }
    return (pObject->dwFlags >> 27) & 1;
}
