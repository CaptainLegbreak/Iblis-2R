struct D2Object1410D2FB0Strc
{
    void* pFirst;                       // 0x00
    void* pSecond;                      // 0x08
    bool b10;                           // 0x10
    int n14;                            // 0x14

    D2Object1410D2FB0Strc(void* pSecondArg, void* pFirstArg);
};

// 0x00000001410D2FB0
D2Object1410D2FB0Strc::D2Object1410D2FB0Strc(void* pSecondArg, void* pFirstArg)
    : pFirst(pFirstArg), pSecond(pSecondArg), b10(false), n14(0)
{
}
