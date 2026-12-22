#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Linked_14006CB50
{
    char aData0[0xF0];
    uint8_t aModes[0x128 - 0xF0];           // 0xF0: one bit per mode
};
Linked_14006CB50* sub_000000014006CB50(uint8_t nVersion, int nIndex);   // 0x000000014006CB50
extern const int g_dwBitMasks[];   // 0x000000014165ABB0

struct ModeSlot_1400DF4E0
{
    bool bStarted;                          // 0x00
    char pad01;
};
struct Unit
{
    int type;                               // 0x00
    int classId;                            // 0x04
    char pad08[4];
    int mode;                               // 0x0C
    char pad10[0x40 - 0x10];
    void* animation;                        // 0x40
    char pad48[0x58 - 0x48];
    int storedMode;                         // 0x58
    char pad5C[0x78 - 0x5C];
    ModeSlot_1400DF4E0* pModeSlots;         // 0x78
    char pad80[0x1BD - 0x80];
    uint8_t tableIndex;                        // 0x1BD
};

void sub_0000000140293F90(Unit* pUnit, int* pType, int* pClassId, int* pMode, int nUnused);   // 0x0000000140293F90
// iblis: differs this unit's own view of the unit
void* sub_00000001400DF2A0(Unit* pUnit, int nMode);   // 0x00000001400DF2A0
// iblis: differs this unit's own view of the unit

inline int HasMode(const Linked_14006CB50* p, int nBit) { if (!p) return 0; return p->aModes[nBit >> 3] & g_dwBitMasks[nBit & 7]; }

// Loads the unit's mode once: asserts that its class has the mode, then, unless the mode's slot is already marked,
// loads it (0x1400DF2A0) and marks the slot. Returns whether the mode is loaded now.
// 0x00000001400DF4E0
int sub_00000001400DF4E0(Unit* unit, int nMode)
{
    int type;
    int classId;
    int mode;
    if (!unit)
    {
        type = 6;
        classId = -1;
        mode = 0;
    }
    else
    {
        type = unit->type;
        classId = unit->classId;
        if ((unsigned)type <= 1 && unit->animation)
            mode = unit->storedMode;
        else
            mode = unit->mode;
    }
    sub_0000000140293F90(unit, &type, &classId, &mode, 0);
    const uint8_t nVersion = unit ? unit->tableIndex : 0;
    Linked_14006CB50* pRecord = sub_000000014006CB50(nVersion, classId);
    D2_ASSERT(HasMode(pRecord, nMode));
    if (unit && unit->pModeSlots && unit->pModeSlots[(unsigned)nMode].bStarted)
        return 0;
    if (!sub_00000001400DF2A0(unit, nMode))
        return 0;
    if (unit && unit->pModeSlots)
        unit->pModeSlots[(unsigned)nMode].bStarted = true;
    return 1;
}
