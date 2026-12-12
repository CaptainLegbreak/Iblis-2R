struct Progress_140928C60 { char unk0x00[0x10]; float fValue; char unk0x14[28]; float fTotal; };
void sub_0000000140928530(Progress_140928C60* pProgress, float fRatio);   // 0x0000000140928530
template <typename T> inline const T& Clamp_140928C60(const T& tValue, const T& tLow, const T& tHigh)
{
    return tValue < tLow ? tLow : (tHigh < tValue ? tHigh : tValue);
}
// 0x0000000140928C60
void sub_0000000140928C60(void* pUnused, Progress_140928C60* pProgress, void* pArg)
{
    float fRatio = pProgress->fValue / pProgress->fTotal;
    sub_0000000140928530(pProgress, Clamp_140928C60(fRatio, 0.0f, 1.0f));
}
