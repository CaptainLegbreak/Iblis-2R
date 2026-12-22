struct Scalar_14102A440
{
    float fValue;

    Scalar_14102A440() {}
    Scalar_14102A440(float f) : fValue(f) {}
};

// A damper on one value.
struct Damper_14102A440
{
    float fSquared;                         // 0x00
    Scalar_14102A440 tVelocity;                                     // 0x04
    char unk0x08[0x04];
    int nState;                             // 0x0C

    void Reset(float fRate);
};

// 0x000000014102A440
void Damper_14102A440::Reset(float fRate)
{
    fSquared = fRate * fRate;
    tVelocity = Scalar_14102A440(0.0f);
    nState = 0;
}
