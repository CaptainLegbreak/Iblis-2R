// 0x00000001400D3870  the item in slot 0x165 (the cursor), unless the player may swap it with the item in the
// current slot: then nothing
struct Unit
{
    int type;                   // 0x00
    unsigned classId;           // 0x04
    char pad08[0x1b5];
    unsigned char tableIndex;   // 0x1BD
};
struct D2TxtRecord_0000000140254330 { char pad00[0xfa]; bool bFA; char pad0fb[0x2c]; unsigned char nFlags127; };
Unit* sub_000000014006B290(int);                                       // 0x000000014006B290
Unit* sub_00000001400D3270(void* pThis, int nSlot);                    // 0x00000001400D3270
int sub_0000000140125140(int nSlot);                                   // 0x0000000140125140
int sub_00000001400D4EB0(void* pUnused, Unit* pPlayer, Unit* pItem);   // 0x00000001400D4EB0
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140254330
int sub_000000014023C6E0(Unit*, Unit*, int, int);                      // 0x000000014023C6E0
int sub_000000014028F730(Unit* unit);                                  // 0x000000014028F730
extern bool g_0000000141C38C48;                                        // 0x0000000141C38C48

// 0x00000001400D3870
Unit* sub_00000001400D3870(void* pThis, int nUnitId)
{
    Unit* pPlayer = sub_000000014006B290(nUnitId);
    Unit* pItem = sub_00000001400D3270(pThis, 0x165);
    int nSlot = sub_0000000140125140(0);
    if (!g_0000000141C38C48 || nSlot == 0x165)
        return pItem;
    bool bBlock = false;
    if (pItem)
    {
        int nResult = sub_00000001400D4EB0(0, pPlayer, pItem);
        if (nResult == 9 || nResult == 4)
        {
            sub_00000001400D3270(pThis, nSlot);
            return pItem;
        }
        if (nResult == 2)
        {
            D2TxtRecord_0000000140254330* pRecord = sub_0000000140254330(pItem->tableIndex, pItem->classId);
            bBlock = (pRecord->nFlags127 & 0x25) || pRecord->bFA;
        }
    }
    Unit* pOther = sub_00000001400D3270(pThis, nSlot);
    if (bBlock || !pOther)
        return pItem;
    if (sub_000000014023C6E0(pPlayer, pOther, 0, 0) || sub_000000014028F730(pPlayer))
        return 0;
    return pItem;
}
