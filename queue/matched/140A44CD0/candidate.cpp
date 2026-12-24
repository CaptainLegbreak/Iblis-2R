struct D2Value140ABEA60Strc
{
    D2Value140ABEA60Strc(float tValue);   // 0x0000000140A381F0

    char aData[16];                     // 0x00
};

struct D2Object140A44CD0Strc
{
    D2Value140ABEA60Strc Make(float tValue);
};

// 0x0000000140A44CD0
D2Value140ABEA60Strc D2Object140A44CD0Strc::Make(float tValue)
{
    return D2Value140ABEA60Strc(tValue);
}
