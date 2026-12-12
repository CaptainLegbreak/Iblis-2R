struct Unk1400D53A0
{
    int nIndex;                             // 0x00
    bool bFlag;
    char _pad[3];                             // 0x04
    float fScaleX;                          // 0x08
    float fScaleY;                          // 0x0C
    float fScaleZ;                          // 0x10

    Unk1400D53A0();
};

// 0x00000001400D53A0
Unk1400D53A0::Unk1400D53A0()
    : nIndex(-1), bFlag(false), _pad(), fScaleX(1.0f), fScaleY(1.0f), fScaleZ(1.0f)
{
}
