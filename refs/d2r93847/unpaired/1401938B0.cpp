// Sets or clears flag 0x10 on the unit's record from 0x1401518E0, when it has one. Written from the disassembly.

struct D2UnitStrc;

struct sub_00000001401938B0_Record
{
    unsigned int dwFlags;                            // +0x00
};

void* sub_00000001401518E0(D2UnitStrc* pUnit);   // 0x00000001401518E0

// 0x00000001401938B0
void sub_00000001401938B0(D2UnitStrc* pUnit, int bSet)
{
    sub_00000001401938B0_Record* pRecord = static_cast<sub_00000001401938B0_Record*>(sub_00000001401518E0(pUnit));
    if (pRecord)
    {
        if (bSet)
        {
            pRecord->dwFlags |= 0x10;
        }
        else
        {
            pRecord->dwFlags &= ~0x10;
        }
    }
}
