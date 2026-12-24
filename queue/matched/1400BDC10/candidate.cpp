struct Flags_1400BDC10
{
    bool bFlag;
    char aPad[3];
};

struct Unk1400BDC10
{
    int nIndex;                  // 0x00
    Flags_1400BDC10 t;                          // 0x04
    float fScaleX;               // 0x08
    float fScaleY;               // 0x0C
    float fScaleZ;               // 0x10

    Unk1400BDC10();
};

// 0x00000001400BDC10
Unk1400BDC10::Unk1400BDC10()
    : nIndex(-1), t(), fScaleX(1.0f), fScaleY(1.0f), fScaleZ(1.0f)
{
}
