// iblis: std:c++17
#include "D2Assert.h"

struct Table_1407D2F30;
struct D2DataTablesStrc
{
    char aUnknown000[0x180];
    const Table_1407D2F30* pTable;          // 0x180
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
int sub_00000001407D2F30(const Table_1407D2F30* pTable, unsigned int nKey);   // 0x00000001407D2F30

__forceinline const D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Packs a four-letter code, with spaces in place of the letters it doesn't have.
__forceinline unsigned int PackCode(const char* sz)
{
    union { unsigned int nCode; char c[4]; };
    if (!sz[0])
    {
        c[0] = ' ';
        c[1] = ' ';
        c[2] = ' ';
        c[3] = ' ';
    }
    else
    {
        c[0] = sz[0];
        if (!sz[1])
        {
            c[1] = ' ';
            c[2] = ' ';
            c[3] = ' ';
        }
        else
        {
            c[1] = sz[1];
            if (!sz[2])
            {
                c[2] = ' ';
                c[3] = ' ';
            }
            else
            {
                c[2] = sz[2];
                if (!sz[3])
                    c[3] = ' ';
                else
                    c[3] = sz[3];
            }
        }
    }
    return nCode;
}

typedef int (*Resolve_1402C0850)(unsigned char nVersion, const char* szText, int* pError);
bool sub_00000001402C0850(unsigned char nVersion, const char* szText, int* pResult, int* pError, int nUnknown20, int nUnknown28, int nUnknown30, void* pUnknown38, Resolve_1402C0850 pfnResolve);   // 0x00000001402C0850
// iblis: differs its own code reads a version byte, a text, two int results and three ints, and returns whether it found the name
int sub_00000001402C1810(unsigned char nVersion, const char* szText, int* pError);   // 0x00000001402C1810

// Resolves a name in an expression: one of the common names, or else the row of the four-letter code.
// 0x00000001402C1900
int sub_00000001402C1900(unsigned char nVersion, const char* szText, int* pError, int nUnknown20, int nUnknown28, int nUnknown30, void* pUnknown38)
{
    {
        int nCommon = 0;
        if (sub_00000001402C0850(nVersion, szText, &nCommon, pError, nUnknown20, nUnknown28, nUnknown30, pUnknown38, &sub_00000001402C1810))
            return nCommon;
    }
    const D2DataTablesStrc* pDataTables = GetDataTables(nVersion);
    unsigned int nCode = PackCode(szText);
    int nResult = sub_00000001407D2F30(pDataTables->pTable, nCode);
    *pError = 0;
    return nResult;
}
