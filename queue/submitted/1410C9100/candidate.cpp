struct D2RecordStrc
{
    D2RecordStrc();

    void* pA;                               // 0x00
    void* pB;                               // 0x08
    void* pC;                               // 0x10
    void* pD;                               // 0x18
    void* pE;                               // 0x20
    void* pF;                               // 0x28
    int nG;                                 // 0x30
};

// 0x00000001410C9100
D2RecordStrc::D2RecordStrc()
    : pA(nullptr), pB(nullptr), pC(nullptr), pD(nullptr), pE(nullptr), pF(nullptr), nG(0)
{
}
