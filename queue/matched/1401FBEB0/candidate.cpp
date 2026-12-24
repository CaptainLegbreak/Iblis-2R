// Counts how many threshold rows of the data table for version 1 to 3 have a value in column nColumn that is at
// or below nValue, stopping at the column's row count. Columns above 7 read column 0. Asserts on any other version.
#include "D2Assert.h"

struct Row_1401FBEB0
{
    unsigned int aValues[9];                    // 0x00
};
struct Thresholds_1401FBEB0
{
    int aCounts[9];                             // 0x00
    Row_1401FBEB0 aRows[1];                     // 0x24
};
struct Tables_1401FBEB0
{
    char aUnk0000[0x14E0];
    Thresholds_1401FBEB0* pThresholds;          // 0x1500
};
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

inline int GetCount_1401FBEB0(Thresholds_1401FBEB0* pThresholds, unsigned int nColumn)
{
    return pThresholds->aCounts[nColumn >= 8 ? 0 : nColumn];
}

// 0x00000001401FBEB0
int sub_00000001401FBEB0(unsigned char nVersion, unsigned int nColumn, unsigned int nValue)
{
    unsigned int nCol = nColumn > 7 ? 0 : nColumn;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    Thresholds_1401FBEB0* pThresholds = ((Tables_1401FBEB0*)g_aDataTables[nVersion].pDataTables)->pThresholds;
    int nCount = GetCount_1401FBEB0(pThresholds, nCol);
    int i = 0;
    Row_1401FBEB0* pRow = pThresholds->aRows;
    while (nValue >= pRow->aValues[nCol] && i < nCount)
    {
        ++pRow;
        ++i;
    }
    return i;
}
