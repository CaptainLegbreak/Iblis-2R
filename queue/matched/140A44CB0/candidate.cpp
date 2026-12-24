struct D2Value140ABEA40Strc
{
    D2Value140ABEA40Strc(void* tValue);   // 0x0000000140A38000

    char aData[16];                     // 0x00
};

struct D2Object140A44CB0Strc
{
    D2Value140ABEA40Strc Make(void* tValue);
};

// 0x0000000140A44CB0
D2Value140ABEA40Strc D2Object140A44CB0Strc::Make(void* tValue)
{
    return D2Value140ABEA40Strc(tValue);
}
