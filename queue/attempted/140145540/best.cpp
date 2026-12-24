// Marks the panel open, finds the entry whose id matches the selected id (the first entry when none does), makes it
// current and refreshes the panel with its index.
struct Entry_140145540
{
    unsigned short nId;
    char unk0x02[0x1E];
};
extern Entry_140145540* g_0000000141D25648;   // 0x0000000141D25648
extern long long g_0000000141D25650;   // 0x0000000141D25650
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
extern unsigned short g_0000000141DEBCF4;   // 0x0000000141DEBCF4
extern Entry_140145540* g_0000000141DEBC40;   // 0x0000000141DEBC40
void sub_0000000140144B30(Entry_140145540* pEntry, bool bFound, int nIndex);   // 0x0000000140144B30

// 0x0000000140145540
bool sub_0000000140145540()
{
    int nCount = (int)g_0000000141D25650;
    Entry_140145540* pEntries = g_0000000141D25648;
    bool bFound = false;
    g_0000000141DEBC34 = 1;
    int i = 0;
    Entry_140145540* pEntry = pEntries;
    while (i < nCount)
    {
        if (bFound)
        {
            break;
        }
        if (pEntry->nId == g_0000000141DEBCF4)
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
    g_0000000141DEBC40 = &pEntries[nIndex];
    sub_0000000140144B30(pEntry, bFound, nIndex);
    return true;
}
