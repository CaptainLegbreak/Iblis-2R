struct Entry_140761AE0
{
    int nIndex;                         // 0x000
    char pad004[0x198 - 0x04];
    unsigned short nGeneration;         // 0x198
    char pad19A[0x1C0 - 0x19A];
};

struct Table_140761AE0
{
    char pad000[0x5F8];
    Entry_140761AE0* pEntries;          // 0x5F8
    char pad600[0x604 - 0x600];
    int nCount;                         // 0x604
};

struct Item;
extern Item** g_00000001419966F8;   // 0x00000001419966F8

// Whether a handle (table in the top 16 bits, generation in the next 16, index in the low 32) still names an entry.
struct Handle_140761AE0
{
    int nIndex;                 // 0x0
    unsigned short nGeneration; // 0x4
    unsigned short nTable;      // 0x6
};
// 0x0000000140761AE0
bool sub_0000000140761AE0(Handle_140761AE0 tHandle)
{
    if (0x800 > tHandle.nTable)
    {
        Table_140761AE0* pTable = reinterpret_cast<Table_140761AE0*>(g_00000001419966F8[tHandle.nTable]);
        if (pTable)
        {
            if (tHandle.nIndex >= 0 && tHandle.nIndex < pTable->nCount && pTable->pEntries[tHandle.nIndex].nIndex == tHandle.nIndex && pTable->pEntries[tHandle.nIndex].nGeneration == tHandle.nGeneration)
                return true;
        }
    }
    return false;
}
