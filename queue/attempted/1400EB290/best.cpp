// 0x00000001400EB290  the item in slot 0x165 (the cursor), unless the player may swap it with the item in the
// current slot: then nothing
struct Unit
{
    int type;                   // 0x00
    unsigned classId;           // 0x04
    char pad08[0x1b5];
    unsigned char tableIndex;   // 0x1BD
};
struct D2TxtRecord_000000014029C050 { char pad00[0xfa]; bool bFA; char pad0fb[0x2c]; unsigned char nFlags127; };
Unit* sub_0000000140073B10(int);                                       // 0x0000000140073B10
Unit* sub_00000001400EACE0(void* pThis, int nSlot);                    // 0x00000001400EACE0
int sub_0000000140150290(int nSlot);                                   // 0x0000000140150290
int sub_00000001400EC670(void* pUnused, Unit* pPlayer, Unit* pItem);   // 0x00000001400EC670
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char nVersion, unsigned int nIndex);   // 0x000000014029C050
int sub_0000000140283680(Unit*, Unit*, int, int);                      // 0x0000000140283680
int sub_00000001402D7410(Unit* unit);                                  // 0x00000001402D7410
extern bool g_0000000141D27E58;                                        // 0x0000000141D27E58

// 0x00000001400EB290
Unit* sub_00000001400EB290(void* pThis, int nUnitId)
{
    Unit* pPlayer = sub_0000000140073B10(nUnitId);
    Unit* pItem = sub_00000001400EACE0(pThis, 0x165);
    int nSlot = sub_0000000140150290(0);
    if (!g_0000000141D27E58 || nSlot == 0x165)
        return pItem;
    bool bBlock = false;
    if (pItem)
    {
        int nResult = sub_00000001400EC670(0, pPlayer, pItem);
        if (nResult == 9 || nResult == 4)
        {
            sub_00000001400EACE0(pThis, nSlot);
            return pItem;
        }
        if (nResult == 2)
        {
            D2TxtRecord_000000014029C050* pRecord = sub_000000014029C050(pItem->tableIndex, pItem->classId);
            bBlock = (pRecord->nFlags127 & 0x25) || pRecord->bFA;
        }
    }
    Unit* pOther = sub_00000001400EACE0(pThis, nSlot);
    if (bBlock || !pOther)
        return pItem;
    if (sub_0000000140283680(pPlayer, pOther, 0, 0) || sub_00000001402D7410(pPlayer))
        return 0;
    return pItem;
}
