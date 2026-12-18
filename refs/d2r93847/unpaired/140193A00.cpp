// Sets or clears flag 0x20 on the unit's record from 0x1401518E0, when it has one. Written from the disassembly.

struct D2UnitStrc;

struct sub_0000000140193A00_Record
{
    unsigned int dwFlags;                            // +0x00
};

void* sub_00000001401518E0(D2UnitStrc* pUnit);   // 0x00000001401518E0

// 0x0000000140193A00
void sub_0000000140193A00(D2UnitStrc* pUnit, int bSet)
{
    sub_0000000140193A00_Record* pRecord = static_cast<sub_0000000140193A00_Record*>(sub_00000001401518E0(pUnit));
    if (pRecord)
    {
        if (bSet)
        {
            pRecord->dwFlags |= 0x20;
        }
        else
        {
            pRecord->dwFlags &= ~0x20;
        }
    }
}
