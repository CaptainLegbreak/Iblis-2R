struct D2Value140ABEA80Strc
{
    D2Value140ABEA80Strc(float tValue);   // 0x0000000140AB1EB0

    char aData[16];                     // 0x00
};

struct D2Object140ABEA80Strc
{
    D2Value140ABEA80Strc Make(float tValue);
};

// 0x0000000140ABEA80
D2Value140ABEA80Strc D2Object140ABEA80Strc::Make(float tValue)
{
    return D2Value140ABEA80Strc(tValue);
}
