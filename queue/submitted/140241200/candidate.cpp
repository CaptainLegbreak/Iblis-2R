// Counts how many threshold rows of the data table for version 1 to 3 have a value in column nColumn that is at
// or below nValue, stopping at the column's row count. Columns above 7 read column 0. Asserts on any other version.
#include "D2Assert.h"

struct Row_140241200
{
    unsigned int aValues[9];                    // 0x00
};
struct Thresholds_140241200
{
    int aCounts[9];                             // 0x00
    Row_140241200 aRows[1];                     // 0x24
};
struct Tables_140241200
{
    char aUnk0000[0x1500];
    Thresholds_140241200* pThresholds;          // 0x1500
};
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

inline int GetCount_140241200(Thresholds_140241200* pThresholds, unsigned int nColumn)
{
    return pThresholds->aCounts[nColumn >= 8 ? 0 : nColumn];
}

// 0x0000000140241200
int sub_0000000140241200(unsigned char nVersion, unsigned int nColumn, unsigned int nValue)
{
    unsigned int nCol = nColumn > 7 ? 0 : nColumn;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    Thresholds_140241200* pThresholds = ((Tables_140241200*)g_0000000141E14C40[nVersion].pDataTables)->pThresholds;
    int nCount = GetCount_140241200(pThresholds, nCol);
    int i = 0;
    Row_140241200* pRow = pThresholds->aRows;
    while (nValue >= pRow->aValues[nCol] && i < nCount)
    {
        ++pRow;
        ++i;
    }
    return i;
}
