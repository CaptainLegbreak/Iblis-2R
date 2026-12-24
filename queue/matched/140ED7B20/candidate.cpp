extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50

struct Table_140ED7B20
{
    unsigned int nRows;
    unsigned int nColumns;
};

// Allocates a zeroed table of 8-byte cells for nRows x 2 + nColumns entries plus a header, and records the sizes.
// 0x0000000140ED7B20
Table_140ED7B20* sub_0000000140ED7B20(unsigned int nRows, unsigned int nColumns)
{
    unsigned long long nSize = (nColumns + (nRows + 1) * 2) * 8;
    if (!nSize)
        return 0;
    Table_140ED7B20* pTable;
    if (g_0000000141CF8060)
        pTable = (Table_140ED7B20*)g_0000000141CF8060(nSize, 0x10, 0);
    else
        pTable = (Table_140ED7B20*)sub_0000000140771E50(nSize, 0x10, 0);
    if (pTable)
    {
        memset(pTable, 0, nSize);
        pTable->nRows = nRows;
        pTable->nColumns = nColumns;
    }
    return pTable;
}
