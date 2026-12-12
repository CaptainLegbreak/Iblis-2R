struct Progress_140927A50 { char unk0x00[0x10]; float fValue; char unk0x14[32]; float fTotal; };
void sub_00000001409278B0(Progress_140927A50* pProgress, float fRatio);   // 0x00000001409278B0
template <typename T> inline const T& Clamp_140927A50(const T& tValue, const T& tLow, const T& tHigh)
{
    return tValue < tLow ? tLow : (tHigh < tValue ? tHigh : tValue);
}
// 0x0000000140927A50
void sub_0000000140927A50(void* pUnused, Progress_140927A50* pProgress, void* pArg)
{
    float fRatio = pProgress->fValue / pProgress->fTotal;
    sub_00000001409278B0(pProgress, Clamp_140927A50(fRatio, 0.0f, 1.0f));
}
