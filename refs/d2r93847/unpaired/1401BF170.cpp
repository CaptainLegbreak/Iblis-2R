// 0x00000001401BF170  D2Client\src\UI\LootFilter.cpp
// D2R-only (loot filter). Forwards a value to the signal at +0x98 unless it is 3; the signal's result is unused.

// The result is 0x18 to 0x20 bytes, as for 0x1401BF240.
struct LootFilterSignalResult
{
    void* p0;
    void* p1;
    void* p2;
    void* p3;
};

struct LootFilterIntSignal
{
    LootFilterSignalResult Emit(const int& nValue);   // 0x00000001401BE5C0
};

struct LootFilterPanel
{
    char _unk0x00[0x98];
    LootFilterIntSignal tOnModeChanged;                // +0x98
};

// 0x00000001401BF170
void sub_00000001401BF170_NotifyModeChanged(LootFilterPanel* pPanel, int nMode)
{
    if (nMode != 3)
    {
        pPanel->tOnModeChanged.Emit(nMode);
    }
}
