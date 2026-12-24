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

// Finds the row of a four-letter code; -1 when there is none.
// 0x000000014028CF30
int sub_000000014028CF30(unsigned char nVersion, const char* szCode, int* pError)
{
    *pError = 0;
    unsigned int nCode = PackCode(szCode);
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return sub_0000000140761FF0(g_aDataTables[nVersion].pDataTables->pTable, nCode);
}
