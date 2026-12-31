#include <intrin.h>
class RefCount_1400666A0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};
struct EnumType_0000000140122310;
struct Entry_140C714D0;
struct Widget;
struct Object_140C721E0;
void sub_0000000140C721E0(void* pUnused, Object_140C721E0* pObject);   // 0x0000000140C721E0
struct Selection_140C714D0
{
    Entry_140C714D0* pEntry;                // 0x00
    char pad08[8];
    int nMode;                              // 0x10
};
// Owns one object that the panel's own function frees.
struct SelectionPtr
{
    Selection_140C714D0* p;

    Selection_140C714D0* Take()
    {
        Selection_140C714D0* pOld = p;
        p = nullptr;
        return pOld;
    }
    void Reset(Selection_140C714D0* pNew, void* pUnread)
    {
        Selection_140C714D0* pOld = p;
        p = pNew;
        if (pOld)
            sub_0000000140C721E0(pUnread, reinterpret_cast<Object_140C721E0*>(pOld));
    }
};
struct StringView_140C714D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;             // 0x08

    StringView_140C714D0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
struct Event_140C71380
{
    void* p00;                              // 0x00
    EnumType_0000000140122310* pTarget;     // 0x08
    SelectionPtr tSelection;                // 0x10
    int nScroll;                            // 0x18
    StringView_140C714D0 tText;             // 0x20
};
struct SharedPtr_140C71380
{
    Event_140C71380* p;                      // 0x00
    RefCount_1400666A0* pRefCount;          // 0x08

    ~SharedPtr_140C71380()
    {
        RefCount_1400666A0* pRef = pRefCount;
        if (pRef && _InterlockedExchangeAdd(&pRef->nUses, -1) == 1)
        {
            pRef->Destroy();
            const long nWeaks = _InterlockedExchangeAdd(&pRef->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRef->DeleteThis();
        }
    }
};
struct Label_140C714D0;
void sub_0000000140612A50(Label_140C714D0* pLabel, const StringView_140C714D0* pText);   // 0x0000000140612A50
struct Panel_140C714D0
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
    virtual EnumType_0000000140122310* GetType();   // +0x58
    char pad008[0x168 - 0x08];
    SelectionPtr pDetails;                // 0x168
    char pad170[0x3E8 - 0x170];
    Label_140C714D0* pLabel;                // 0x3E8

    void Select(Entry_140C714D0* pEntry, int nIndex);   // 0x0000000140C714D0
};
struct Panel_140C71E40;
struct Widget
{
    char pad000[0x178];
    void* pOwner;                            // 0x178
};
Widget* sub_0000000140C71E40(Panel_140C71E40* pThis);   // 0x0000000140C71E40
struct D2UIWidgetStrc;
void sub_00000001405FECC0(D2UIWidgetStrc* pObject);   // 0x00000001405FECC0
void sub_00000001406420D0(void* pOwner, int nIndex, void* pArg1, void* pArg2);   // 0x00000001406420D0
struct Screen_140C71870;
void sub_0000000140C71870(Screen_140C71870* pPanel);   // 0x0000000140C71870

// Takes what was loaded into the panel, when it was loaded for this one: the selection, the line to show and the title.
// 0x0000000140C71380
void sub_0000000140C71380(Panel_140C714D0* pPanel, SharedPtr_140C71380 tEvent)
{
    Event_140C71380* pEvent = tEvent.p;
    if (pPanel && pEvent && pPanel->GetType() == pEvent->pTarget && pEvent->tSelection.p)
    {
        pPanel->pDetails.Reset(pEvent->tSelection.Take(), nullptr);
        pPanel->Select(pPanel->pDetails.p->pEntry, pPanel->pDetails.p->nMode != 0);
        if (pEvent->nScroll > -1)
        {
            Widget* pPage = sub_0000000140C71E40(reinterpret_cast<Panel_140C71E40*>(pPanel));
            if (pPage)
            {
                void* pList = pPage->pOwner;
                if (pList)
                {
                    sub_00000001405FECC0(reinterpret_cast<D2UIWidgetStrc*>(pPage));
                    sub_00000001406420D0(pList, pEvent->nScroll, nullptr, reinterpret_cast<void*>(2));
                }
            }
        }
        else
            sub_00000001405FECC0(reinterpret_cast<D2UIWidgetStrc*>(pPanel));
        if (pPanel->pLabel)
        {
            StringView_140C714D0 tText(pEvent->tText.pData, pEvent->tText.nSize);
            sub_0000000140612A50(pPanel->pLabel, &tText);
            sub_0000000140C71870(reinterpret_cast<Screen_140C71870*>(pPanel));
        }
    }
}
