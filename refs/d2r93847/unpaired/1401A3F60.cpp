// 0x00000001401A3F60  Source/D2Client/Unit/Monster.cpp
// Adapted from Iblis-Codex's MONSTER_SetMonsterLight (1.14d, Source/D2Client/Unit/Monster.cpp).

#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2GfxLightStrc;

struct D2MonStatsTxt
{
    char _unk0x00[0x87];
    unsigned char nAlign;                            // +0x87
};

struct D2MonStats2Txt
{
    char _unk0x00[0x11E];
    unsigned char nLightRadius;                      // +0x11E
    unsigned char nLight_R;                          // +0x11F
    unsigned char nLight_G;                          // +0x120
    unsigned char nLight_B;                          // +0x121
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400976E0
const D2MonStats2Txt* DATATBLS_GetMonStats2TxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400975B0
unsigned char MONSTERS_GetMaximalLightRadius(D2UnitStrc* pUnit);   // 0x00000001403AE800
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
int sub_0000000140232E40(int nIndex);   // 0x0000000140232E40
int sub_000000014034F8D0(D2UnitStrc* pUnit);   // 0x000000014034F8D0
D2GfxLightStrc* DLIGHTMAP_MakeLightEntry(D2UnitStrc* pUnit, int nArg, int nRadius, unsigned char nIntensity, unsigned char nRed, unsigned char nGreen, unsigned char nBlue);   // 0x00000001400E28E0
D2GfxLightStrc* sub_000000014034A580(D2UnitStrc* pUnit);   // 0x000000014034A580
void CUNIT_FreeLight(D2UnitStrc* pUnit);   // 0x0000000140099E80
void sub_000000014034E550(D2UnitStrc* pUnit, D2GfxLightStrc* pLight);   // 0x000000014034E550
void CUNIT_SetStartLight(D2UnitStrc* pUnit, int nLight);   // 0x000000014009B350

// 0x00000001401A3F60
void MONSTER_SetMonsterLight(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
    {
        return;
    }

    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
#line 251 "D2Client\\src\\Unit\\Monster.cpp"
    const D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord(nDataSet, UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__));
    if (!pMonStatsTxtRecord)
    {
        return;
    }

#line 256 "D2Client\\src\\Unit\\Monster.cpp"
    const D2MonStats2Txt* pMonStats2TxtRecord = DATATBLS_GetMonStats2TxtRecord(nDataSet, UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__));
    if (!pMonStats2TxtRecord)
    {
        return;
    }

    unsigned char nLight = MONSTERS_GetMaximalLightRadius(pUnit);
    if (nLight < pMonStats2TxtRecord->nLightRadius)
    {
        nLight = pMonStats2TxtRecord->nLightRadius;
    }

    if (DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit)) == 8 && sub_0000000140232E40(1) && !sub_000000014034F8D0(pUnit)
        && pMonStatsTxtRecord->nAlign != 1 && pMonStatsTxtRecord->nAlign != 2)
    {
        nLight = 3;
    }
    else if (!nLight)
    {
        return;
    }

    D2GfxLightStrc* pLight = DLIGHTMAP_MakeLightEntry(pUnit, 0, nLight, 0xFF, pMonStats2TxtRecord->nLight_R, pMonStats2TxtRecord->nLight_G, pMonStats2TxtRecord->nLight_B);
    if (sub_000000014034A580(pUnit))
    {
        CUNIT_FreeLight(pUnit);
    }

    sub_000000014034E550(pUnit, pLight);
    CUNIT_SetStartLight(pUnit, nLight);
}
