#include "D2Assert.h"

struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    unsigned int dwClassId;                 // 0x04
    unsigned int dwUnitId;                  // 0x08
    int dwAnimMode;                         // 0x0C
    char pad10[0x30];
    void* p40;                              // 0x40
    char pad48[0x10];
    int n58;                                // 0x58
    char pad5C[0x1C];
    unsigned char* p78Holder;                    // 0x78  two bytes per mode
};

void* sub_00000001400DF2A0(D2UnitStrc* pUnit, int nMode);   // 0x00000001400DF2A0
void sub_00000001400DF620(D2UnitStrc* pUnit, int nMode);   // 0x00000001400DF620
void sub_00000001400DF760(D2UnitStrc* pUnit, int nMode);   // 0x00000001400DF760

struct Coords_1400E2A20
{
    int aValues[3];

    int Get(int nField) const { return aValues[nField]; }
};

__declspec(noalias) void sub_0000000140293F90(D2UnitStrc* pUnit, unsigned int* pType, unsigned int* pClass, int* pMode);   // 0x0000000140293F90
// iblis: differs this unit's own view of the types; same registers and sizes

// Refreshes a unit's graphics for its current mode: resolves type, class and mode, then prepares the entry by unit type.
// 0x00000001400E2A20
void sub_00000001400E2A20(D2UnitStrc* pUnit, int nMode)
{
    unsigned int nUnitType;
    {
        unsigned int nType;
        unsigned int nClass;
        int nCurrent;
        if (!pUnit)
        {
            nType = 6;
            nCurrent = 0;
            nClass = (unsigned int)-1;
        }
        else
        {
            nType = pUnit->dwUnitType;
            nClass = pUnit->dwClassId;
            if (nType <= 1 && pUnit->p40)
                nCurrent = pUnit->n58;
            else
            {
                // non-original: read through a copy, which leaves its 16 bytes in the frame; the original's frame holds a fifth argument
                // that 0x140293F90 never reads and that link-time code generation dropped.
                Coords_1400E2A20 tCoords = *reinterpret_cast<Coords_1400E2A20*>(&pUnit->dwClassId);
                nCurrent = tCoords.Get(2);
            }
        }
        nMode = nCurrent;
        sub_0000000140293F90(pUnit, &nType, &nClass, &nMode);
        nUnitType = nType;
    }
    switch ((int)nUnitType)
    {
    case 0:
        if (sub_00000001400DF2A0(pUnit, nMode) && pUnit && pUnit->p78Holder)
            pUnit->p78Holder[(unsigned int)nMode * 2ull] = 1;
        return;
    case 1:
        sub_00000001400DF620(pUnit, nMode);
        return;
    case 2:
        sub_00000001400DF760(pUnit, nMode);
        return;
    default:
        D2_ASSERT(false);
        return;
    }
}
