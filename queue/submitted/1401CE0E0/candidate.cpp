typedef unsigned int uint32_t;

struct D2UnitStrc
{
    char unk0x00[0x124];
    uint32_t dwFlagEx;                      // 0x124
};
struct sub_00000001400E7A30_Object;

int sub_0000000140075CF0(D2UnitStrc* pUnit, int nUnused);   // 0x0000000140075CF0
void sub_00000001400E2A20(sub_00000001400E7A30_Object* pObject);   // 0x00000001400E2A20
void sub_00000001400CD890(D2UnitStrc* pUnit, int nValue);   // 0x00000001400CD890
void sub_0000000140143330(D2UnitStrc* pUnit, int nValue, int nExtra);   // 0x0000000140143330
void sub_000000014026BA30(D2UnitStrc* pUnit);   // 0x000000014026BA30
void sub_00000001402570B0(D2UnitStrc* pUnit);   // 0x00000001402570B0

// Clears flag 0x40, runs the three updates when 0x140075CF0 allows it, sets flag 0x80000000, then the two final updates.
// 0x00000001401CE0E0
void sub_00000001401CE0E0(D2UnitStrc* pUnit)
{
    if (pUnit)
        pUnit->dwFlagEx &= ~0x40u;
    if (sub_0000000140075CF0(pUnit, 1))
    {
        sub_00000001400E2A20(reinterpret_cast<sub_00000001400E7A30_Object*>(pUnit));
        sub_00000001400CD890(pUnit, 1);
        sub_0000000140143330(pUnit, 1, 0);
    }
    if (pUnit)
        pUnit->dwFlagEx |= 0x80000000u;
    sub_000000014026BA30(pUnit);
    sub_00000001402570B0(pUnit);
}
