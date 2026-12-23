unsigned long long sub_00000001400649B0(const char*, unsigned long long);   // 0x00000001400649B0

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
struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
WidgetType* sub_000000014066BE80(); // 0x14066BE80
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.
void* sub_000000014066D900(void* pThis, unsigned long long* pMessage);   // 0x000000014066D900
void* sub_0000000140673A30(void* pThis, unsigned long long* pMessage);   // 0x0000000140673A30

struct Panel_140D01330;
void sub_0000000140D01330(Panel_140D01330* pThis);   // 0x0000000140D01330

struct Message_140D01AF0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    int* pData;                             // 0x10
};

struct QuestEntry_140D01AF0
{
    char pad000[0xAB0];
    bool bSelected;                         // 0xAB0
    char padAB1[0xAB4 - 0xAB1];
    int nQuest;                             // 0xAB4

    void OnMessage(Message_140D01AF0* pMessage);
};

// A quest log entry's message handler: "SelectQuest" for the quest log panel marks the entry selected when its
// quest is the one chosen and shows that on its socket image; other messages go to the base handlers, then the
// gem image is refreshed.
// 0x0000000140D01AF0
void QuestEntry_140D01AF0::OnMessage(Message_140D01AF0* pMessage)
{
    unsigned long long nPanel = sub_00000001400649B0("uestLogPanelMessage", 0xaf640c4c86023e1cull);
    unsigned long long nTarget = pMessage->nTarget;
    if (nTarget == nPanel
        && pMessage->nAction == sub_00000001400649B0("electQuest", 0xaf640e4c86024182ull))
    {
        bSelected = *pMessage->pData == nQuest;
        Widget* pSocket = (Widget*)((void*)UI_FindDescendantByName((Object_0000000140667550*)((D2Object140D33A80Strc*)this), "Socket"));
        if (!pSocket)
            return;
        WidgetType* pExpected = sub_000000014066BE80();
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
        sub_0000000140673A30(this, &pMessage->nTarget);
    else
        sub_000000014066D900(this, &pMessage->nTarget);
    sub_0000000140D01330((Panel_140D01330*)this);
}
