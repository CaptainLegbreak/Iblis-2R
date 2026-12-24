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

struct Character_140B87E20
{
    char pad0[0x120];
    unsigned char nClass;                   // 0x120
    char pad121[0x140 - 0x121];
    char aAppearance[0xDF0 - 0x140];        // 0x140
    unsigned char aActs[3];                 // 0xDF0
    unsigned char nAct;                     // 0xDF3
};

struct PlayerWidget_140485D90 : Widget
{
    char pad08[0xE98 - 0x08];
    bool bReady;                            // 0xE98

    void sub_00000001404945C0(int nClass, void* pAppearance, float fScale);   // 0x00000001404945C0
};

struct ClassScale_140485D90
{
    int nClass;
    float fScale;
};

struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_0000000140493C70();   // 0x0000000140493C70
Character_140B87E20* sub_000000014047D030();   // 0x000000014047D030
// iblis: differs the getter never reads rcx (it writes ecx first, at 0x14047D030), and this caller passes nothing
void sub_00000001404956A0();   // 0x00000001404956A0
void sub_000000014047DC00(unsigned int nAct);   // 0x000000014047DC00

struct Screen_140485D90
{
    char pad0[0x188];
    ClassScale_140485D90 aScales[8];        // 0x188
    int nScales;                            // 0x1C8

    void ShowPlayer();
};

// Shows the selected character on the screen's player widget (scaled for its class), or an empty one.
// 0x0000000140485D90
void Screen_140485D90::ShowPlayer()
{
    Widget* pChild = (Widget*)((void*)UI_FindDescendantByName((Object_00000001405F7C10*)((D2Object140CB0CD0Strc*)this), "Player"));
    if (!pChild)
        return;
    WidgetType* pExpected = (WidgetType*)sub_0000000140493C70();
    WidgetType* pType = pChild->type();
    for (; pType; pType = pType->parent)
    {
        if (pType == pExpected)
            break;
    }
    if (!pType)
        return;
    PlayerWidget_140485D90* pPlayer = static_cast<PlayerWidget_140485D90*>(pChild);
    unsigned int nAct;
    if (Character_140B87E20* pCharacter = sub_000000014047D030())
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
        pPlayer->sub_00000001404945C0(pCharacter->nClass, pCharacter->aAppearance, fScale);
        sub_00000001404956A0();
        pPlayer->bReady = true;
        nAct = pCharacter->aActs[pCharacter->nAct];
    }
    else
    {
        pPlayer->sub_00000001404945C0(8, nullptr, 0.0f);
        sub_00000001404956A0();
        pPlayer->bReady = true;
        nAct = 0;
    }
    sub_000000014047DC00(nAct);
}
