// 256 floats handed on by value.
struct Span_140FB89A0
{
    float* pData;
    int nCount;
};

struct Target_140FB89A0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Fill(const Span_140FB89A0& tSpan, float fMin, float fMax);   // 0x38
};

struct Source_140FB89A0
{
    char unk0x00[0x18];
    float* pValues;                     // 0x18
    char unk0x20[0x04];
    float fScale;                       // 0x24
};

// Fills the 256 values between 2*pi -/+ scale*pi: through the target when there is one, otherwise with the middle.
// 0x0000000140FB89A0
void sub_0000000140FB89A0(Source_140FB89A0* pThis, Target_140FB89A0* pTarget)
{
    float fAngle = pThis->fScale * 3.1415927f;
    float fMin = 6.2831855f - fAngle;
    float fMax = fAngle + 6.2831855f;
    if (pTarget)
    {
        pTarget->Fill(Span_140FB89A0{ pThis->pValues, 0x100 }, fMin, fMax);
        return;
    }
    float fMid = (fMax + fMin) * 0.5f;
    for (unsigned int i = 0; i < 0x100; ++i)
        pThis->pValues[i] = fMid;
}
