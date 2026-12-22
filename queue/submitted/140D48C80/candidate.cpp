extern "C" int __cdecl memcmp(const void* pFirst, const void* pSecond, unsigned long long nSize);
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    bool Equals(const String_140035890& tOther) const
    {
        const unsigned long long nLeft = nSize;
        struct { unsigned long long v; } w_nRight;   // non-original: a one-member struct decides the registers
        w_nRight.v = tOther.nSize;
        unsigned long long n = w_nRight.v >= nLeft ? nLeft : w_nRight.v;
        if (n)
        {
            int nOrder = memcmp(pData, tOther.pData, n);
            if (nOrder)
                return false;
        }
        return (int)nLeft - (int)w_nRight.v == 0;
    }
    String_140035890() = default;
    __forceinline String_140035890(const String_140035890& tOther) { sub_000000014005CDA0(this, tOther.pData, tOther.nSize); }
    ~String_140035890()
    {
        if ((nCapacity & 0x8000000000000000ull) == 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual WidgetType* type() = 0;
};
Widget* UI_FindDescendantByName(Widget* root, const char* name); // 0x140667600
WidgetType* sub_00000001406C5290();   // 0x00000001406C5290
// iblis: differs the type is compared with each of the widget's types here
bool sub_000000014008C7B0();   // 0x000000014008C7B0

struct Dropdown_140D48C80 : Widget
{
    char unk0x08[0x7A0 - 0x08];
    String_140035890 tText;                 // 0x7A0
    char unk0x7C8[0x90E - 0x7C8];
    bool bHasSelection;                     // 0x90E
    bool bSelectionValid;                   // 0x90F
    char unk0x910[8];
    String_140035890 tSelection;            // 0x918

    String_140035890 GetText() const
    {
        const String_140035890* p;
        if (!bHasSelection || (p = &tSelection, !bSelectionValid))
            p = &tText;
        return *p;
    }
};
struct Panel_140D48C80 : Widget
{
    char unk0x08[0x27D0 - 0x08];
    String_140035890 aVersionNames[4];      // 0x27D0
};

inline Dropdown_140D48C80* AsDropdown(Widget* pWidget)
{
    if (!pWidget)
        return nullptr;
    WidgetType* pExpected = sub_00000001406C5290();
    for (WidgetType* pType = pWidget->type(); pType; pType = pType->parent)
    {
        if (pType == pExpected)
            return static_cast<Dropdown_140D48C80*>(pWidget);
    }
    return nullptr;
}

inline unsigned char DefaultVersion() { return (sub_000000014008C7B0() ? 1 : 0) + 2; }

// The game version picked in the panel's dropdown (1 to 4 by name): 3 or 2, by 0x14008C7B0, when there is no dropdown or the pick is out of range.
// 0x0000000140D48C80
unsigned char sub_0000000140D48C80(Panel_140D48C80* pPanel)
{
    Dropdown_140D48C80* pDropdown = AsDropdown(UI_FindDescendantByName(pPanel, "GameVersionDropdown"));
    if (!pDropdown)
        return DefaultVersion();
    const String_140035890 tText = pDropdown->GetText();
    unsigned char nVersion = DefaultVersion();
    for (int i = 0; i < 4; ++i)
    {
        if (pPanel->aVersionNames[i].Equals(tText))
            nVersion = (unsigned char)(i + 1);
    }
    if (nVersion < 1 || nVersion > 3)
        nVersion = DefaultVersion();
    return nVersion;
}
