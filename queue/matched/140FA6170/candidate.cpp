struct Scalar_140FA6170
{
    float fValue;

    Scalar_140FA6170() {}
    Scalar_140FA6170(float f) : fValue(f) {}
};

// A damper on one value.
struct Damper_140FA6170
{
    float fSquared;                         // 0x00
    Scalar_140FA6170 tVelocity;                                     // 0x04
    char unk0x08[0x04];
    int nState;                             // 0x0C

    void Reset(float fRate);
};

// 0x0000000140FA6170
void Damper_140FA6170::Reset(float fRate)
{
    fSquared = fRate * fRate;
    tVelocity = Scalar_140FA6170(0.0f);
    nState = 0;
}
