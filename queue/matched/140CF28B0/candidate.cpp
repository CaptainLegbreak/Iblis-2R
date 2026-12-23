#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140CF28B0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CF28B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CF28B0* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140CF28B0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CF28B0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

struct Handler_140CF28B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void SetEnabled(bool bEnabled);
};
struct TreeNode_140CF28B0
{
    TreeNode_140CF28B0* pParent;            // 0x00
    TreeNode_140CF28B0* pLeft;              // 0x08
    TreeNode_140CF28B0* pRight;             // 0x10
    char unk0x18[8];
    unsigned char nKey;                     // 0x20
    char unk0x21[7];
    Handler_140CF28B0 tValue;               // 0x28
};
struct Editor_140CF28B0
{
    char unk0x00[0x10];
    int nMode;                              // 0x10
    char unk0x14[4];
    TreeNode_140CF28B0 tHead;               // 0x18
};
void sub_0000000140D1D8B0(Editor_140CF28B0* pEditor);   // 0x0000000140D1D8B0

struct Owner_140CF28B0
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
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Refresh();
};
struct Widget
{
    unsigned char aUnknown[0x178];
    Owner_140CF28B0* pOwner;                // 0x178
};
Widget* sub_0000000140CF2840();   // 0x0000000140CF2840
void sub_0000000140CF2A30();   // 0x0000000140CF2A30
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct LootFilterPanel_140CF28B0;
struct Focus_140CF28B0
{
    char unk0x000[0x188];
    LootFilterPanel_140CF28B0* pFocused;    // 0x188
};
struct UIView_140CF28B0
{
    char unk0x00[0xD0];
    Focus_140CF28B0* group;                 // 0xD0
};
struct LootFilterPanel_140CF28B0
{
    char unk0x000[0x168];
    Editor_140CF28B0* pEditor;              // 0x168
};

// Opens the loot filter item panel in the given mode (mode 1 enables the entry keyed 0x24), refreshes the editor,
// refreshes the item panel when it was not open before, and resyncs when another panel has focus.
// 0x0000000140CF28B0
void sub_0000000140CF28B0(LootFilterPanel_140CF28B0* pPanel, int nMode)
{
    bool bWasClosed = sub_0000000140CF2840() == nullptr;
    auto nAction = HashName("OpenPanel");
    auto nTarget = HashName("PanelManager");
    Event_140CF28B0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "LootFilterItemPanel", sizeof("LootFilterItemPanel"));
    tEvent.bFlag = true;
    Send(&tEvent);
    Editor_140CF28B0* pEditor = pPanel->pEditor;
    if (pEditor)
    {
        pEditor->nMode = nMode;
        if (nMode == 1)
        {
            TreeNode_140CF28B0* pFound = &pEditor->tHead;
            for (TreeNode_140CF28B0* pNode = pEditor->tHead.pParent; pNode;)
            {
                if (!(pNode->nKey < 0x24))
                {
                    pFound = pNode;
                    pNode = pNode->pLeft;
                }
                else
                    pNode = pNode->pRight;
            }
            if (pFound != &pEditor->tHead && !(0x24 < pFound->nKey))
                pFound->tValue.SetEnabled(true);
        }
        sub_0000000140D1D8B0(pEditor);
    }
    if (bWasClosed)
    {
        Widget* pWidget = sub_0000000140CF2840();
        if (pWidget && pWidget->pOwner)
            pWidget->pOwner->Refresh();
    }
    if (g_0000000141EBE4B7 && ((UIView_140CF28B0*)g_0000000141EF6910)->group->pFocused != pPanel)
        sub_0000000140CF2A30();
}
