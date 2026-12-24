#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
unsigned long long sub_00000001400649B0(const char*, unsigned long long);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*, const void*, unsigned long long);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Message
{
    unsigned long long target, action;
    void* data;
    bool flag;

    ~Message()
    {
        if (data)
            reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141A87F18)->Free(data);
    }
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Message* pMessage);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct EnumType_000000014014D5A0
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_000000014014D5A0* pBase;           // 0x10
};
EnumType_000000014014D5A0* sub_0000000140668440();   // 0x0000000140668440
// iblis: differs returns the class's type descriptor, which this caller compares against

struct Widget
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
    virtual EnumType_000000014014D5A0* GetType();
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
void sub_000000014066E600(Widget* pWidget);   // 0x000000014066E600

struct TabBar_140D2E040 : Widget
{
    char unk0x08[0xDC4 - 0x08];
    int nSelected;                              // 0xDC4
};

struct Lobby_140D2E040 : Widget
{
    char unk0x08[0x16C - 0x08];
    int nTab;                                   // 0x16C
    char unk0x170[0x1A0 - 0x170];
    String_140035890 aTabPanels[1];             // 0x1A0
};

struct String_140D2E040 : String_140035890
{
    String_140D2E040(const String_140035890& tOther)
    {
        sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
    }
    ~String_140D2E040()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

__forceinline bool IsA_140D2E040(Widget* pWidget, EnumType_000000014014D5A0* pWanted)
{
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

__forceinline void SetName(Message* pMessage, const char* szName)
{
    if (szName)
    {
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(pMessage), szName, strlen(szName) + 1);
        pMessage->flag = true;
    }
}

__forceinline void Send(Message* pMessage)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pMessage);
}

// Follows the lobby's tab bar: closes the panel of the tab shown so far, takes the selected tab, opens its panel and
// brings it to the front.
// 0x0000000140D2E040
void sub_0000000140D2E040(Lobby_140D2E040* pLobby)
{
    TabBar_140D2E040* pTabs = (TabBar_140D2E040*)UI_FindDescendantByName(pLobby, "LobbyTabs");
    if (!pTabs || !IsA_140D2E040(pTabs, sub_0000000140668440()))
        return;
    {
        unsigned long long nAction = sub_00000001400649B0("losePanel", 0xaf63fe4c86022652ull);
        unsigned long long nTarget = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        Message tMessage;
        tMessage.data = nullptr;
        tMessage.flag = true;
        tMessage.target = nTarget;
        tMessage.action = nAction;
        String_140D2E040 tName(pLobby->aTabPanels[pLobby->nTab]);
        SetName(&tMessage, tName.pData);
        Send(&tMessage);
    }
    pLobby->nTab = pTabs->nSelected;
    String_140D2E040 tName(pLobby->aTabPanels[pLobby->nTab]);
    {
        unsigned long long nAction = sub_00000001400649B0("penPanel", 0xaf64024c86022d1eull);
        unsigned long long nTarget = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        Message tMessage;
        tMessage.data = nullptr;
        tMessage.flag = true;
        tMessage.target = nTarget;
        tMessage.action = nAction;
        SetName(&tMessage, tName.pData);
        Send(&tMessage);
    }
    if (g_0000000141EF6910)
    {
        Widget* pPanel = sub_000000014068FC60(g_0000000141EF6910, tName.pData);
        if (pPanel)
            sub_000000014066E600(pPanel);
    }
}
