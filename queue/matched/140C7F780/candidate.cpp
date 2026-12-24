unsigned long long sub_000000014005FAB0(const char*, unsigned long long);   // 0x000000014005FAB0

struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;                     // 0x10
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
    virtual WidgetType* type() = 0;
    unsigned char reserved[136];
    int value;                              // 0x90
};
struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_00000001405FC540(); // 0x1405FC540
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.
void* sub_00000001405FDFC0(void* pThis, unsigned long long* pMessage);   // 0x00000001405FDFC0
void* sub_0000000140604180(void* pThis, unsigned long long* pMessage);   // 0x0000000140604180

struct Panel_140C7EFB0;
void sub_0000000140C7EFB0(Panel_140C7EFB0* pThis);   // 0x0000000140C7EFB0

struct Message_140C7F780
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    int* pData;                             // 0x10
};

struct QuestEntry_140C7F780
{
    char pad000[0xAB0];
    bool bSelected;                         // 0xAB0
    char padAB1[0xAB4 - 0xAB1];
    int nQuest;                             // 0xAB4

    void OnMessage(Message_140C7F780* pMessage);
};

// A quest log entry's message handler: "SelectQuest" for the quest log panel marks the entry selected when its
// quest is the one chosen and shows that on its socket image; other messages go to the base handlers, then the
// gem image is refreshed.
// 0x0000000140C7F780
void QuestEntry_140C7F780::OnMessage(Message_140C7F780* pMessage)
{
    unsigned long long nPanel = sub_000000014005FAB0("uestLogPanelMessage", 0xaf640c4c86023e1cull);
    unsigned long long nTarget = pMessage->nTarget;
    if (nTarget == nPanel
        && pMessage->nAction == sub_000000014005FAB0("electQuest", 0xaf640e4c86024182ull))
    {
        bSelected = *pMessage->pData == nQuest;
        Widget* pSocket = (Widget*)((void*)UI_FindDescendantByName((Object_00000001405F7C10*)((D2Object140CB0CD0Strc*)this), "Socket"));
        if (!pSocket)
            return;
        WidgetType* pExpected = sub_00000001405FC540();
        for (WidgetType* pType = pSocket->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
            {
                pSocket->value = bSelected;
                return;
            }
        }
        return;
    }

    if (nTarget != 0x4AE067C6248B6042ull)
        sub_0000000140604180(this, &pMessage->nTarget);
    else
        sub_00000001405FDFC0(this, &pMessage->nTarget);
    sub_0000000140C7EFB0((Panel_140C7EFB0*)this);
}
