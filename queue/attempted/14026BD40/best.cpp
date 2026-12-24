// DATATBLS_InitChestTreasureClasses (MonsterTbls.cpp). Iblis-Codex's 1.14d body (0x0065A2C0, credit Codex) is the
// inner loops; in D2R it is per data-table version and also builds the linker, compiles TreasureClassEx.txt and
// indexes "tccode". The chest table is, per difficulty, a std::vector of 3 pointers per act, sized to the act count.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2TreasureClassExStrc
{
    char unk0x00[0x50];
};

typedef D2TreasureClassExStrc* D2ChestTreasureClassesStrc[3];

struct D2ChestTreasureClassVectorStrc
{
    D2ChestTreasureClassesStrc* pFirst;     // 0x00
    char unk0x08[0x90 - 0x08];
};

struct D2DataTablesStrc
{
    char unk0x00[0x108];
    int nActs;                              // 0x108
    char unk0x10C[0xDA8 - 0x10C];
    void* pTreasureClassExLinker;           // 0xDA8
    D2TreasureClassExStrc* pTreasureClassEx; // 0xDB0
    unsigned __int64 nTreasureClassEx;      // 0xDB8
    char unk0xDC0[0xDC8 - 0xDC0];
    char pTreasureClassExIndex[0x18];       // 0xDC8
    D2ChestTreasureClassVectorStrc pChestTreasureClasses[3]; // 0xDE0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

void* sub_0000000140761F90();   // 0x0000000140761F90
void sub_000000014026A8F0(uint8_t nVersion);   // 0x000000014026A8F0
void DATATBLS_CompileTreasureClassExTxt(uint8_t nVersion);   // 0x000000014026B3F0
void sub_0000000140274E30(D2ChestTreasureClassVectorStrc* pVector, unsigned __int64 nSize);   // 0x0000000140274E30
void sub_0000000140B57420(char* szDest, unsigned __int64 nSize, const char* szFormat, ...);   // 0x0000000140B57420
int sub_00000001407622C0(void* pLinker, const char* szName);   // 0x00000001407622C0
void sub_00000001401FC080(uint8_t nVersion, const char* szColumn, void* pIndex);   // 0x00000001401FC080
extern D2DataTablesSlotStrc g_0000000141D259C0[];   // 0x0000000141D259C0
extern const char* const gaszDifficultySuffixes[3];   // 0x0000000141640028
extern const char* const gaszChestNames[3];   // 0x00000001416401F0

inline D2DataTablesSlotStrc* DATATBLS_GetDataTablesSlot(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return &g_0000000141D259C0[nVersion];
}

// 0x000000014026BD40
void DATATBLS_InitChestTreasureClasses(uint8_t nVersion)
{
    char szName[0x100];

    D2DataTablesSlotStrc* pSlot = DATATBLS_GetDataTablesSlot(nVersion);
    D2DataTablesStrc* pDataTables = pSlot->pDataTables;
    pDataTables->pTreasureClassExLinker = sub_0000000140761F90();
    sub_000000014026A8F0(nVersion);
    DATATBLS_CompileTreasureClassExTxt(nVersion);

    D2ChestTreasureClassVectorStrc* pVector = pSlot->pDataTables->pChestTreasureClasses;
    for (int nDifficulty = 0; nDifficulty < 3; ++nDifficulty, ++pVector)
    {
        sub_0000000140274E30(pVector, pSlot->pDataTables->nActs);
        for (int nAct = 0; nAct < pSlot->pDataTables->nActs; ++nAct)
        {
            for (int i = 0; i < 3; ++i)
            {
                sub_0000000140B57420(szName, sizeof(szName), "Act %d%s Chest %s", nAct + 1, gaszDifficultySuffixes[nDifficulty], gaszChestNames[i]);

                D2DataTablesStrc* pTables = pSlot->pDataTables;
                const int nId = sub_00000001407622C0(pTables->pTreasureClassExLinker, szName);
                pVector->pFirst[nAct][i] = nId >= 0 ? &pTables->pTreasureClassEx[nId] : nullptr;
            }
        }
    }

    sub_00000001401FC080(nVersion, "tccode", pDataTables->pTreasureClassExIndex);
    D2_ASSERT(pDataTables->nTreasureClassEx < 0xFFFF);
}
