struct Variant_140F6BE30
{
    int nType;                 // 0x00
    void* p08;
    void* p10;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    void* p38;
    void* p40;
    void* p48;
    int n50;
    void* p58;
    void* pStorage;            // 0x60
    int nValue68;              // 0x68
    int nPad6C;
    int nValue70;              // 0x70
    int nPad74;
    unsigned long long aInline[2];   // 0x78

    Variant_140F6BE30(const int* pValue);
};

// 0x0000000140F6BE30
Variant_140F6BE30::Variant_140F6BE30(const int* pValue)
{
    nType = 0;
    unsigned long long* pInline = aInline;
    pStorage = pInline;
    pInline[0] = 0;
    pInline[1] = 0;
    p48 = nullptr;
    n50 = 0;
    p58 = nullptr;
    nValue70 = *pValue;
    p08 = nullptr;
    p10 = nullptr;
    p18 = nullptr;
    p20 = nullptr;
    p28 = nullptr;
    p30 = nullptr;
    p38 = nullptr;
    p40 = nullptr;
    nType = 4;
}
