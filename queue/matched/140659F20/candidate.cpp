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
    virtual void SetFirst(bool bOn) = 0;    // 0x48
    virtual void SetSecond(bool bOn) = 0;   // 0x50
    virtual WidgetType* type() = 0;         // 0x58
};

struct Toggle_140659F20 : Widget
{
    char pad08[0x51 - 0x08];
    bool bOn;                               // 0x51
};

#pragma pack(push, 4)
struct Channel_140659F20
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void Select(void* pKey);        // 0x98
    char pad08[0x544 - 0x08];
    void* pKey;                             // 0x544
};
#pragma pack(pop)

struct ChannelList_140659F20
{
    char pad0[0x58];
    Channel_140659F20** ppItems;            // 0x58
    unsigned long long nCount;              // 0x60
};

struct Model_140659F20
{
    char pad0[0xd8];
    ChannelList_140659F20* pChannels;       // 0xd8
};

struct Object;
struct Owner_688CF0;

struct Panel_140659F20 : Widget
{
    char pad08[0x90 - 0x08];
    Toggle_140659F20* pToggle;              // 0x90
    Model_140659F20* pModel;                // 0x98
    Channel_140659F20* pCurrent;            // 0xa0

    void Toggle();
};

void sub_000000014060C1B0(Object* pObject, unsigned char nMode);   // 0x000000014060C1B0
void sub_0000000140659AF0(Panel_140659F20* pPanel);   // 0x0000000140659AF0
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_0000000140618850(); // 0x0000000140618850
void sub_0000000140619300(Owner_688CF0* pScroll, float fPosition, bool bNotify);   // 0x0000000140619300
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

inline Widget* FindTyped_140659F20(Panel_140659F20* pPanel, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pPanel, szName);
    if (pChild)
    {
        WidgetType* pExpected = sub_0000000140618850();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}

// Flips the toggle; when it turns on, rebuilds the list, scrolls it to the top and selects the first channel.
// 0x0000000140659F20
void Panel_140659F20::Toggle()
{
    bool bWasOn = pToggle->bOn;
    bool bOn = !bWasOn;
    pToggle->SetFirst(bOn);
    pToggle->SetSecond(bOn);
    sub_000000014060C1B0((Object*)pCurrent, bOn);
    if (!bWasOn)
    {
        sub_0000000140659AF0(this);
        if (Widget* pScroll = FindTyped_140659F20(this, "ChannelsScrollController"))
            sub_0000000140619300((Owner_688CF0*)pScroll, 0.0f, true);
        if (g_0000000141DCF25F)
        {
            ChannelList_140659F20* pList = pModel->pChannels;
            if (pList->nCount > 0)
            {
                Channel_140659F20* pFirst = pList->ppItems[0];
                if (pFirst)
                    pFirst->Select(pFirst->pKey);
            }
        }
    }
    else if (g_0000000141DCF25F)
    {
        pCurrent->Select(pCurrent->pKey);
    }
}
