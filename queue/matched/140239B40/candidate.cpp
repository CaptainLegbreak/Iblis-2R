struct D2Object140239B40Strc
{
    char pad0x00[0x128];
    unsigned int dwFlags;               // 0x128
};

// 0x0000000140239B40
int sub_0000000140239B40(D2Object140239B40Strc* pObject)
{
    if (!pObject)
    {
        return 0;
    }
    return (pObject->dwFlags >> 27) & 1;
}
