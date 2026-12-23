#include <cstdint>

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
};

struct Record_140456A10
{
    char unk0x00[0xA2];
    short nId;                              // 0xA2
};

// The remaining uses of an effect: a count, two values for the check, and the record it belongs to.
struct Charges_140456A10
{
    int nCount;                             // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    char pad0C[4];
    Record_140456A10* pRecord;                  // 0x10
};

struct Context_140456A10
{
    void* pGame;                            // 0x00
    void* p08;                              // 0x08
    char pad10[8];
    Charges_140456A10* pCharges;            // 0x18
};

uint32_t sub_000000014029D380(D2UnitStrc* pUnit, int nIndex);   // 0x000000014029D380
int sub_0000000140456180(void* pGame, void* p08, int n04, int n08);   // 0x0000000140456180
void sub_0000000140456710(void* pGame, void* p08, D2UnitStrc* pUnit, Charges_140456A10* pCharges);   // 0x0000000140456710

// Applies one charge to a monster: needs a charge left, the monster not already matching the record's id
// (0x14029D380) and 0x140456180's check to pass; then applies it (0x140456710) and uses up a charge. True if applied.
// 0x0000000140456A10
int sub_0000000140456A10(Context_140456A10* pContext, D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return 0;
    Charges_140456A10* pCharges = pContext->pCharges;
    if (pCharges->nCount <= 0)
        return 0;
    if (sub_000000014029D380(pUnit, pCharges->pRecord->nId))
        return 0;
    if (!sub_0000000140456180(pContext->pGame, pContext->p08, pCharges->n04, pCharges->n08))
        return 0;
    sub_0000000140456710(pContext->pGame, pContext->p08, pUnit, pCharges);
    --pCharges->nCount;
    return 1;
}
