#include <cstdint>

struct D2UnitStrc;

struct D2RecordStrc
{
    char unk0x00[0xA0];
    short nId;                              // 0xA0
};

struct D2SearchStrc
{
    D2UnitStrc* pFound;                     // 0x00
    D2RecordStrc* pRecord;                  // 0x08
};

uint32_t sub_000000014029D380(D2UnitStrc* pUnit, int nIndex);   // 0x000000014029D380

// 0x00000001404B1DC0
void sub_00000001404B1DC0(void* pGame, D2UnitStrc* pUnit, D2SearchStrc* pSearch)
{
    if (!pUnit)
        return;

    if (!pSearch->pFound && !sub_000000014029D380(pUnit, pSearch->pRecord->nId))
        pSearch->pFound = pUnit;
}
