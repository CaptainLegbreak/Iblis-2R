#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Linked_140067150
{
    char aData0[0xF0];
    uint8_t aModes[0x128 - 0xF0];           // 0xF0: one bit per mode
};
Linked_140067150* sub_0000000140067150(uint8_t nVersion, int nIndex);   // 0x0000000140067150
extern const int g_dwBitMasks[];   // 0x0000000141578EC0

struct ModeSlot_1400C7D60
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
    ModeSlot_1400C7D60* pModeSlots;         // 0x78
    char pad80[0x1BD - 0x80];
    uint8_t tableIndex;                        // 0x1BD
};

void sub_000000014024CFD0(Unit* pUnit, int* pType, int* pClassId, int* pMode, int nUnused);   // 0x000000014024CFD0
// iblis: differs this unit's own view of the unit
void* sub_00000001400C7B00(Unit* pUnit, int nMode);   // 0x00000001400C7B00
// iblis: differs this unit's own view of the unit

inline int HasMode(const Linked_140067150* p, int nBit) { if (!p) return 0; return p->aModes[nBit >> 3] & g_dwBitMasks[nBit & 7]; }

// Loads the unit's mode once: asserts that its class has the mode, then, unless the mode's slot is already marked,
// loads it (0x1400C7B00) and marks the slot. Returns whether the mode is loaded now.
// 0x00000001400C7D60
int sub_00000001400C7D60(Unit* unit, int nMode)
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
    sub_000000014024CFD0(unit, &type, &classId, &mode, 0);
    const uint8_t nVersion = unit ? unit->tableIndex : 0;
    Linked_140067150* pRecord = sub_0000000140067150(nVersion, classId);
    D2_ASSERT(HasMode(pRecord, nMode));
    if (unit && unit->pModeSlots && unit->pModeSlots[(unsigned)nMode].bStarted)
        return 0;
    if (!sub_00000001400C7B00(unit, nMode))
        return 0;
    if (unit && unit->pModeSlots)
        unit->pModeSlots[(unsigned)nMode].bStarted = true;
    return 1;
}
