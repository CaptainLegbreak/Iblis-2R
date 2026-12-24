// 0x00000001400C91F0  for each of 15 modes the unit's monster record allows, refresh that mode on the unit
struct Unit_1400C91F0
{
    unsigned type;                  // 0x00
    unsigned id;                    // 0x04
    char gap08[4];
    int mode;                       // 0x0C
    char gap10[0x1BD - 0x10];
    unsigned char tableIndex;       // 0x1BD
};
struct Linked_140067150
{
    char unknown[0xF0];
    unsigned char aModeBits[16];    // 0xF0
};
Linked_140067150* sub_0000000140067150(unsigned char nVersion, int nIndex); // 0x0000000140067150
int sub_00000001400C5EC0(Unit_1400C91F0* pUnit); // 0x00000001400C5EC0
void sub_00000001400C9030(Unit_1400C91F0* pUnit, int nMode, int bFlag); // 0x00000001400C9030
extern const int g_00000001415698A8[15]; // 0x00000001415698A8
extern int g_dwBitMasks[];   // 0x0000000141578EC0
extern float g_0000000141DEF328; // 0x0000000141DEF328

// 0x00000001400C91F0
void sub_00000001400C91F0(Unit_1400C91F0* pUnit, int bForce)
{
    unsigned char nTableIndex = !pUnit ? 0 : pUnit->tableIndex;
    Linked_140067150* pRecord = sub_0000000140067150(nTableIndex, sub_00000001400C5EC0(pUnit));
    if (!pRecord)
        return;
    int nUnitMode = !pUnit ? 0 : pUnit->mode;
    unsigned long long n = 15;
    const int* pMode = g_00000001415698A8;
    do
    {
        int nMode = *pMode;
        if (pRecord->aModeBits[nMode >> 3] & g_dwBitMasks[nMode & 7])
        {
            sub_00000001400C9030(pUnit, nMode, (bForce || nMode != nUnitMode || !(1.0f > g_0000000141DEF328)) ? 1 : 0);
        }
        ++pMode;
    } while (--n);
}
