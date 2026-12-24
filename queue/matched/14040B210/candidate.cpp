#include <cstdint>

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
};

struct Record_14040B210
{
    char unk0x00[0xA2];
    short nId;                              // 0xA2
};

// The remaining uses of an effect: a count, two values for the check, and the record it belongs to.
struct Charges_14040B210
{
    int nCount;                             // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    char pad0C[4];
    Record_14040B210* pRecord;                  // 0x10
};

struct Context_14040B210
{
    void* pGame;                            // 0x00
    void* p08;                              // 0x08
    char pad10[8];
    Charges_14040B210* pCharges;            // 0x18
};

uint32_t sub_0000000140255660(D2UnitStrc* pUnit, int nIndex);   // 0x0000000140255660
int sub_000000014040A980(void* pGame, void* p08, int n04, int n08);   // 0x000000014040A980
void sub_000000014040AF10(void* pGame, void* p08, D2UnitStrc* pUnit, Charges_14040B210* pCharges);   // 0x000000014040AF10

// Applies one charge to a monster: needs a charge left, the monster not already matching the record's id
// (0x140255660) and 0x14040A980's check to pass; then applies it (0x14040AF10) and uses up a charge. True if applied.
// 0x000000014040B210
int sub_000000014040B210(Context_14040B210* pContext, D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return 0;
    Charges_14040B210* pCharges = pContext->pCharges;
    if (pCharges->nCount <= 0)
        return 0;
    if (sub_0000000140255660(pUnit, pCharges->pRecord->nId))
        return 0;
    if (!sub_000000014040A980(pContext->pGame, pContext->p08, pCharges->n04, pCharges->n08))
        return 0;
    sub_000000014040AF10(pContext->pGame, pContext->p08, pUnit, pCharges);
    --pCharges->nCount;
    return 1;
}
