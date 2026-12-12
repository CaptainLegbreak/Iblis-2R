struct Progress_140927860
{
    char pad00[0x10];
    float fCurrent;   // 0x10
    char pad14[0x28];
    float fTotal;     // 0x3C
};

void sub_0000000140927610(void* p1, float f2);   // 0x0000000140927610

inline const float& ClampOf(const float& v, const float& lo, const float& hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

// Passes the progress fraction, clamped to [0, 1], on to the update.
// 0x0000000140927860
void sub_0000000140927860(void* pUnused, Progress_140927860* pProgress, void* pUnused3)
{
    float fRatio = pProgress->fCurrent / pProgress->fTotal;
    sub_0000000140927610(pProgress, ClampOf(fRatio, 0.0f, 1.0f));
}
