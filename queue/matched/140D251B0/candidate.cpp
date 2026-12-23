unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Event_140CCA320
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18: nothing attached
};

struct Manager_140CCA320
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CCA320* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140CCA320* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CCA320*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

struct Handler_140D251B0
{
    virtual void Slot0();
    virtual void Slot8();
    virtual void Slot10();
    virtual void Slot18();
    virtual void SetFilter(int nFilter);
};
struct Flags_140D251B0
{
    char unk0x00[8];
    bool bAllChecked;                       // 0x08
};
// The list of loot filter rules as the panel sees it.
struct View_140D251B0
{
    virtual void Slot0();
    virtual void SetChecked(void* pItem, bool bChecked);
    virtual void Show(unsigned char nMode, bool bShow, int nExtra);
    virtual void Reset(int nMode);

    char unk0x08[8];
    Flags_140D251B0* pFlags;                // 0x10
    char unk0x18[0x18];
    Handler_140D251B0* pHandler;            // 0x30
    void* pItem;                            // 0x38
};
struct Item_140D251B0
{
    virtual void Slot0();
    virtual void Slot8();
    virtual void Slot10();
    virtual void Refresh(bool bNow);
};
struct Action_140D251B0
{
    void* p00;                              // 0x00
    View_140D251B0* pView;                  // 0x08
    unsigned char nMode;                    // 0x10
    char unk0x11[7];
    Item_140D251B0** ppItems;               // 0x18
    unsigned long long nItems;              // 0x20
};

// Runs a panel action on the rule list, then has the item panel redraw and the details panel count again.
// 0x0000000140D251B0
void sub_0000000140D251B0(Action_140D251B0* pThis)
{
    if (!pThis->pView)
        return;
    if (pThis->nMode != 2)
        pThis->pView->Show(pThis->nMode, true, 0);
    else
    {
        pThis->pView->Reset(0);
        Item_140D251B0** const ppEnd = pThis->ppItems + pThis->nItems;
        for (Item_140D251B0** ppItem = pThis->ppItems; ppItem != ppEnd; ++ppItem)
            (*ppItem)->Refresh(true);
        pThis->pView->SetChecked(pThis->pView->pItem, true);
        if (Handler_140D251B0* pHandler = pThis->pView->pHandler)
            pHandler->SetFilter(0);
    }
    {
        auto nAction = HashName("RefreshList");
        auto nTarget = HashName("LootFilterItemPanelMessage");
        Event_140CCA320 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        Send(&tEvent);
    }
    {
        Flags_140D251B0* const pFlags = pThis->pView->pFlags;
        const int nChecked = pFlags ? pFlags->bAllChecked : 0;
        int nDelta = nChecked == 0;
        auto nAction = HashName("UpdateNumCheckedItems");
        auto nTarget = HashName("LootFilterRuleDetailsPanelMessage");
        Event_140CCA320 tEvent;
        tEvent.pData = nullptr;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        tEvent.bFlag = false;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), &nDelta, sizeof(nDelta));
        Send(&tEvent);
    }
}
