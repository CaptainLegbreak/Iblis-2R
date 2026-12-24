#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140612CE0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140612CE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140612CE0* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140612CE0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140612CE0*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

struct EnumType_0000000140122310
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_0000000140122310* pBase;           // 0x10
};
EnumType_0000000140122310* sub_000000014060F1E0();   // 0x000000014060F1E0

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Update();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual EnumType_0000000140122310* GetType();
    char unk0x08[0x48];
    bool active;                          // 0x50
    char unk0x51[7];
    Widget** begin;                    // 0x58
    unsigned long long count;           // 0x60
};
Widget* sub_0000000140620140(UI*, const char*);   // 0x0000000140620140
struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10

inline Widget* AsList(Widget* pWidget)
{
    if (pWidget)
    {
        EnumType_0000000140122310* pWanted = sub_000000014060F1E0();
        for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    pWidget = nullptr;
    return pWidget;
}

struct ImePanel_140612CE0 : Widget
{
    char unk0x68[0xa20 - 0x68];
    bool bActive;                           // 0xa20
    char unk0xa21[0xa44 - 0xa21];
    bool bComposing;                        // 0xa44
    char unk0xa45[0xc44 - 0xa45];
    bool bReading;                          // 0xc44
    char unk0xc45[0x1042 - 0xc45];
    bool bCandidates;                       // 0x1042
    char unk0x1043[0x1280 - 0x1043];
    Widget* pCandidateList;                 // 0x1280
};

// When the input method is active, clears its composition state, opens the candidate list panel and caches its list,
// then refreshes every visible child.
// 0x0000000140612CE0
void sub_0000000140612CE0(ImePanel_140612CE0* pPanel)
{
    if (pPanel->bActive)
    {
        pPanel->bComposing = false;
        pPanel->bReading = false;
        pPanel->bCandidates = false;
        auto nAction = HashName("OpenPanel");
        auto nTarget = HashName("PanelManager");
        Event_140612CE0 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "CandidateListPanel", sizeof("CandidateListPanel"));
        tEvent.bFlag = true;
        Send(&tEvent);
        if (g_0000000141E076A8)
        {
            Widget* pList = sub_0000000140620140(g_0000000141E076A8, "CandidateListPanel");
            if (pList)
                pPanel->pCandidateList = AsList((Widget*)((void*)UI_FindDescendantByName((Object_00000001405F7C10*)((D2Object140CB0CD0Strc*)pList), "IMECandidateList")));
        }
    }
    Widget** ppEnd = pPanel->begin + pPanel->count;
    for (Widget** ppChild = pPanel->begin; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->Update();
    }
}
