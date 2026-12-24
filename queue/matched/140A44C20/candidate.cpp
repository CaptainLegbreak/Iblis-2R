struct D2Value140ABE9B0Strc
{
    D2Value140ABE9B0Strc(int tValue);   // 0x0000000140A37F40

    char aData[16];                     // 0x00
};

struct D2Object140A44C20Strc
{
    D2Value140ABE9B0Strc Make(int tValue);
};

// 0x0000000140A44C20
D2Value140ABE9B0Strc D2Object140A44C20Strc::Make(int tValue)
{
    return D2Value140ABE9B0Strc(tValue);
}
