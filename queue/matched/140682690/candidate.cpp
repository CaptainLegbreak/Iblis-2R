#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140682690
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140682690
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140682690* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140682690* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140682690*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

struct EnumType_000000014014D5A0
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_000000014014D5A0* pBase;           // 0x10
};
EnumType_000000014014D5A0* sub_000000014067EB70();   // 0x000000014067EB70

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
    virtual EnumType_000000014014D5A0* GetType();
    char unk0x08[0x48];
    bool active;                          // 0x50
    char unk0x51[7];
    Widget** begin;                    // 0x58
    unsigned long long count;           // 0x60
};
Widget* sub_000000014068FC60(UI*, const char*);   // 0x000000014068FC60
struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550

inline Widget* AsList(Widget* pWidget)
{
    if (pWidget)
    {
        EnumType_000000014014D5A0* pWanted = sub_000000014067EB70();
        for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    pWidget = nullptr;
    return pWidget;
}

struct ImePanel_140682690 : Widget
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
// 0x0000000140682690
void sub_0000000140682690(ImePanel_140682690* pPanel)
{
    if (pPanel->bActive)
    {
        pPanel->bComposing = false;
        pPanel->bReading = false;
        pPanel->bCandidates = false;
        auto nAction = HashName("OpenPanel");
        auto nTarget = HashName("PanelManager");
        Event_140682690 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "CandidateListPanel", sizeof("CandidateListPanel"));
        tEvent.bFlag = true;
        Send(&tEvent);
        if (g_0000000141EF6910)
        {
            Widget* pList = sub_000000014068FC60(g_0000000141EF6910, "CandidateListPanel");
            if (pList)
                pPanel->pCandidateList = AsList((Widget*)((void*)UI_FindDescendantByName((Object_0000000140667550*)((D2Object140D33A80Strc*)pList), "IMECandidateList")));
        }
    }
    Widget** ppEnd = pPanel->begin + pPanel->count;
    for (Widget** ppChild = pPanel->begin; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->Update();
    }
}
