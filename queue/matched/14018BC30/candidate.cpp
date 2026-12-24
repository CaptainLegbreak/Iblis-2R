typedef unsigned int uint32_t;

struct D2UnitStrc
{
    char unk0x00[0x124];
    uint32_t dwFlagEx;                      // 0x124
};
struct sub_00000001400D03A0_Object;

int sub_000000014006C1A0(D2UnitStrc* pUnit, int nUnused);   // 0x000000014006C1A0
void sub_00000001400CB3B0(sub_00000001400D03A0_Object* pObject);   // 0x00000001400CB3B0
void sub_00000001400B6300(D2UnitStrc* pUnit, int nValue);   // 0x00000001400B6300
void sub_000000014011DF10(D2UnitStrc* pUnit, int nValue, int nExtra);   // 0x000000014011DF10
void sub_0000000140224BB0(D2UnitStrc* pUnit);   // 0x0000000140224BB0
void sub_0000000140210750(D2UnitStrc* pUnit);   // 0x0000000140210750

// Clears flag 0x40, runs the three updates when 0x14006C1A0 allows it, sets flag 0x80000000, then the two final updates.
// 0x000000014018BC30
void sub_000000014018BC30(D2UnitStrc* pUnit)
{
    if (pUnit)
        pUnit->dwFlagEx &= ~0x40u;
    if (sub_000000014006C1A0(pUnit, 1))
    {
        sub_00000001400CB3B0(reinterpret_cast<sub_00000001400D03A0_Object*>(pUnit));
        sub_00000001400B6300(pUnit, 1);
        sub_000000014011DF10(pUnit, 1, 0);
    }
    if (pUnit)
        pUnit->dwFlagEx |= 0x80000000u;
    sub_0000000140224BB0(pUnit);
    sub_0000000140210750(pUnit);
}
