// iblis: std:c++17
struct D2UnitStrc;
struct D2SkillsTxt
{
    short nSkillId;                             // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                    // 0x00
    D2SkillStrc* pNextSkill;                    // 0x08
    char unk0x10[0x40 - 0x10];
    int nQuantity;                              // 0x40
    int nOwnerGUID;                             // 0x44
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;                   // 0x00
};
struct D2UnitStrc
{
    char unk0x00[0x100];
    D2SkillListStrc* pSkills;                   // 0x100
};
struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                               // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* pDrlgRoom;                  // 0x18
};
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

// The unit's own skill of an id (SKILLS_GetSkillById with no owning item).
inline D2SkillStrc* SKILLS_GetOwnSkill(D2UnitStrc* pUnit, int nSkillId)
{
    if (!pUnit->pSkills)
        return nullptr;
    for (D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == -1)
            return pSkill;
    }
    return nullptr;
}

// DUNGEON_IsRoomInTown
inline bool DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return false;
    switch (pRoom->pDrlgRoom->pLevel->nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    }
    return false;
}

struct String_140035890
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x10];                         // 0x18
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0

struct TextLabel
{
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void SetVisible(bool bVisible);

    char unk0x08[0x88 - 0x08];
    String_140035890 tText;                     // 0x088
    char unk0x0B0[0x1F6 - 0xB0];
    bool bHasOther;                             // 0x1F6
    bool bOtherValid;                           // 0x1F7
    char unk0x1F8[8];
    String_140035890 tOther;                    // 0x200

    String_140035890& GetText() { return bHasOther && bOtherValid ? tOther : tText; }
};

struct Color
{
    float r, g, b, a;
};
struct Object
{
    char unk0x000[0x61C];
    Color tColor;                               // 0x61C
    char unk0x62C[0x6C0 - 0x62C];
    String_140035890 tImage;                    // 0x6C0
    char unk0x6E8[0xA8C - 0x6E8];
    Color tEnabledColor;                        // 0xA8C
    char unk0xA9C[0xADC - 0xA9C];
    Color tDisabledColor;                       // 0xADC
    char unk0xAEC[0xAF0 - 0xAEC];
    TextLabel* pQuantityLabel;                  // 0xAF0
    char unk0xAF8[0xB08 - 0xAF8];
    int nAction;                                // 0xB08
    int nB0C;                                   // 0xB0C
    int nQuantity;                              // 0xB10
    int nState;                                 // 0xB14
    char unk0xB18[0xC60 - 0xB18];
    char* pImageName;                           // 0xC60
    unsigned long long nImageNameLength;        // 0xC68
};
void sub_000000014066CD70(Object* pObject);   // 0x000000014066CD70
void sub_00000001401CA540(Object* pObject, int nFirst, int nSecond);   // 0x00000001401CA540

struct Registry_1400D4F90 { bool CanUse(int nId);   // 0x00000001400EB3A0
 };
Registry_1400D4F90* sub_00000001400D4F90();   // 0x00000001400D4F90
bool sub_00000001400EB3A0(Registry_1400D4F90* pState, int nId);   // 0x00000001400EB3A0

inline void SetState(Object* pObject, int nState, const Color& tColor) { pObject->nState = nState; pObject->tColor = tColor; }
inline void SetState2(Object* pObject, int nState, Color tColor) { pObject->nState = nState; pObject->tColor = tColor; }
inline bool CanUse(int nId) { return sub_00000001400EB3A0(sub_00000001400D4F90(), nId); }
// Sets a button to an action: its picture, the number of town portal scrolls left, and whether it can be used now.
// 0x00000001401CB6C0
void sub_00000001401CB6C0(Object* pObject, int nAction)
{
    pObject->nAction = nAction;
    pObject->nB0C = -1;
    pObject->tImage.assign(pObject->pImageName, pObject->nImageNameLength);
    sub_000000014066CD70(pObject);
    pObject->nQuantity = 0;
    switch (nAction)
    {
    case 0x167:
        sub_00000001401CA540(pObject, 0x12, 0x13);
        if (D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex))
        {
            if (D2SkillStrc* pSkill = SKILLS_GetOwnSkill(pPlayer, 219))
                pObject->nQuantity += pSkill->nQuantity;
            if (D2SkillStrc* pSkill = SKILLS_GetOwnSkill(pPlayer, 220))
                pObject->nQuantity += pSkill->nQuantity;
        }
        break;
    case 0x165:
        sub_00000001401CA540(pObject, 0x14, 0x15);
        break;
    case 0x166:
        sub_00000001401CA540(pObject, 0x16, 0x17);
        break;
    case 0x168:
        sub_00000001401CA540(pObject, 0x18, 0x19);
        break;
    case 0x169:
        sub_00000001401CA540(pObject, 0x1E, 0x1F);
        break;
    case 0x16A:
        sub_00000001401CA540(pObject, 0x20, 0x21);
        break;
    case 0x16B:
        sub_00000001401CA540(pObject, 0x22, 0x23);
        break;
    case 0x16C:
        sub_00000001401CA540(pObject, 0x24, 0x25);
        break;
    case 0x172:
        sub_00000001401CA540(pObject, 0x26, 0x27);
        break;
    }
    if (pObject->pQuantityLabel)
    {
        pObject->pQuantityLabel->SetVisible(pObject->nQuantity > 0);
        if (pObject->nQuantity > 0)
            sub_000000014005EDE0(&pObject->pQuantityLabel->GetText(), "%d", pObject->nQuantity);
    }
    bool bBlocked = false;
    if (nAction == 0x167)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(sub_0000000140073B10(g_PlayerIndex));
        if (pObject->nQuantity == 0 || DUNGEON_IsRoomInTown(pRoom))
            bBlocked = true;
    }
    int nState = 0;
    Color tColor;
    if (sub_00000001400D4F90()->CanUse(nAction) && !bBlocked)
        tColor = pObject->tEnabledColor;
    else
    {
        tColor = pObject->tDisabledColor;
        nState = 1;
    }
    pObject->nState = nState;
    pObject->tColor = tColor;
}
