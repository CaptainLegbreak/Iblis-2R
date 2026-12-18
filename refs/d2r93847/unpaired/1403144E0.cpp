// 0x00000001403144E0  data tables lookup
// D2R-only: looks a code up in a data table's linker (+0x1318, 0x140A121F0) and returns its row as a byte when it is
// a valid row (positive and below the table's record count at +0x1308, narrowed to int), else 0.
#include "D2Assert.h"

struct D2TxtLinkStrc;

struct D2DataTablesStrc
{
    char _unk0x0000[0x1308];
    unsigned long long nUnk1308Records;              // +0x1308
    char _unk0x1310[0x8];
    D2TxtLinkStrc* pUnk1318Linker;                   // +0x1318
};

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
// iblis: differs its definition (0x140300A90, submitted) takes the data flag as unsigned char (it zero-extends cl); unsigned int makes callers zero-extend again (MATCHING_LESSONS)
int sub_0000000140A121F0(D2TxtLinkStrc* pLinker, const char* szCode, int nArg);   // 0x0000000140A121F0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x00000001403144E0
unsigned char sub_00000001403144E0(unsigned char nDataSet, const char* szCode)
{
    const int nRow = sub_0000000140A121F0(DATATBLS_GetDataTables(nDataSet)->pUnk1318Linker, szCode, 0);
    if (nRow > 0 && nRow < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nUnk1308Records))
    {
        return (unsigned char)nRow;
    }

    return 0;
}
