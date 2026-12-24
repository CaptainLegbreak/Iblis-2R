struct Inner_140EE7A00
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Object_140EE7A00
{
    int nState;                             // 0x00
    void* p08;
    void* p10;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    void* p38;
    void* p40;
    void* p48;
    int n50;                                // 0x50
    void* p58;                              // 0x58
    Inner_140EE7A00* pInner;                // 0x60
    char pad68[2];                          // 0x68
    char nKind;                             // 0x6A
    char pad6B[5];                          // 0x6B
    Inner_140EE7A00 tInner;                 // 0x70

    Object_140EE7A00(const char& nNewKind);
};

// 0x0000000140EE7A00
Object_140EE7A00::Object_140EE7A00(const char& nNewKind)
{
    nState = 0;
    pInner = &tInner;
    pInner->pFirst = nullptr;
    pInner->pSecond = nullptr;
    p08 = nullptr;
    p10 = nullptr;
    p18 = nullptr;
    p20 = nullptr;
    p28 = nullptr;
    p30 = nullptr;
    p38 = nullptr;
    p40 = nullptr;
    p48 = nullptr;
    n50 = 0;
    p58 = nullptr;
    nKind = nNewKind;
    nState = 4;
}
