#include "D2Assert.h"

typedef unsigned char uint8_t;

extern "C" void* __cdecl memset(void* pDest, int nValue, size_t nSize);

struct Record_14006CAE0;

struct Linked_14006CB50
{
    char unk0x000[0x104];
    unsigned char aFlags[0x24];             // 0x104
};

struct Holder_1403E5120
{
    char unk0x00[0x18];
    void* pCurrent;                         // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x100 - 0x008];
    Holder_1403E5120* pHolder;              // 0x100
    char unk0x108[0x12C - 0x108];
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x1BD - 0x130];
    uint8_t tableIndex;                     // 0x1BD
};

struct SlotRule_1403E5120
{
    int bAlways;                            // 0x00
    int bNever;                             // 0x04
    int bByFlag;                            // 0x08
};

struct SlotState_1403E5120
{
    int nSlot;                              // 0x00
    int nValue;                             // 0x04
    D2UnitStrc* pUnit;                      // 0x08
    char unk0x10[0x21 - 0x10];
    uint8_t nState;                         // 0x21
    char unk0x22[0x29 - 0x22];
    uint8_t bDone;                          // 0x29
    char unk0x2A[0x30 - 0x2A];
};

extern SlotRule_1403E5120 g_0000000141733660[];   // 0x0000000141733660
extern int g_dwBitMasks[];   // 0x000000014165ABB0

Record_14006CAE0* sub_000000014006CAE0(uint8_t nVersion, int nId);   // 0x000000014006CAE0
Linked_14006CB50* sub_000000014006CB50(uint8_t nVersion, int nIndex);   // 0x000000014006CB50

inline int HasClassFlag_1403E5120(D2UnitStrc* pUnit, int nFlag)
{
    Linked_14006CB50* pLinked = sub_000000014006CB50(pUnit->tableIndex, pUnit->dwClassId);
    if (!pLinked)
        return 0;
    return pLinked->aFlags[nFlag >> 3] & g_dwBitMasks[nFlag & 7];
}

// Starts the state of one of a unit's 16 slots: clears it, then marks it 101 when the slot's rule says it is
// always on, or when the rule goes by the unit's class flags and the class has that slot's flag set; else 100.
// 0x00000001403E5120
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, SlotState_1403E5120* pState)
{
    D2_ASSERT(nSlot < 16);
    D2_ASSERT(pState);
    D2_ASSERT(pUnit);

    if (pUnit->pHolder)
        pUnit->pHolder->pCurrent = nullptr;
    pUnit->dwOwnerGUID = -1;

    memset(pState, 0, sizeof(*pState));
    pState->nSlot = nSlot;
    pState->pUnit = pUnit;

    sub_000000014006CAE0(pUnit->tableIndex, (short)pUnit->dwClassId);

    int nState = 100;
    if (g_0000000141733660[nSlot].bAlways
        || !g_0000000141733660[nSlot].bNever && g_0000000141733660[nSlot].bByFlag && HasClassFlag_1403E5120(pUnit, nSlot))
    {
        nState = 101;
    }
    pState->nState = nState;
    pState->bDone = 0;
}
