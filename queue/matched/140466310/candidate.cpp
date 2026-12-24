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

uint32_t sub_0000000140255660(D2UnitStrc* pUnit, int nIndex);   // 0x0000000140255660

// 0x0000000140466310
void sub_0000000140466310(void* pGame, D2UnitStrc* pUnit, D2SearchStrc* pSearch)
{
    if (!pUnit)
        return;

    if (!pSearch->pFound && !sub_0000000140255660(pUnit, pSearch->pRecord->nId))
        pSearch->pFound = pUnit;
}
