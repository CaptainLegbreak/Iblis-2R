// Marks the panel open, finds the entry whose id matches the selected id (the first entry when none does), makes it
// current and refreshes the panel with its index.
struct Entry_140174180
{
    unsigned short nId;
    char unk0x02[0x1E];
};
extern Entry_140174180* g_0000000141E148C8;   // 0x0000000141E148C8
extern long long g_0000000141E148D0;   // 0x0000000141E148D0
extern int g_0000000141EDAEA4;   // 0x0000000141EDAEA4
extern unsigned short g_0000000141EDAF64;   // 0x0000000141EDAF64
extern Entry_140174180* g_0000000141EDAEB0;   // 0x0000000141EDAEB0
void sub_0000000140173700(Entry_140174180* pEntry, bool bFound, int nIndex);   // 0x0000000140173700

// 0x0000000140174180
bool sub_0000000140174180()
{
    int nCount = (int)g_0000000141E148D0;
    Entry_140174180* pEntries = g_0000000141E148C8;
    bool bFound = false;
    g_0000000141EDAEA4 = 1;
    int i = 0;
    Entry_140174180* pEntry = pEntries;
    while (i < nCount)
    {
        if (bFound)
        {
            break;
        }
        if (pEntry->nId == g_0000000141EDAF64)
        {
            bFound = true;
        }
        else
        {
            ++i;
            ++pEntry;
        }
    }
    int nIndex = 0;
    if (bFound)
    {
        nIndex = i;
    }
    g_0000000141EDAEB0 = &pEntries[nIndex];
    sub_0000000140173700(pEntry, bFound, nIndex);
    return true;
}
