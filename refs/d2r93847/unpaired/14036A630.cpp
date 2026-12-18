// 0x000000014036A630  D2Common\src\Items\Items.cpp
// D2R-only: the type (+0x2E, 0 to 7) of a property in properties.txt; 4 for a layered id, an invalid row or an
// out-of-range type. The table lookup asserts at line 9107.
#include "D2Assert.h"

using Size = unsigned long long;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

struct D2PropertyIdStrc
{
    short nIndex;
    unsigned short nLayer;
};

struct D2PropertiesTxt
{
    unsigned char _unk0x00[0x20];
    short wStat[7];                                  // +0x20
    short nType;                                     // +0x2E
};

struct D2PropertiesVector
{
    D2PropertiesTxt* pData;
    Size nSize;

    D2PropertiesTxt& operator[](Size n);   // 0x0000000140367270
    Size size() const { return nSize; }
};

struct D2DataTablesStrc
{
    unsigned char pad0x000[0x240];
    D2PropertiesVector magicPropCodeTbl;             // +0x240
};

D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
// iblis: differs its definition (0x140300A90, submitted) takes the data flag as unsigned char (it zero-extends cl); unsigned int makes callers zero-extend again (MATCHING_LESSONS)

// 0x000000014036A630
int sub_000000014036A630(unsigned char nDataFlag, D2PropertyIdStrc tProperty)
{
    if (tProperty.nLayer)
    {
        return 4;
    }

    D2DataTablesStrc* dataTable = DATATBLS_GetDataTables(nDataFlag);
    const int idx = tProperty.nIndex;
    if (!(idx >= 0 && size_t(idx) < dataTable->magicPropCodeTbl.size()))
    {
        if ([](...) -> bool
        {
#line 9107 "D2Common\\src\\Items\\Items.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: idx >= 0 && size_t(idx) < dataTable->magicPropCodeTbl.size()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    if (idx >= 0 && size_t(idx) < dataTable->magicPropCodeTbl.size())
    {
        if (dataTable->magicPropCodeTbl[idx].nType >= 0 && dataTable->magicPropCodeTbl[idx].nType < 8)
        {
            return dataTable->magicPropCodeTbl[idx].nType;
        }
    }
    return 4;
}
