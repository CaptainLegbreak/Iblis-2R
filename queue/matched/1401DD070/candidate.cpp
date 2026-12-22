struct Unit
{
    int type;                         // 0x00
    char unk0x04[0x0C - 0x04];
    int mode;                         // 0x0C
    char unk0x10[0x124 - 0x10];
    unsigned int flags;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
};

Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
int sub_000000014015FE80();   // 0x000000014015FE80
bool sub_000000014016A2B0();   // 0x000000014016A2B0

// Whether the unit is dying (mode 0) or dead (nDeadMode).
inline bool IsDead_1401DD070(Unit* pUnit, int nDeadMode)
{
    return !pUnit->mode || pUnit->mode == nDeadMode;
}

struct Panel_1401DD070;
struct Widget;
void sub_00000001401DD9A0(Widget* pPanel, int nIndex, unsigned char bFlag);   // 0x00000001401DD9A0

extern unsigned char g_0000000141D6826D;   // 0x0000000141D6826D

struct Panel_1401DD070
{
    char unk0x000[0x5C4];
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8
};

// The parameter is a small class of its own: that decides which register it is kept in.
struct Slot_1401DD070
{
    long long nSlot;
    Slot_1401DD070(long long nSlotIn) : nSlot(nSlotIn) {}
};

// Acts on entry nIndex for the panel's unit when that unit is there, alive and usable, and the game is not in state 5.
// 0x00000001401DD070
void sub_00000001401DD070(Panel_1401DD070* pPanel, Slot_1401DD070 tSlot)
// nSlot arrives as a full register; its low half is the belt index
{
    Unit* pUnit = nullptr;
    if (pPanel->nUnitId != -1 || pPanel->nUnitType != 6)
        pUnit = sub_000000014006DD30(pPanel->nUnitId, pPanel->nUnitType);
    if (g_0000000141D6826D || !pUnit || (pUnit->flags & 0x10000))
        return;
    switch (pUnit->type)
    {
    case 0:
        if (IsDead_1401DD070(pUnit, 0x11))
            return;
        break;
    case 1:
        if (IsDead_1401DD070(pUnit, 0xC))
            return;
        break;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return;
        break;
    }
    const int nIndex = (int)tSlot.nSlot;
    if (sub_000000014015FE80() == 5 || nIndex < 0)
        return;
    sub_00000001401DD9A0((Widget*)pPanel, nIndex, sub_000000014016A2B0());
}
