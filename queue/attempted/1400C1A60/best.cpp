// A unit's placement step: reads the point's screen position, clears the pending slot when its type is locked, picks
// the cursor mode from the type's table entry and draws it, then optionally finishes the slot.
struct Pending_1400E98D0 {bool bEnabled;char pad01[3];int nType;unsigned int nUnitId;int unknown0C;};
extern Pending_1400E98D0 g_0000000141D22FE0[]; // 0x0000000141D22FE0
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
inline bool IsFlag_1400C1A60() { return g_0000000141DCF25F != 0; }
void sub_00000001400E98D0(unsigned int nIndex);   // 0x00000001400E98D0
int sub_0000000140122F80();   // 0x0000000140122F80

struct Mode_1400C1A60
{
    bool bOn;                               // 0x00
    char aUnknown01[0x1B];                  // 0x01
};
extern Mode_1400C1A60 g_0000000141D230B8[];   // 0x0000000141D230B8
extern Mode_1400C1A60 g_0000000141D23278[];   // 0x0000000141D23278

struct Flags_1400C1A60
{
    bool bSkip;                             // 0x00
    bool bOther;                            // 0x01
};

struct Point_1400C1A60;
struct TypeInfo_1400C1A60
{
    char aUnknown00[0x18];                  // 0x00
    bool bLocked;                           // 0x18
    char aUnknown19[0x5F];                  // 0x19
};
struct Slot_1400C1A60
{
    int nMode;                              // 0x00
    bool bOn;                               // 0x04
    char aUnknown05[3];                     // 0x05
    int nType;                              // 0x08
    char aUnknown0C[0xAC];                  // 0x0C
};
struct Owner_1400C1A60
{
    char aUnknown0000[0xD44];               // 0x0000
    Slot_1400C1A60 aSlots[8];               // 0x0D44
    char aUnknown1304[0x30C];               // 0x1304
    TypeInfo_1400C1A60* pTypes;             // 0x1610
};

void sub_00000001400D5340(Owner_1400C1A60* pOwner, Point_1400C1A60* pPoint, bool bScreen, float* pX, float* pY);   // 0x00000001400D5340
void sub_00000001400DBBC0(Point_1400C1A60* pPoint, int nMode, int nX, int nY, Flags_1400C1A60 tFlags);   // 0x00000001400DBBC0
void sub_00000001400C1900(Owner_1400C1A60* pOwner, unsigned int nIndex);   // 0x00000001400C1900

// 0x00000001400C1A60
void sub_00000001400C1A60(Owner_1400C1A60* pOwner, unsigned int nIndex, Point_1400C1A60* pPoint, Flags_1400C1A60 tFlags, bool bFinish)
{
    float fX = 0;
    float fY = 0;
    sub_00000001400D5340(pOwner, pPoint, true, &fX, &fY);
    Slot_1400C1A60* pSlot = &pOwner->aSlots[nIndex];
    if (IsFlag_1400C1A60() && pOwner->pTypes[pSlot->nType].bLocked)
    {
        g_0000000141D22FE0[nIndex].pad01[0] = 0;
        sub_00000001400E98D0(nIndex);
    }
    const int nType = pSlot->nType;
    if (nType == 0x165 || nType == 0x166 || nType == 0x172)
    {
        if (!tFlags.bSkip)
            sub_00000001400DBBC0(pPoint, 7, (int)fX, (int)fY, tFlags);
    }
    else
    {
        const int nMode = pSlot->nMode;
        Mode_1400C1A60* pEntry = IsFlag_1400C1A60() ? &g_0000000141D23278[sub_0000000140122F80() + nMode] : &g_0000000141D230B8[nMode];
        const bool bFlag = IsFlag_1400C1A60();
        if (pEntry->bOn)
        {
            pSlot->bOn = true;
            sub_00000001400DBBC0(pPoint, bFlag ? 7 : 0xE, (int)fX, (int)fY, tFlags);
        }
        else
        {
            pSlot->bOn = false;
            sub_00000001400DBBC0(pPoint, bFlag ? 9 : 0x10, (int)fX, (int)fY, tFlags);
        }
    }
    if (bFinish)
        sub_00000001400C1900(pOwner, nIndex);
}
