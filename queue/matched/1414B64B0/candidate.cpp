struct Slot_1414B64B0
{
    bool bUsed;                 // 0x00
    char unk0x01[7];
};
extern Slot_1414B64B0 g_0000000141C75C80[4];   // 0x0000000141C75C80

// True when none of the four slots is in use.
// 0x00000001414B64B0
bool sub_00000001414B64B0()
{
    for (int i = 0; i < 4; ++i)
    {
        if (g_0000000141C75C80[i].bUsed)
            return false;
    }
    return true;
}
