struct Entry_140642030
{
    int nIndex;                         // 0x000
    char aUnk004[0x198 - 0x004];
    unsigned short nGeneration;         // 0x198
    char aUnk19A[0x1C0 - 0x19A];
};

struct Table_140642030
{
    char aUnk000[0x4CC];
    int nLocked;                        // 0x4CC
    char aUnk4D0[0x5F8 - 0x4D0];
    Entry_140642030* pEntries;          // 0x5F8
    char aUnk600[0x04];
    int nEntries;                       // 0x604
};

extern Table_140642030** g_00000001419966F8;   // 0x00000001419966F8
// iblis: differs the handle tables, read here through this unit's table type

struct Owner_140642030
{
    unsigned long long nHandle;         // 0x00: index (bits 0-31), generation (32-47), table (48-63)
};

bool sub_0000000140761BE0(unsigned long long nHandle);   // 0x0000000140761BE0
bool sub_0000000140641F50(Owner_140642030* pThis);   // 0x0000000140641F50
void sub_0000000140642570(Owner_140642030* pThis);   // 0x0000000140642570
void sub_0000000140642860(Owner_140642030* pThis);   // 0x0000000140642860
void sub_0000000140761250(Entry_140642030* pEntry, Table_140642030* pTable, int nFlags);   // 0x0000000140761250

inline Table_140642030* GetTable_140642030(unsigned long long nHandle)
{
    return g_00000001419966F8[(unsigned short)(nHandle >> 48)];
}

inline bool IsLive_140642030(unsigned long long nHandle)
{
    unsigned short nTable = (unsigned short)(nHandle >> 48);
    if (nTable >= 0x800)
        return false;
    Table_140642030* pTable = g_00000001419966F8[nTable];
    if (!pTable)
        return false;
    int nIndex = (int)nHandle;
    if (nIndex == -1 || nIndex < 0 || nIndex >= pTable->nEntries)
        return false;
    return pTable->pEntries[nIndex].nIndex == nIndex;
}

// Runs the owner's two checks, refreshes it, releases the handle's entry when its table is unlocked, then finishes.
// 0x0000000140642030
void sub_0000000140642030(Owner_140642030* pThis)
{
    if (!sub_0000000140761BE0(pThis->nHandle) || !sub_0000000140641F50(pThis))
        return;
    sub_0000000140642570(pThis);
    unsigned long long nHandle = pThis->nHandle;
    if (IsLive_140642030(nHandle))
    {
        Table_140642030* pTable = GetTable_140642030(nHandle);
        Entry_140642030* pEntry = &pTable->pEntries[(int)nHandle];
        if (pEntry->nGeneration == (unsigned short)(nHandle >> 32) && pTable->nLocked == 0)
            sub_0000000140761250(pEntry, pTable, 0);
    }
    sub_0000000140642860(pThis);
}
