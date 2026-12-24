struct Progress_1408B6460 { char unk0x00[0x10]; float fValue; char unk0x14[32]; float fTotal; };
void sub_00000001408B62C0(Progress_1408B6460* pProgress, float fRatio);   // 0x00000001408B62C0
template <typename T> inline const T& Clamp_1408B6460(const T& tValue, const T& tLow, const T& tHigh)
{
    return tValue < tLow ? tLow : (tHigh < tValue ? tHigh : tValue);
}
// 0x00000001408B6460
void sub_00000001408B6460(void* pUnused, Progress_1408B6460* pProgress, void* pArg)
{
    float fRatio = pProgress->fValue / pProgress->fTotal;
    sub_00000001408B62C0(pProgress, Clamp_1408B6460(fRatio, 0.0f, 1.0f));
}
