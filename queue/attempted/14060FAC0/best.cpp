// iblis: std:c++17
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

struct Message_1401B3F70
{
    unsigned long long target;              // 0x00
    unsigned long long action;              // 0x08
    void* data;                             // 0x10
    bool flag;                              // 0x18
};
struct Input_14060FAC0
{
    char pad0x00[0x10];
    int nKey;                               // 0x10
    int nState;                             // 0x14
};
struct UI
{
    void** table;
    char pad[0xB0];
    bool pending;                             // 0xB8
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

struct Widget
{
    void* virtualTable;
    const char* name;
    char unk0x10[0x40];
    bool active;                                 // 0x50
    char unk0x51[7];
    Widget** begin;                                // 0x58
    unsigned long long count;                      // 0x60
};

struct View_140643740
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void OnSelected(Widget* pItem);
    char unk0x008[0xD8 - 0x08];
    Widget* pContent;   // 0xD8
    char unk0x0E0[0x101 - 0xE0];
    bool bActive;   // 0x101
    char unk0x102[0x0E];
    bool bSelecting;   // 0x110
    char unk0x111[0x37];
    int nId;   // 0x148
};
inline Widget* GetItem_14060FAC0(Widget* pContent, int nIndex)
{
    if (nIndex >= 0 && (unsigned int)nIndex < pContent->count)
        return pContent->begin[nIndex];
    return nullptr;
}
void sub_000000014063D630(View_140643740* pView, Message_1401B3F70* pMessage);   // 0x000000014063D630
struct Owner_140643740;
Owner_140643740* sub_0000000140610730(View_140643740* pView);   // 0x0000000140610730
void sub_000000014060FE50(View_140643740* pView, int nId, bool bForce, bool bNotify);   // 0x000000014060FE50
void sub_00000001406107B0(View_140643740* pView, int nStep);   // 0x00000001406107B0

// Moves the list selection with the keyboard (home, end, up, down) or the controller's up and down buttons, then
// tells the list which item is selected.
// 0x000000014060FAC0
void sub_000000014060FAC0(View_140643740* pView, Message_1401B3F70* pMessage)
{
    sub_000000014063D630(pView, pMessage);
    if (!pView->bSelecting || (int)pView->pContent->count <= 0)
        return;
    if (pMessage->target != sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull))
        return;
    if (g_0000000141E076A8 && g_0000000141E076A8->pending)
        return;
    if (g_0000000141DCF25F && !sub_0000000140610730(pView))
        return;
    Input_14060FAC0* pInput = (Input_14060FAC0*)pMessage->data;
    int nId;
    if (pMessage->action == sub_000000014005FAB0("eyDown", 0xaf64064c860233eaull))
    {
        switch (pInput->nKey)
        {
        case 0x23:
            nId = (int)pView->pContent->count - 1;
            break;
        case 0x24:
            nId = 0;
            break;
        case 0x26:
            nId = pView->nId - 1;
            break;
        case 0x28:
            nId = pView->nId + 1;
            break;
        default:
            return;
        }
    }
    else if (pMessage->action == sub_000000014005FAB0("ontrollerActionBegin", 0xaf63fe4c86022652ull))
    {
        if (pInput->nState == 3)
            return;
        switch (pInput->nKey)
        {
        case 0xF:
            if (!pView->bActive)
            {
                sub_00000001406107B0(pView, -1);
                return;
            }
            nId = pView->nId - 1;
            break;
        case 0x10:
            if (!pView->bActive)
            {
                sub_00000001406107B0(pView, 1);
                return;
            }
            nId = pView->nId + 1;
            break;
        default:
            return;
        }
    }
    else
    {
        return;
    }
    sub_000000014060FE50(pView, nId, false, true);
    pView->OnSelected(GetItem_14060FAC0(pView->pContent, pView->nId));
    if (g_0000000141E076A8)
        g_0000000141E076A8->pending = true;
}
