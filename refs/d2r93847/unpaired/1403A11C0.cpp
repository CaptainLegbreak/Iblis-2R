// 0x00000001403A11C0  Source/D2Common/DataTbls/MonsterTbls.cpp
// After Iblis-Codex's DATATBLS_LoadSomeMonsterTxts (1.14d); D2R loads per data set.

#include "D2Assert.h"

typedef unsigned long long size_t;

struct D2DataTablesStrc
{
    char _unk0x00[0xD70];
    void* pUnkD70;                                   // +0xD70
    char _unk0xD78[0x8];
    size_t nTreasureClassEx;                         // +0xD80
    char _unk0xD88[0x8];
    char tTreasureClassLinker[0x530];                // +0xD90
    char tMonStatsLinker[1];                         // +0x12C0
};

D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90
// iblis: differs the caller writes into the tables, and zero-extends the data-set byte at the call
void sub_000000014039C160(unsigned char nDataSet, const char* szTable, int nIndex);   // 0x000000014039C160
void sub_0000000140398FE0(unsigned char nDataSet);   // 0x0000000140398FE0
void* sub_0000000140A11FA0(const char* szFile, int nLine);   // 0x0000000140A11FA0
void sub_00000001403A7B30(unsigned char nDataSet);   // 0x00000001403A7B30
void DATATBLS_CompileTreasureClassExTxt(unsigned char nDataSet);   // 0x00000001403A7EA0
void DATATBLS_InitChestTreasureClasses(unsigned char nDataSet);   // 0x00000001403A7890
void DATATBLS_LoadMonUModTxt(unsigned char nDataSet);   // 0x00000001403A0DA0
void sub_000000014039A4D0(unsigned char nDataSet);   // 0x000000014039A4D0
void sub_000000014039C680(unsigned char nDataSet);   // 0x000000014039C680
void sub_0000000140399C90(unsigned char nDataSet);   // 0x0000000140399C90
void DATATBLS_LoadMonSeqTxt(unsigned char nDataSet);   // 0x000000014039D740
void sub_000000014039DB30(unsigned char nDataSet);   // 0x000000014039DB30
void DATATBLS_LoadSuperUniquesTxt(unsigned char nDataSet);   // 0x00000001403A1D10
void sub_000000014039C300(unsigned char nDataSet);   // 0x000000014039C300
void sub_00000001403977A0(unsigned char nDataSet);   // 0x00000001403977A0
void sub_00000001403A1890(unsigned char nDataSet);   // 0x00000001403A1890
void sub_0000000140398A40(unsigned char nDataSet);   // 0x0000000140398A40
void sub_0000000140397370(unsigned char nDataSet);   // 0x0000000140397370
void sub_00000001403A1330(unsigned char nDataSet);   // 0x00000001403A1330
void sub_00000001403A1262_Unknown(unsigned char nDataSet, const char* szColumn, void* pLinker);
void sub_00000001403A12EF_Unknown(unsigned char nDataSet);

// 0x00000001403A11C0
void DATATBLS_LoadSomeMonsterTxts(unsigned char nDataSet)
{
    sub_000000014039C160(nDataSet, "UniquePrefix", 0);
    sub_000000014039C160(nDataSet, "UniqueSuffix", 1);
    sub_000000014039C160(nDataSet, "UniqueAppellation", 2);
    sub_0000000140398FE0(nDataSet);

    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nDataSet);
#line 1521 "D2Common\\src\\DataTbls\\MonsterTbls.cpp"
    pTables->pUnkD70 = sub_0000000140A11FA0(__FILE__, __LINE__);
    sub_00000001403A7B30(nDataSet);
    DATATBLS_CompileTreasureClassExTxt(nDataSet);
    DATATBLS_InitChestTreasureClasses(nDataSet);
    sub_00000001403A1262_Unknown(nDataSet, "tccode", pTables->tTreasureClassLinker);
#line 1531 "D2Common\\src\\DataTbls\\MonsterTbls.cpp"
    D2_ASSERT(pTables->nTreasureClassEx < 0xFFFF);

    DATATBLS_LoadMonUModTxt(nDataSet);
    sub_000000014039A4D0(nDataSet);
    sub_000000014039C680(nDataSet);
    sub_0000000140399C90(nDataSet);
    DATATBLS_LoadMonSeqTxt(nDataSet);
    sub_000000014039DB30(nDataSet);
    DATATBLS_LoadSuperUniquesTxt(nDataSet);
    sub_000000014039C300(nDataSet);
    sub_00000001403977A0(nDataSet);
    sub_00000001403A1890(nDataSet);
    sub_0000000140398A40(nDataSet);
    sub_00000001403A12EF_Unknown(nDataSet);
    sub_0000000140397370(nDataSet);
    sub_00000001403A1330(nDataSet);
    sub_00000001403A1262_Unknown(nDataSet, "moncode", DATATBLS_GetDataTables(nDataSet)->tMonStatsLinker);
}
