#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Linked_14006CB50
{
    char aData0[0xF0];
    uint8_t aModes[0x128 - 0xF0];           // 0xF0: one bit per mode
};
Linked_14006CB50* sub_000000014006CB50(uint8_t nVersion, int nIndex);   // 0x000000014006CB50
extern const int g_dwBitMasks[];   // 0x000000014165ABB0

struct Owner_1400DF620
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
    Owner_1400DF620* pOwner;                // 0x78
    char pad80[0x1BD - 0x80];
    uint8_t tableIndex;                        // 0x1BD
};
struct sub_00000001400E22F0_Object;
void sub_00000001400E22F0(sub_00000001400E22F0_Object* pObject);   // 0x00000001400E22F0
struct Coords_1400DF620
{
    int aValues[3];

    int Get(int nField) const { return aValues[nField]; }
};

__declspec(noalias) void sub_0000000140293F90(Unit*, unsigned*, unsigned*, int*);   // 0x0000000140293F90
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001400DF4E0(Unit* pUnit, int nMode);   // 0x00000001400DF4E0

inline int HasMode(const Linked_14006CB50* p, int nBit) { if (!p) return 0; return p->aModes[nBit >> 3] & g_dwBitMasks[nBit & 7]; }

// Starts the unit's mode when its class has that mode (14 keeps the current one); mode 12 first clears the
// owner's current entry and its slots.
// 0x00000001400DF620
void sub_00000001400DF620(Unit* unit, int nMode, unsigned classId, int mode)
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
            // that 0x140293F90 never reads and that link-time code generation dropped.
            Coords_1400DF620 tCoords = *reinterpret_cast<Coords_1400DF620*>(&unit->classId);
            mode = tCoords.Get(2);
        }
    }
    sub_0000000140293F90(unit, &type, &classId, &mode);
    const uint8_t nVersion = unit ? unit->tableIndex : 0;
    if (nMode == 14)
        nMode = mode;
    Linked_14006CB50* pRecord = sub_000000014006CB50(nVersion, classId);
    if (!pRecord || !HasMode(pRecord, nMode))
        return;
    if (nMode == 12)
    {
        D2_ASSERT(unit && unit->pOwner);
        unit->pOwner->pCurrent = nullptr;
        sub_00000001400E22F0((sub_00000001400E22F0_Object*)unit);
        sub_00000001400DF4E0(unit, nMode);
        return;
    }
    sub_00000001400DF4E0(unit, nMode == 14 ? mode : nMode);
}
