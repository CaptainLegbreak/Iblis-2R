extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct Entry_1400D3210
{
    char pad000[0x44];
    int n44;                                // 0x44
    int n48;                                // 0x48
    int nIndex;                             // 0x4C
    char pad050[0xB8 - 0x50];
};
struct Registry_1400BD800
{
    char pad0000[0xD00];
    Entry_1400D3210 aEntries[1];                 // 0xD00
};
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
void* sub_00000001400D3270(void* pA, int nIndex);   // 0x00000001400D3270
void* sub_00000001400E9820(unsigned int nPlayer);   // 0x00000001400E9820

// The player's unit; the HD game looks it up by the index the registry holds for that player.
// 0x00000001400D3210
void* sub_00000001400D3210(void* pA, unsigned int nPlayer)
{
    if (g_0000000141DCF25F)
    {
        Registry_1400BD800* pRegistry = sub_00000001400BD800();
        if (pRegistry->aEntries[nPlayer].n44 != -1 && pRegistry->aEntries[nPlayer].nIndex != -1)
            return sub_00000001400D3270(pA, pRegistry->aEntries[nPlayer].nIndex);
    }
    return sub_00000001400E9820(nPlayer);
}
