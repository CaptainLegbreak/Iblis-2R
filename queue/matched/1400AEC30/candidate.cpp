struct Slot_1400AEC30
{
    void* aEntries[8];                      // 0x00
};

extern int g_0000000141ECE418;   // 0x0000000141ECE418
extern int g_0000000141EDBBBC;   // 0x0000000141EDBBBC
extern Slot_1400AEC30 g_0000000141EDBBE0[0x80];   // 0x0000000141EDBBE0
extern Slot_1400AEC30 g_0000000141EDDBE0[0x20];   // 0x0000000141EDDBE0
extern int g_0000000141EDE3E0;   // 0x0000000141EDE3E0

inline void ClearSlot(Slot_1400AEC30* pSlot)
{
    for (int i = 0; i < 8; ++i)
        pSlot->aEntries[i] = nullptr;
}

// Resets the two slot tables and marks both as ready.
// 0x00000001400AEC30
int sub_00000001400AEC30()
{
    g_0000000141ECE418 = 1;
    g_0000000141EDBBBC = 0;
    for (int i = 0; i < 0x80; ++i)
        ClearSlot(&g_0000000141EDBBE0[i]);
    for (int i = 0; i < 0x20; ++i)
        ClearSlot(&g_0000000141EDDBE0[i]);
    g_0000000141EDE3E0 = 1;
    return 1;
}
