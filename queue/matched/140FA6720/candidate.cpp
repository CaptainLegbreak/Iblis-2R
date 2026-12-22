// iblis: fp:fast
struct Child_140FA6720
{
    char unk0x00[0x10];
    int nType;              // 0x10
    char unk0x14[0x4C];
    float fValue;           // 0x60
};
struct Object_140FA6720
{
    char unk0x00[0x1C8];
    float fCurrent;         // 0x1C8
    char unk0x1CC[4];
    float fMaximum;         // 0x1D0
    float fRatio;           // 0x1D4
    char unk0x1D8[0x60];
    Child_140FA6720* pChild;    // 0x238

    void SetMaximum(const float& fValue);   // 0x140FA3100
    void SetRatio(const float& fValue);     // 0x140FA31B0
    void Refresh();                          // 0x140FA7D20
    bool Update();
};

// 0x140FA6720
bool Object_140FA6720::Update()
{
    float fMaximum = this->fMaximum;
    float fCurrent = this->fCurrent;
    if (fCurrent < fMaximum) {
        float fScaled = fCurrent * fRatio;
        if (fScaled != fMaximum)
            SetMaximum(fScaled);
    }
    fCurrent = this->fCurrent;
    fMaximum = this->fMaximum;
    if (fCurrent > 0.0f) {
        float fNewRatio = fMaximum / fCurrent;
        if (fNewRatio != fRatio)
            SetRatio(fNewRatio);
    } else if (fMaximum != 0.0f) {
        SetMaximum(0.0f);
    }
    if (Child_140FA6720* pChild = this->pChild) {
        switch (pChild->nType) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            pChild->fValue = this->fCurrent;
            break;
        default:
            return true;
        }
    }
    Refresh();
    return true;
}
