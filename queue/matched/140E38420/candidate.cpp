// Reads the current entry's value into the caller's slot; fails when there is no slot or no loaded table.
struct Entry_0000000140E38420
{
    char unk0x00[0x28];
    int nValue;   // 0x28
    char unk0x2C[0xA4];
};

struct Table_0000000140E38420
{
    char unk0x0000[0x3F8];
    void* pLoaded;   // 0x3F8
    char unk0x0400[0x43E8];
    Entry_0000000140E38420* pEntries;   // 0x47E8
};

struct Holder_0000000140E38420
{
    char unk0x00[0x18];
    Table_0000000140E38420** ppTable;   // 0x18
};

struct Reader_0000000140E38420
{
    char unk0x000[0x1AC];
    int nIndex;   // 0x1AC
    char unk0x1B0[0x10];
    Holder_0000000140E38420* pHolder;   // 0x1C0
};

// 0x0000000140E38420
int sub_0000000140E38420(Reader_0000000140E38420* pThis, int** ppOut)
{
    int* pOut = *ppOut;
    if (pOut)
    {
        if (pThis->pHolder)
        {
            Table_0000000140E38420* pTable = *pThis->pHolder->ppTable;
            if (pTable->pLoaded)
            {
                int nIndex = pThis->nIndex;
                if (nIndex >= 0)
                {
                    *pOut = pTable->pEntries[nIndex + 1].nValue;
                }
                return 0;
            }
        }
        return 1;
    }
    return 8;
}
