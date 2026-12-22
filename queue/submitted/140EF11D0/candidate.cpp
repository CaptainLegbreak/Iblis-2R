// iblis: fp:fast
// Equality of two render states: flag bits, depth/compare settings, the blend mode built from the flag bytes,
// the sample count and every bound slot (value and kind).
struct Slot_140EF11D0
{
    int nValue;                             // 0x00
    int n04;                                // 0x04
    int nKind;                              // 0x08

    bool operator==(const Slot_140EF11D0& tOther) const
    {
        return nKind == tOther.nKind && tOther.nValue == nValue;
    }
};

struct State_140EF11D0
{
    char pad00[0x10];
    Slot_140EF11D0* pSlots;                 // 0x10
    unsigned int nSlots;                    // 0x18
    char pad1C[0x08];
    unsigned char bFirst : 1;               // 0x24 bit 0
    unsigned char bSecond : 1;              // 0x24 bit 1
    unsigned char bBlend : 1;               // 0x24 bit 2
    unsigned char bUnused3 : 3;
    unsigned char bAdditive : 1;            // 0x24 bit 6
    unsigned char bAlpha : 1;               // 0x24 bit 7
    unsigned char bWriteRed : 1;            // 0x25 bit 0
    unsigned char bWriteGreen : 1;          // 0x25 bit 1
    unsigned char bUnused25 : 6;
    unsigned char nCompare;                 // 0x26
    char pad27;
    int nDepth;                             // 0x28
    float fBias;                            // 0x2C
    char pad30[0x10];
    int nSamples;                           // 0x40

    __forceinline unsigned int GetMode() const
    {
        unsigned int nMode = 3;
        if (bBlend)
            nMode = bAdditive ? 0x73 : 0x13;
        if (bWriteRed)
            nMode |= 4;
        if (bWriteGreen)
            nMode |= 8;
        if (bAlpha)
            nMode |= 0x180;
        return nMode;
    }

    bool operator==(const State_140EF11D0& tOther) const;
};

// 0x0000000140EF11D0
bool State_140EF11D0::operator==(const State_140EF11D0& tOther) const
{
    if (tOther.bFirst != bFirst || tOther.bAlpha != bAlpha || tOther.bSecond != bSecond)
        return false;
    if (nCompare != tOther.nCompare || nDepth != tOther.nDepth || fBias != tOther.fBias)
        return false;
    if (GetMode() != tOther.GetMode())
        return false;
    if (nSamples != tOther.nSamples || nSlots != tOther.nSlots)
        return false;
    { unsigned int i = 0; if ( i < nSlots) do
    {
        if (!(tOther.pSlots[i] == pSlots[i]))
            return false;
         ++i;
    } while ( i < nSlots); }
    return true;
}
