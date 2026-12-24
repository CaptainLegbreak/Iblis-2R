struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct EnumType_0000000140122310
{
    unsigned char reserved[16];
    EnumType_0000000140122310* pBase;     // 0x10
};
EnumType_0000000140122310* sub_00000001406063D0();   // 0x00000001406063D0

struct Panel_140607800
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
    virtual void SetVisible(bool bVisible);     // 0x48
    virtual void SetEnabled(bool bEnabled);     // 0x50
    virtual EnumType_0000000140122310* GetType();   // 0x58
    char pad08[0x80];
    char aText[0x28];                       // 0x88

    void sub_0000000140607800();            // 0x0000000140607800
};

struct String_140C90F30
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x10];                     // 0x18

    ~String_140C90F30()
    {
        if (!bNotOwned)
        {
            void* pMemory = pText;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
String_140C90F30* sub_00000001400C03C0(String_140C90F30* pOut, int nValue);   // 0x00000001400C03C0

struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
int sub_0000000140125080(bool bFlag, int nId, int nInstance);    // 0x0000000140125080
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

inline Panel_140607800* CastText_140C53FA0(Panel_140607800* pWidget)
{
    if (!pWidget)
        return nullptr;
    EnumType_0000000140122310* pExpected = sub_00000001406063D0();
    for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
        if (pType == pExpected)
            return pWidget;
    return nullptr;
}

// Shows the key bound to the action on the widget's hotkey label, or hides the label when no key is bound.
// 0x0000000140C53FA0
void sub_0000000140C53FA0(void* pUnused, D2Object140CB0CD0Strc* pWidget, bool bFlag, int nId, int nInstance)
{
    const int nKey = sub_0000000140125080(bFlag, nId, nInstance);
    Panel_140607800* pText = CastText_140C53FA0((Panel_140607800*)((void*)UI_FindDescendantByName((Object_00000001405F7C10*)pWidget, "HotkeyText")));
    if (!pText)
        return;
    const bool bBound = nKey >= 0;
    pText->SetEnabled(bBound);
    pText->SetVisible(bBound);
    if (nKey >= 0)
    {
        String_140C90F30 tName;
        String_140C90F30* pName = sub_00000001400C03C0(&tName, nKey);
        ((String_1400357E0*)(pText->aText))->assign(pName->pText, pName->nLength);
        pText->sub_0000000140607800();
    }
}
