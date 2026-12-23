struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct EnumType_000000014014D5A0
{
    unsigned char reserved[16];
    EnumType_000000014014D5A0* pBase;     // 0x10
};
EnumType_000000014014D5A0* sub_0000000140675C90();   // 0x0000000140675C90

struct Panel_1406770C0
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
    virtual EnumType_000000014014D5A0* GetType();   // 0x58
    char pad08[0x80];
    char aText[0x28];                       // 0x88

    void sub_00000001406770C0();            // 0x00000001406770C0
};

struct String_140D139A0
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x10];                     // 0x18

    ~String_140D139A0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pText;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
String_140D139A0* sub_00000001400D7BD0(String_140D139A0* pOut, int nValue);   // 0x00000001400D7BD0

struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
int sub_00000001401501D0(bool bFlag, int nId, int nInstance);    // 0x00000001401501D0
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

inline Panel_1406770C0* CastText_140CCF080(Panel_1406770C0* pWidget)
{
    if (!pWidget)
        return nullptr;
    EnumType_000000014014D5A0* pExpected = sub_0000000140675C90();
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
        if (pType == pExpected)
            return pWidget;
    return nullptr;
}

// Shows the key bound to the action on the widget's hotkey label, or hides the label when no key is bound.
// 0x0000000140CCF080
void sub_0000000140CCF080(void* pUnused, D2Object140D33A80Strc* pWidget, bool bFlag, int nId, int nInstance)
{
    const int nKey = sub_00000001401501D0(bFlag, nId, nInstance);
    Panel_1406770C0* pText = CastText_140CCF080((Panel_1406770C0*)((void*)UI_FindDescendantByName((Object_0000000140667550*)pWidget, "HotkeyText")));
    if (!pText)
        return;
    const bool bBound = nKey >= 0;
    pText->SetEnabled(bBound);
    pText->SetVisible(bBound);
    if (nKey >= 0)
    {
        String_140D139A0 tName;
        String_140D139A0* pName = sub_00000001400D7BD0(&tName, nKey);
        ((String_140035890*)(pText->aText))->assign(pName->pText, pName->nLength);
        pText->sub_00000001406770C0();
    }
}
