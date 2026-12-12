struct D2RecordStrc
{
    D2RecordStrc(void* pFirst, void* pSecond, int nValue);

    void* pA;                               // 0x00
    void* pB;                               // 0x08
    int nC;                                 // 0x10
    void* pFirst;                           // 0x18
    void* pSecond;                          // 0x20
    int nValue;                             // 0x28
};

// 0x000000014101CFA0
D2RecordStrc::D2RecordStrc(void* pFirst, void* pSecond, int nValue)
    : pA(nullptr), pB(nullptr), nC(0), pFirst(pFirst), pSecond(pSecond), nValue(nValue)
{
}
