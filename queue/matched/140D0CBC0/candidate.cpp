unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Widget;
void sub_00000001406678E0(Widget*, void*); // 0x1406678E0
void sub_00000001406B1890(void* pOwner, int nIndex, void* pArg1, void* pArg2);   // 0x00000001406B1890

struct InputData_140D0CBC0
{
    char aUnk00[0x10];
    int nCode;                              // 0x10
};
struct Message_140D0CBC0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    InputData_140D0CBC0* pData;             // 0x10
};
struct Group_140D0CBC0
{
    char aUnk00[0x188];
    void* focused;                          // 0x188
    void* selected;                         // 0x190
};
struct UI
{
    char aUnk00[0xB8];
    bool pending;                           // 0xB8
    char aUnkB9[0xD0 - 0xB9];
    Group_140D0CBC0* group;                 // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

#pragma pack(push, 4)
struct List_140D0CBC0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Activate(void* pItem);     // 0x98

    char aUnk08[0x544 - 0x08];
    void* pCurrent;                         // 0x544
};
#pragma pack(pop)

struct LootFilterPanel_140D0CBC0
{
    char aUnk000[0x178];
    void* pTabs;                            // 0x178
    char aUnk180[0x1E0 - 0x180];
    void* pList;                            // 0x1E0
    char aUnk1E8[0x1F8 - 0x1E8];
    List_140D0CBC0* pListView;              // 0x1F8
};
bool sub_0000000140D0D470(LootFilterPanel_140D0CBC0* pThis, Message_140D0CBC0* pMessage);   // 0x0000000140D0D470

__forceinline bool HandleInput(LootFilterPanel_140D0CBC0* pThis, Message_140D0CBC0* pMessage)
{
    bool bResult = false;
    if (pMessage->nAction == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull))
    {
        Group_140D0CBC0* pGroup = g_0000000141EF6910->group;
        if (pGroup->focused == pThis)
        {
            int nCode = pMessage->pData->nCode;
            if (nCode == 0x16)
            {
                if (pThis->pTabs)
                {
                    sub_00000001406B1890(pThis->pTabs, 1, nullptr, (void*)2);
                    if (g_0000000141EF6910)
                        g_0000000141EF6910->pending = true;
                    bResult = true;
                }
            }
            else if (nCode == 0x17 || nCode == 0)
            {
                if (pThis->pList && pGroup->selected == pThis->pList)
                {
                    pThis->pListView->Activate(pThis->pListView->pCurrent);
                    if (g_0000000141EF6910)
                        g_0000000141EF6910->pending = true;
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}

// Loot filter item panel handler: its own panel messages go to 0x140D0D470; while the panel has the focus, the
// controller's tab button switches tab and the confirm buttons activate the selected list item. Unhandled messages go
// to the base handler.
// 0x0000000140D0CBC0
void sub_0000000140D0CBC0(LootFilterPanel_140D0CBC0* pThis, Message_140D0CBC0* pMessage)
{
    unsigned long long nPanel = sub_00000001400649B0("ootFilterItemPanelMessage", 0xaf64014c86022b6bull);
    unsigned long long nTarget = pMessage->nTarget;
    bool bHandled;
    if (nTarget == nPanel)
        bHandled = sub_0000000140D0D470(pThis, pMessage);
    else
    {
        if (nTarget != sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull))
        {
            sub_00000001406678E0((Widget*)pThis, pMessage);
            return;
        }
        bHandled = HandleInput(pThis, pMessage);
    }
    if (!bHandled)
        sub_00000001406678E0((Widget*)pThis, pMessage);
}
