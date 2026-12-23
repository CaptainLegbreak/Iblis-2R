struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;   // 0x10
};

struct Widget
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual WidgetType* type() = 0;   // 0x58
};

struct Character_140C02A10
{
    char pad0[0x120];
    unsigned char nClass;                   // 0x120
    char pad121[0x140 - 0x121];
    char aAppearance[0xDF0 - 0x140];        // 0x140
    unsigned char aActs[3];                 // 0xDF0
    unsigned char nAct;                     // 0xDF3
};

struct PlayerWidget_1404D2480 : Widget
{
    char pad08[0xE98 - 0x08];
    bool bReady;                            // 0xE98

    void sub_00000001404E0DA0(int nClass, void* pAppearance, float fScale);   // 0x00000001404E0DA0
};

struct ClassScale_1404D2480
{
    int nClass;
    float fScale;
};

struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_00000001404E0450();   // 0x00000001404E0450
Character_140C02A10* sub_00000001404C9460();   // 0x00000001404C9460
// iblis: differs the getter never reads rcx (it writes ecx first, at 0x1404C9460), and this caller passes nothing
void sub_00000001404E1E80();   // 0x00000001404E1E80
void sub_00000001404CA030(unsigned int nAct);   // 0x00000001404CA030

struct Screen_1404D2480
{
    char pad0[0x188];
    ClassScale_1404D2480 aScales[8];        // 0x188
    int nScales;                            // 0x1C8

    void ShowPlayer();
};

// Shows the selected character on the screen's player widget (scaled for its class), or an empty one.
// 0x00000001404D2480
void Screen_1404D2480::ShowPlayer()
{
    Widget* pChild = (Widget*)((void*)UI_FindDescendantByName((Object_0000000140667550*)((D2Object140D33A80Strc*)this), "Player"));
    if (!pChild)
        return;
    WidgetType* pExpected = (WidgetType*)sub_00000001404E0450();
    WidgetType* pType = pChild->type();
    for (; pType; pType = pType->parent)
    {
        if (pType == pExpected)
            break;
    }
    if (!pType)
        return;
    PlayerWidget_1404D2480* pPlayer = static_cast<PlayerWidget_1404D2480*>(pChild);
    unsigned int nAct;
    if (Character_140C02A10* pCharacter = sub_00000001404C9460())
    {
        float fScale = 1.0f;
        for (int i = 0; i < nScales; ++i)
        {
            if (aScales[i].nClass == pCharacter->nClass)
            {
                fScale = aScales[i].fScale;
                break;
            }
        }
        pPlayer->sub_00000001404E0DA0(pCharacter->nClass, pCharacter->aAppearance, fScale);
        sub_00000001404E1E80();
        pPlayer->bReady = true;
        nAct = pCharacter->aActs[pCharacter->nAct];
    }
    else
    {
        pPlayer->sub_00000001404E0DA0(8, nullptr, 0.0f);
        sub_00000001404E1E80();
        pPlayer->bReady = true;
        nAct = 0;
    }
    sub_00000001404CA030(nAct);
}
