struct Progress_1408B6270
{
    char pad00[0x10];
    float fCurrent;   // 0x10
    char pad14[0x28];
    float fTotal;     // 0x3C
};

void sub_00000001408B6020(void* p1, float f2);   // 0x00000001408B6020

inline const float& ClampOf(const float& v, const float& lo, const float& hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

// Passes the progress fraction, clamped to [0, 1], on to the update.
// 0x00000001408B6270
void sub_00000001408B6270(void* pUnused, Progress_1408B6270* pProgress, void* pUnused3)
{
    float fRatio = pProgress->fCurrent / pProgress->fTotal;
    sub_00000001408B6020(pProgress, ClampOf(fRatio, 0.0f, 1.0f));
}
