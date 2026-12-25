#include "D2Assert.h"
struct D2UnitStrc
{
    char pad000[0x1BD];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Record_140180910
{
    char pad00[0x1E];
    unsigned short nGroup;                  // 0x1E
};
struct D2DataTablesStrc
{
    char pad000[0x298];
    int nStates;                            // 0x298
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnk; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
unsigned int sub_0000000140255660(D2UnitStrc* pUnit, int nState);   // 0x0000000140255660
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Whether the unit has another state of the same group as this one.
// 0x000000014043FA30
int sub_000000014043FA30(D2UnitStrc* pUnit, int nState)
{
    const unsigned char nVersion = !pUnit ? 0 : pUnit->nItemsTxtVersion;
    Record_140180910* pRecord = sub_0000000140180910(nVersion, nState);
    if (!pRecord)
        return 0;
    const unsigned short nGroup = pRecord->nGroup;
    if (!nGroup)
        return 0;
    int nResult = 0;
    const int nStates = DATATBLS_GetDataTables(nVersion)->nStates;
    for (int i = 0; i < nStates; ++i)
    {
        if (i != nState && sub_0000000140180910(nVersion, i)->nGroup == nGroup)
        {
            if (sub_0000000140255660(pUnit, i))
                nResult = 1;
        }
    }
    return nResult;
}
