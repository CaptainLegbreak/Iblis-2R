#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Linked_140067150
{
    char aData0[0xF0];
    uint8_t aModes[0x128 - 0xF0];           // 0xF0: one bit per mode
};
Linked_140067150* sub_0000000140067150(uint8_t nVersion, int nIndex);   // 0x0000000140067150
extern int g_dwBitMasks[];   // 0x0000000141578EC0

struct Owner_1400C7EA0
{
    char aSlots[0x30];
    void* pCurrent;                         // 0x30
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
    Owner_1400C7EA0* pOwner;                // 0x78
    char pad80[0x1BD - 0x80];
    uint8_t tableIndex;                        // 0x1BD
};
struct sub_00000001400CAC80_Object;
void sub_00000001400CAC80(sub_00000001400CAC80_Object* pObject);   // 0x00000001400CAC80
struct Coords_1400C7EA0
{
    int aValues[3];

    int Get(int nField) const { return aValues[nField]; }
};

__declspec(noalias) void sub_000000014024CFD0(Unit*, unsigned*, unsigned*, int*);   // 0x000000014024CFD0
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001400C7D60(Unit* pUnit, int nMode);   // 0x00000001400C7D60

inline int HasMode(const Linked_140067150* p, int nBit) { if (!p) return 0; return p->aModes[nBit >> 3] & g_dwBitMasks[nBit & 7]; }

// Starts the unit's mode when its class has that mode (14 keeps the current one); mode 12 first clears the
// owner's current entry and its slots.
// 0x00000001400C7EA0
void sub_00000001400C7EA0(Unit* unit, int nMode, unsigned classId, int mode)
{
    unsigned type;
    if (!unit)
    {
        type = 6;
        classId = (unsigned)-1;
        mode = 0;
    }
    else
    {
        type = unit->type;
        classId = unit->classId;
        if (type <= 1 && unit->animation)
            mode = unit->storedMode;
        else
        {
            // non-original: read through a copy, which leaves its 16 bytes in the frame; the original's frame holds a fifth argument
            // that 0x14024CFD0 never reads and that link-time code generation dropped.
            Coords_1400C7EA0 tCoords = *reinterpret_cast<Coords_1400C7EA0*>(&unit->classId);
            mode = tCoords.Get(2);
        }
    }
    sub_000000014024CFD0(unit, &type, &classId, &mode);
    const uint8_t nVersion = unit ? unit->tableIndex : 0;
    if (nMode == 14)
        nMode = mode;
    Linked_140067150* pRecord = sub_0000000140067150(nVersion, classId);
    if (!pRecord || !HasMode(pRecord, nMode))
        return;
    if (nMode == 12)
    {
        D2_ASSERT(unit && unit->pOwner);
        unit->pOwner->pCurrent = nullptr;
        sub_00000001400CAC80((sub_00000001400CAC80_Object*)unit);
        sub_00000001400C7D60(unit, nMode);
        return;
    }
    sub_00000001400C7D60(unit, nMode == 14 ? mode : nMode);
}
