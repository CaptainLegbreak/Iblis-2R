#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
unsigned long long sub_000000014005FAB0(const char*, unsigned long long);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*, const void*, unsigned long long);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Message
{
    unsigned long long target, action;
    void* data;
    bool flag;

    ~Message()
    {
        if (data)
            reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141998D18)->Free(data);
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
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct EnumType_000000014014D5A0
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_000000014014D5A0* pBase;           // 0x10
};
EnumType_000000014014D5A0* sub_00000001405F8B00();   // 0x00000001405F8B00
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
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
void sub_00000001405FECC0(Widget* pWidget);   // 0x00000001405FECC0

struct TabBar_140CAB280 : Widget
{
    char unk0x08[0xDBC];
    int nSelected;                              // 0xDC4
};

struct Lobby_140CAB280 : Widget
{
    char unk0x08[0x164];
    int nTab;                                   // 0x16C

    String_1400357E0 aTabPanels[1];             // 0x1A0
};

struct String_140CAB280 : String_1400357E0
{
    String_140CAB280(const String_1400357E0& tOther)
    {
        sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
    }
    ~String_140CAB280()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

__forceinline bool IsA_140CAB280(Widget* pWidget, EnumType_000000014014D5A0* pWanted)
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
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(pMessage), szName, strlen(szName) + 1);
        pMessage->flag = true;
    }
}

__forceinline void Send(Message* pMessage)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pMessage);
}

// Follows the lobby's tab bar: closes the panel of the tab shown so far, takes the selected tab, opens its panel and
// brings it to the front.
// 0x0000000140CAB280
void sub_0000000140CAB280(Lobby_140CAB280* pLobby)
{
    TabBar_140CAB280* pTabs = (TabBar_140CAB280*)UI_FindDescendantByName(pLobby, "LobbyTabs");
    if (!pTabs || !IsA_140CAB280(pTabs, sub_00000001405F8B00()))
        return;
    {
        unsigned long long nAction = sub_000000014005FAB0("losePanel", 0xaf63fe4c86022652ull);
        unsigned long long nTarget = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
        Message tMessage;
        tMessage.data = nullptr;
        tMessage.flag = true;
        tMessage.target = nTarget;
        tMessage.action = nAction;
        String_140CAB280 tName(pLobby->aTabPanels[pLobby->nTab]);
        SetName(&tMessage, tName.pData);
        Send(&tMessage);
    }
    pLobby->nTab = pTabs->nSelected;
    String_140CAB280 tName(pLobby->aTabPanels[pLobby->nTab]);
    {
        unsigned long long nAction = sub_000000014005FAB0("penPanel", 0xaf64024c86022d1eull);
        unsigned long long nTarget = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
        Message tMessage;
        tMessage.data = nullptr;
        tMessage.flag = true;
        tMessage.target = nTarget;
        tMessage.action = nAction;
        SetName(&tMessage, tName.pData);
        Send(&tMessage);
    }
    if (g_0000000141E076A8)
    {
        Widget* pPanel = sub_0000000140620140(g_0000000141E076A8, tName.pData);
        if (pPanel)
            sub_00000001405FECC0(pPanel);
    }
}
