#include "D2Assert.h"
struct ActCof_1400CBD10
{
    char pad00[0x28];
    char szName[0x64];                      // 0x28
};
struct D2DataTablesStrc
{
    char pad000[0x100];
    ActCof_1400CBD10* pActs;                       // 0x100
    unsigned long long nActs;               // 0x108
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
int sub_00000001400B2540(char*, const char*, ...);   // 0x00000001400B2540
void* sub_00000001400C6860(void* pUnread, const char* szPath);   // 0x00000001400C6860
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet)
{
    D2_ASSERT(nDataSet >= 1 && nDataSet <= 3);
    return g_aDataTables[nDataSet].pDataTables;
}

// The animation file that every unit of an act shares.
// 0x00000001400CBD10
void* sub_00000001400CBD10(unsigned char nVersion, unsigned char nAct)
{
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);
    if (!pTables)
        sub_0000000140B57020("COF", 4, "<>", 0, "GFXCreateCommonActCofHash: DataTablesGetGameModeTable returned null");
    const unsigned long long nActs = pTables->nActs;
    if (nAct >= nActs)
        sub_0000000140B57020("COF", 4, "<>", 0, "GFXCreateCommonActCofHash: bAct (%u) is out of bounds for actDataTbl (size: %u)", nAct, static_cast<unsigned int>(nActs));
    if (!pTables->pActs[nAct].szName[0])
        sub_0000000140B57020("COF", 4, "<>", 0, "GFXCreateCommonActCofHash: commonActCof is empty for bAct %u", nAct);
    char szPath[0x110];
    sub_00000001400B2540(szPath, "%s\\%s.d2", "data\\global", pTables->pActs[nAct].szName);
    return sub_00000001400C6860(nullptr, szPath);
}
