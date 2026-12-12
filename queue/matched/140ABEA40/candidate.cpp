struct D2Value140ABEA40Strc
{
    D2Value140ABEA40Strc(void* tValue);   // 0x0000000140AB1DF0

    char aData[16];                     // 0x00
};

struct D2Object140ABEA40Strc
{
    D2Value140ABEA40Strc Make(void* tValue);
};

// 0x0000000140ABEA40
D2Value140ABEA40Strc D2Object140ABEA40Strc::Make(void* tValue)
{
    return D2Value140ABEA40Strc(tValue);
}
