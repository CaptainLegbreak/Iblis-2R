struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                    // 0x10
};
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
    virtual WidgetType* GetType();          // +0x58
    char pad008[0x5C4 - 0x08];
    int unitId;                             // 0x5C4
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_0000000140657B40();   // 0x0000000140657B40
// iblis: differs the type records under the name this unit uses
bool sub_000000014075BF80(const char* szName, unsigned int unitId);   // 0x000000014075BF80
struct Setting_140C91B30
{
    char pad00[0x48];
    const char* pName;                      // 0x48
    unsigned long long nName;               // 0x50
};
struct Option_140C91B30
{
    char pad00[0x10];
    Setting_140C91B30* pSetting;             // 0x10
    const char* szWidget;                   // 0x18
};
bool sub_0000000140C8E4D0(Option_140C91B30* pOption, Widget* pRoot);   // 0x0000000140C8E4D0

inline Widget* UI_CastWidget(Widget* pWidget, WidgetType* (*pfnType)())
{
    if (!pWidget) return nullptr;
        WidgetType* pWanted = pfnType();
        WidgetType* pType = pWidget->GetType();
        while (pType) { if (pType == pWanted) return pWidget; pType = pType->parent; }
    return nullptr;
}

inline String_1400357E0 GetKey(const Option_140C91B30* p) { return String_1400357E0(p->pSetting->pName, p->pSetting->nName).append(" Previous Value", 15); }
// Keeps the value the option's widget has now as its previous one and applies the option.
// 0x0000000140C91B30
bool sub_0000000140C91B30(Option_140C91B30* pOption, Widget* pRoot)
{
    Widget* pWidget = UI_CastWidget(UI_FindDescendantByName(pRoot, pOption->szWidget), sub_0000000140657B40);
    bool bResult = false;
    if (pWidget)
    {
    const String_1400357E0& tName = GetKey(pOption);
    sub_000000014075BF80(tName.pData, pWidget->unitId);
    bResult = sub_0000000140C8E4D0(pOption, pRoot);
    }
    return bResult;
}
