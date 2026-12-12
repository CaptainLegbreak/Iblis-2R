struct Config_140AE23C0
{
    char pad00[0x3C];
    int nPacked;   // 0x3C
};
extern Config_140AE23C0* const g_000000014170CE18;   // 0x000000014170CE18

// Reads one packed field by its key, -1 for an unknown key.
// 0x0000000140AE23C0
int sub_0000000140AE23C0(void* pUnused, int nKey)
{
    const int nPacked = g_000000014170CE18->nPacked;
    switch (nKey)
    {
    case 0x1000:
        return nPacked & 0x1F;
    case 0x1006:
        return (unsigned char)(nPacked >> 16);
    case 0x1007:
        return (nPacked >> 5) & 7;
    case 0x1015:
        return (nPacked >> 8) & 3;
    }
    return -1;
}
