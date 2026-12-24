struct D2Object14104ECE0Strc
{
    void* pFirst;                       // 0x00
    void* pSecond;                      // 0x08
    bool b10;                           // 0x10
    int n14;                            // 0x14

    D2Object14104ECE0Strc(void* pSecondArg, void* pFirstArg);
};

// 0x000000014104ECE0
D2Object14104ECE0Strc::D2Object14104ECE0Strc(void* pSecondArg, void* pFirstArg)
    : pFirst(pFirstArg), pSecond(pSecondArg), b10(false), n14(0)
{
}
