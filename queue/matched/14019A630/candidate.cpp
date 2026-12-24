struct Unit
{
    int type;                         // 0x00
    char unk0x04[0x0C - 0x04];
    int mode;                         // 0x0C
    char unk0x10[0x124 - 0x10];
    unsigned int flags;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
};

// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
extern int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
inline int CLIENT_GetInputMode() { return g_0000000141DEBBA8; }
bool sub_000000014013BFC0();   // 0x000000014013BFC0

// Whether the unit is dying (mode 0) or dead (nDeadMode).
inline bool IsDead_14019A630(Unit* pUnit, int nDeadMode)
{
    return !pUnit->mode || pUnit->mode == nDeadMode;
}

struct Panel_14019A630;
struct Widget;
void sub_000000014019AF50(Widget* pPanel, int nIndex, unsigned char bFlag);   // 0x000000014019AF50

extern unsigned char g_0000000141C79061;   // 0x0000000141C79061

struct Panel_14019A630
{
    char unk0x000[0x5C4];
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8
};

// The parameter is a small class of its own: that decides which register it is kept in.
struct Slot_14019A630
{
    long long nSlot;
    Slot_14019A630(long long nSlotIn) : nSlot(nSlotIn) {}
};

// Acts on entry nIndex for the panel's unit when that unit is there, alive and usable, and the game is not in state 5.
// 0x000000014019A630
void sub_000000014019A630(Panel_14019A630* pPanel, Slot_14019A630 tSlot)
// nSlot arrives as a full register; its low half is the belt index
{
    Unit* pUnit = nullptr;
    if (pPanel->nUnitId != -1 || pPanel->nUnitType != 6)
        pUnit = CLIENT_FindUnit(pPanel->nUnitId, pPanel->nUnitType);
    if (g_0000000141C79061 || !pUnit || (pUnit->flags & 0x10000))
        return;
    switch (pUnit->type)
    {
    case 0:
        if (IsDead_14019A630(pUnit, 0x11))
            return;
        break;
    case 1:
        if (IsDead_14019A630(pUnit, 0xC))
            return;
        break;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return;
        break;
    }
    const int nIndex = (int)tSlot.nSlot;
    if (CLIENT_GetInputMode() == 5 || nIndex < 0)
        return;
    sub_000000014019AF50((Widget*)pPanel, nIndex, sub_000000014013BFC0());
}
