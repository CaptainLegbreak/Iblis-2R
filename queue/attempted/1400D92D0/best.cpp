// A unit's placement step: reads the point's screen position, clears the pending slot when its type is locked, picks
// the cursor mode from the type's table entry and draws it, then optionally finishes the slot.
struct Pending_1401073B0 {bool bEnabled;char pad01[3];int nType;unsigned int nUnitId;int unknown0C;};
extern Pending_1401073B0 g_0000000141E12220[]; // 0x0000000141E12220
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
inline bool IsFlag_1400D92D0() { return g_0000000141EBE4B7 != 0; }
void sub_00000001401073B0(unsigned int nIndex);   // 0x00000001401073B0
int sub_000000014014E2A0();   // 0x000000014014E2A0

struct Mode_1400D92D0
{
    bool bOn;                               // 0x00
    char aUnknown01[0x1B];                  // 0x01
};
extern Mode_1400D92D0 g_0000000141E12338[];   // 0x0000000141E12338
extern Mode_1400D92D0 g_0000000141E124F8[];   // 0x0000000141E124F8

struct Flags_1400D92D0
{
    bool bSkip;                             // 0x00
    bool bOther;                            // 0x01
};

struct Point_1400D92D0;
struct TypeInfo_1400D92D0
{
    char aUnknown00[0x18];                  // 0x00
    bool bLocked;                           // 0x18
    char aUnknown19[0x5F];                  // 0x19
};
struct Slot_1400D92D0
{
    int nMode;                              // 0x00
    bool bOn;                               // 0x04
    char aUnknown05[3];                     // 0x05
    int nType;                              // 0x08
    char aUnknown0C[0xAC];                  // 0x0C
};
struct Owner_1400D92D0
{
    char aUnknown0000[0xD44];               // 0x0000
    Slot_1400D92D0 aSlots[8];               // 0x0D44
    char aUnknown1304[0x30C];               // 0x1304
    TypeInfo_1400D92D0* pTypes;             // 0x1610
};

void sub_00000001400ECCB0(Owner_1400D92D0* pOwner, Point_1400D92D0* pPoint, bool bScreen, float* pX, float* pY);   // 0x00000001400ECCB0
void sub_00000001400F3A40(Point_1400D92D0* pPoint, int nMode, int nX, int nY, Flags_1400D92D0 tFlags);   // 0x00000001400F3A40
void sub_00000001400D9120(Owner_1400D92D0* pOwner, unsigned int nIndex);   // 0x00000001400D9120

// 0x00000001400D92D0
void sub_00000001400D92D0(Owner_1400D92D0* pOwner, unsigned int nIndex, Point_1400D92D0* pPoint, Flags_1400D92D0 tFlags, bool bFinish)
{
    float fX = 0;
    float fY = 0;
    sub_00000001400ECCB0(pOwner, pPoint, true, &fX, &fY);
    Slot_1400D92D0* pSlot = &pOwner->aSlots[nIndex];
    if (IsFlag_1400D92D0() && pOwner->pTypes[pSlot->nType].bLocked)
    {
        g_0000000141E12220[nIndex].pad01[0] = 0;
        sub_00000001401073B0(nIndex);
    }
    const int nType = pSlot->nType;
    if (nType == 0x165 || nType == 0x166 || nType == 0x172)
    {
        if (!tFlags.bSkip)
            sub_00000001400F3A40(pPoint, 7, (int)fX, (int)fY, tFlags);
    }
    else
    {
        const int nMode = pSlot->nMode;
        Mode_1400D92D0* pEntry = IsFlag_1400D92D0() ? &g_0000000141E124F8[sub_000000014014E2A0() + nMode] : &g_0000000141E12338[nMode];
        const bool bFlag = IsFlag_1400D92D0();
        if (pEntry->bOn)
        {
            pSlot->bOn = true;
            sub_00000001400F3A40(pPoint, bFlag ? 7 : 0xE, (int)fX, (int)fY, tFlags);
        }
        else
        {
            pSlot->bOn = false;
            sub_00000001400F3A40(pPoint, bFlag ? 9 : 0x10, (int)fX, (int)fY, tFlags);
        }
    }
    if (bFinish)
        sub_00000001400D9120(pOwner, nIndex);
}
