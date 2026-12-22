// 0x00000001400E0920  for each of 15 modes the unit's monster record allows, refresh that mode on the unit
struct Unit_1400E0920
{
    unsigned type;                  // 0x00
    unsigned id;                    // 0x04
    char gap08[4];
    int mode;                       // 0x0C
    char gap10[0x1BD - 0x10];
    unsigned char tableIndex;       // 0x1BD
};
struct Linked_14006CB50
{
    char unknown[0xF0];
    unsigned char aModeBits[16];    // 0xF0
};
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex); // 0x000000014006CB50
int sub_00000001400DD6C0(Unit_1400E0920* pUnit); // 0x00000001400DD6C0
void sub_00000001400E0760(Unit_1400E0920* pUnit, int nMode, int bFlag); // 0x00000001400E0760
extern const int g_0000000141607720[15]; // 0x0000000141607720
extern const int g_dwBitMasks[]; // 0x000000014165ABB0
extern float g_0000000141EDE590; // 0x0000000141EDE590

// 0x00000001400E0920
void sub_00000001400E0920(Unit_1400E0920* pUnit, int bForce)
{
    unsigned char nTableIndex = !pUnit ? 0 : pUnit->tableIndex;
    Linked_14006CB50* pRecord = sub_000000014006CB50(nTableIndex, sub_00000001400DD6C0(pUnit));
    if (!pRecord)
        return;
    int nUnitMode = !pUnit ? 0 : pUnit->mode;
    unsigned long long n = 15;
    const int* pMode = g_0000000141607720;
    do
    {
        int nMode = *pMode;
        if (pRecord->aModeBits[nMode >> 3] & g_dwBitMasks[nMode & 7])
        {
            sub_00000001400E0760(pUnit, nMode, (bForce || nMode != nUnitMode || !(1.0f > g_0000000141EDE590)) ? 1 : 0);
        }
        ++pMode;
    } while (--n);
}
