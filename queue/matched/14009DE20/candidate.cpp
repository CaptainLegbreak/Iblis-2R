struct Slot_14009DE20
{
    void* aEntries[8];                      // 0x00
};

extern int g_0000000141DDF140;   // 0x0000000141DDF140
extern int g_0000000141DEC954;   // 0x0000000141DEC954
extern Slot_14009DE20 g_0000000141DEC970[0x80];   // 0x0000000141DEC970
extern Slot_14009DE20 g_0000000141DEE980[0x20];   // 0x0000000141DEE980
extern int g_0000000141DEE978;   // 0x0000000141DEE978

inline void ClearSlot(Slot_14009DE20* pSlot)
{
    for (int i = 0; i < 8; ++i)
        pSlot->aEntries[i] = nullptr;
}

// Resets the two slot tables and marks both as ready.
// 0x000000014009DE20
int sub_000000014009DE20()
{
    g_0000000141DDF140 = 1;
    g_0000000141DEC954 = 0;
    for (int i = 0; i < 0x80; ++i)
        ClearSlot(&g_0000000141DEC970[i]);
    for (int i = 0; i < 0x20; ++i)
        ClearSlot(&g_0000000141DEE980[i]);
    g_0000000141DEE978 = 1;
    return 1;
}
