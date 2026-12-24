struct Entry_1405D26C0
{
    int nIndex;                         // 0x000
    char aUnk004[0x198 - 0x004];
    unsigned short nGeneration;         // 0x198
    char aUnk19A[0x1C0 - 0x19A];
};

struct Table_1405D26C0
{
    char aUnk000[0x4CC];
    int nLocked;                        // 0x4CC
    char aUnk4D0[0x5F8 - 0x4D0];
    Entry_1405D26C0* pEntries;          // 0x5F8
    char aUnk600[0x04];
    int nEntries;                       // 0x604
};

extern Table_1405D26C0** g_00000001418A7498;   // 0x00000001418A7498
// iblis: differs the handle tables, read here through this unit's table type

struct Owner_1405D26C0
{
    unsigned long long nHandle;         // 0x00: index (bits 0-31), generation (32-47), table (48-63)
};

bool sub_00000001406F1EE0(unsigned long long nHandle);   // 0x00000001406F1EE0
bool sub_00000001405D25E0(Owner_1405D26C0* pThis);   // 0x00000001405D25E0
void sub_00000001405D2C00(Owner_1405D26C0* pThis);   // 0x00000001405D2C00
void sub_00000001405D2EF0(Owner_1405D26C0* pThis);   // 0x00000001405D2EF0
void sub_00000001406F1550(Entry_1405D26C0* pEntry, Table_1405D26C0* pTable, int nFlags);   // 0x00000001406F1550

inline Table_1405D26C0* GetTable_1405D26C0(unsigned long long nHandle)
{
    return g_00000001418A7498[(unsigned short)(nHandle >> 48)];
}

inline bool IsLive_1405D26C0(unsigned long long nHandle)
{
    unsigned short nTable = (unsigned short)(nHandle >> 48);
    if (nTable >= 0x800)
        return false;
    Table_1405D26C0* pTable = g_00000001418A7498[nTable];
    if (!pTable)
        return false;
    int nIndex = (int)nHandle;
    if (nIndex == -1 || nIndex < 0 || nIndex >= pTable->nEntries)
        return false;
    return pTable->pEntries[nIndex].nIndex == nIndex;
}

// Runs the owner's two checks, refreshes it, releases the handle's entry when its table is unlocked, then finishes.
// 0x00000001405D26C0
void sub_00000001405D26C0(Owner_1405D26C0* pThis)
{
    if (!sub_00000001406F1EE0(pThis->nHandle) || !sub_00000001405D25E0(pThis))
        return;
    sub_00000001405D2C00(pThis);
    unsigned long long nHandle = pThis->nHandle;
    if (IsLive_1405D26C0(nHandle))
    {
        Table_1405D26C0* pTable = GetTable_1405D26C0(nHandle);
        Entry_1405D26C0* pEntry = &pTable->pEntries[(int)nHandle];
        if (pEntry->nGeneration == (unsigned short)(nHandle >> 32) && pTable->nLocked == 0)
            sub_00000001406F1550(pEntry, pTable, 0);
    }
    sub_00000001405D2EF0(pThis);
}
