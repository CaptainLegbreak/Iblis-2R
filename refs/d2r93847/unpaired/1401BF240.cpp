// 0x00000001401BF240  D2Client\src\UI\LootFilter.cpp
// D2R-only (loot filter). A setter that forwards a non-zero value to the signal at +0x38; the signal returns a
// result object by value that nobody uses.

// The result is 0x18 to 0x20 bytes: both sizes give this frame.
struct LootFilterSignalResult
{
    void* p0;
    void* p1;
    void* p2;
    void* p3;
};

struct LootFilterIntSignal
{
    LootFilterSignalResult Emit(const int& nValue);   // 0x00000001401BE420
};

struct LootFilterPanel
{
    char _unk0x00[0x38];
    LootFilterIntSignal tOnChanged;                    // +0x38
};

// 0x00000001401BF240
void sub_00000001401BF240_NotifyChanged(LootFilterPanel* pPanel, int nValue)
{
    if (nValue != 0)
    {
        pPanel->tOnChanged.Emit(nValue);
    }
}
