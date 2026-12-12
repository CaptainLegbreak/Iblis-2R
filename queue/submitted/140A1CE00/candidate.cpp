struct Unk140A1CE00
{
    bool b00;                               // 0x00
    bool b01;                               // 0x01
    int n04;                                // 0x04
    void* p08;                              // 0x08
    unsigned __int64 nGrowth;               // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    float fScale;                           // 0x28

    Unk140A1CE00();
};

// 0x0000000140A1CE00
Unk140A1CE00::Unk140A1CE00()
{
    b00 = false;
    b01 = false;
    n04 = 0;
    p08 = nullptr;
    p20 = nullptr;
    p18 = nullptr;
    nGrowth = 8;
    fScale = 1.0f;
}
