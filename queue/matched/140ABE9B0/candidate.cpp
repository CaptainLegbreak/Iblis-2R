struct D2Value140ABE9B0Strc
{
    D2Value140ABE9B0Strc(int tValue);   // 0x0000000140AB1D30

    char aData[16];                     // 0x00
};

struct D2Object140ABE9B0Strc
{
    D2Value140ABE9B0Strc Make(int tValue);
};

// 0x0000000140ABE9B0
D2Value140ABE9B0Strc D2Object140ABE9B0Strc::Make(int tValue)
{
    return D2Value140ABE9B0Strc(tValue);
}
