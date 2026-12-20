struct Settings_140970560
{
    float f00;                 // 0x00
    float f04;                 // 0x04
    float f08;                 // 0x08
    float f0C;                 // 0x0C
    float f10;                 // 0x10
    float f14;                 // 0x14
    float f18;                 // 0x18
    float f1C;                 // 0x1C
    float f20;                 // 0x20
    float f24;                 // 0x24
    float f28;                 // 0x28
    float f2C;                 // 0x2C
    float f30;                 // 0x30
    float f34;                 // 0x34
    float f38;                 // 0x38
    float f3C;                 // 0x3C
    float f40;                 // 0x40
    float f44;                 // 0x44
    float f48;                 // 0x48
    float f4C;                 // 0x4C
    float f50;                 // 0x50
    float f54;                 // 0x54
    float f58;                 // 0x58
    float f5C;                 // 0x5C
    float f60;                 // 0x60
    float f64;                 // 0x64
    float f68;                 // 0x68
    int unk6C;
    float f70;                              // 0x70
    int n74;                                // 0x74
    int n78;                                // 0x78
    int n7C;                                // 0x7C
    int n80;                                // 0x80
};

// Sets the default tuning values.
// 0x0000000140970560
Settings_140970560* sub_0000000140970560(Settings_140970560* pThis)
{
    pThis->f00 = 0.05f;
    pThis->f04 = 0.1f;
    pThis->f08 = 0.1f;
    pThis->f0C = 0.1f;
    pThis->f10 = 0.05f;
    pThis->f14 = 0.1f;
    pThis->f18 = 0.1f;
    pThis->f1C = 1.0f;
    pThis->f20 = 8.0f;
    pThis->f24 = 10.0f;
    pThis->f28 = 1.0f;
    pThis->f2C = 1.0f;
    pThis->f30 = 1.0f;
    pThis->f34 = 2.0f;
    pThis->f38 = 1.0f;
    pThis->f3C = 1.0f;
    pThis->f40 = 5.0f;
    pThis->f44 = 2.0f;
    pThis->f48 = 1.57f;
    pThis->f4C = 1.0f;
    pThis->f50 = 1.0f;
    pThis->f54 = 1.0f;
    pThis->f58 = 1.0f;
    pThis->f5C = 7.0f;
    pThis->f60 = 1.0f;
    pThis->f64 = 1.0f;
    pThis->f68 = 0.19f;
    pThis->f70 = 0.0f;
    pThis->n74 = 1;
    pThis->n78 = 0;
    pThis->n7C = 1;
    pThis->n80 = 1;
    return pThis;
}
