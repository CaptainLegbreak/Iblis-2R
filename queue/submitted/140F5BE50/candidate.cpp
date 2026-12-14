extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

struct Table_140F5BE50
{
    unsigned int nRows;
    unsigned int nColumns;
};

// Allocates a zeroed table of 8-byte cells for nRows x 2 + nColumns entries plus a header, and records the sizes.
// 0x0000000140F5BE50
Table_140F5BE50* sub_0000000140F5BE50(unsigned int nRows, unsigned int nColumns)
{
    unsigned long long nSize = (nColumns + (nRows + 1) * 2) * 8;
    if (!nSize)
        return 0;
    Table_140F5BE50* pTable;
    if (g_0000000141DE7268)
        pTable = (Table_140F5BE50*)g_0000000141DE7268(nSize, 0x10, 0);
    else
        pTable = (Table_140F5BE50*)sub_00000001407E2F70(nSize, 0x10, 0);
    if (pTable)
    {
        memset(pTable, 0, nSize);
        pTable->nRows = nRows;
        pTable->nColumns = nColumns;
    }
    return pTable;
}
