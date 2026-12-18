// 0x00000001401CB3C0  Source/D2Client/Unit/Object.cpp
// Based on Iblis-Codex OBJECT_ReleaseObjectUnit (Source/D2Client/UNIT/Object.cpp): frees the object's graphics, and in
// an act also its collision path, its room link and its light, then its object data (FOG_Free through the allocator).
struct D2ObjectDataStrc;
struct DamageAllocator;
struct D2DrlgActStrc;

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct D2UnitStrc
{
    char _unk0x00[0x10];
    D2ObjectDataStrc* pObjectData;                   // +0x10
};

extern D2DrlgActStrc* gpGlobal_007A0634;   // 0x0000000142A233B0

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0
void sub_0000000140153010(D2UnitStrc* pUnit);   // 0x0000000140153010
void sub_0000000140348B00(D2UnitStrc* pUnit);   // 0x0000000140348B00
void UNITROOM_RemoveUnitFromRoom(D2UnitStrc* hUnit);   // 0x000000014038EFE0
void sub_0000000140099E80(D2UnitStrc* pUnit);   // 0x0000000140099E80

// 0x00000001401CB3C0
void OBJECT_ReleaseObjectUnit(D2UnitStrc* pUnit)
{
    sub_0000000140153010(pUnit);
    if (gpGlobal_007A0634)
    {
        sub_0000000140348B00(pUnit);
        UNITROOM_RemoveUnitFromRoom(pUnit);
        sub_0000000140099E80(pUnit);
    }

    DamageAllocator* pAllocator = FOG_GetAllocator();
    pAllocator->pVTable->pfFree(pAllocator, pUnit->pObjectData);
}
