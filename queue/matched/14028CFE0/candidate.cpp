// iblis: std:c++17
#include "D2Assert.h"

struct Table_140761FF0;
struct D2DataTablesStrc
{
    char aUnknown000[0x130];
    const Table_140761FF0* pTable;          // 0x130
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
int sub_0000000140761FF0(const Table_140761FF0* pTable, unsigned int nKey);   // 0x0000000140761FF0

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

typedef int (*Resolve_14028C4A0)(unsigned char nVersion, const char* szText, int* pError);
bool sub_000000014028C4A0(unsigned char nVersion, const char* szText, int* pResult, int* pError, int nUnknown20, int nUnknown28, int nUnknown30, void* pUnknown38, Resolve_14028C4A0 pfnResolve);   // 0x000000014028C4A0
// iblis: differs its own code reads a version byte, a text, two int results and three ints, and returns whether it found the name
int sub_000000014028CF30(unsigned char nVersion, const char* szText, int* pError);   // 0x000000014028CF30

// Resolves a name in an expression: one of the common names, or else the row of the four-letter code.
// 0x000000014028CFE0
int sub_000000014028CFE0(unsigned char nVersion, const char* szText, int* pError, int nUnknown20, int nUnknown28, int nUnknown30, void* pUnknown38)
{
    {
        int nCommon = 0;
        if (sub_000000014028C4A0(nVersion, szText, &nCommon, pError, nUnknown20, nUnknown28, nUnknown30, pUnknown38, &sub_000000014028CF30))
            return nCommon;
    }
    unsigned int nCode = PackCode(szText);
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    int nResult = sub_0000000140761FF0(g_aDataTables[nVersion].pDataTables->pTable, nCode);
    *pError = 0;
    return nResult;
}
