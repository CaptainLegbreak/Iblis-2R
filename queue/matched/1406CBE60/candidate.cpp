extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

struct StringView_1401EB9D0
{
    const char* pData;                                 // +0x00
    unsigned long long nSize;                          // +0x08
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline unsigned long long Length_1406CBE60(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}

// A string with a 16-character buffer of its own; the capacity's top bit marks storage it does not own.
struct String_1406CBE60
{
    char* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08
    unsigned long long nCapacity : 63;                 // +0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                                  // +0x18

    explicit String_1406CBE60(const char* szText)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), szText, Length_1406CBE60(szText));
    }
    ~String_1406CBE60()
    {
        if (!bNotOwned)
        {
            char* const pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// The localized text of a name.
inline const char* Localize_1406CBE60(const char* szName)
{
    StringView_1401EB9D0 tName;
    tName.pData = szName;
    const unsigned long long nName = Length_1406CBE60(szName);
    tName.nSize = nName;
    return static_cast<const char*>(sub_00000001404C3C50(&tName));
}

struct WidgetType
{
    char _unk0x00[0x10];
    WidgetType* parent;                                // +0x10
};
WidgetType* sub_000000014066BE80();   // 0x000000014066BE80

struct Widget
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10();
    virtual WidgetType* GetType();                     // 0x58
};
struct Icon_1406CBE60 : Widget
{
    char _unk0x008[0x90 - 0x8];
    int nFrame;                                        // +0x90
};
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
void* sub_00000001406ACEE0();   // 0x00000001406ACEE0

inline bool IsKind_1406CBE60(const WidgetType* pType, const WidgetType* pWanted)
{
    for (; pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// The widget as an icon, or null when it is of another type.
inline Icon_1406CBE60* Cast_1406CBE60(Widget* pWidget)
{
    return static_cast<Icon_1406CBE60*>(pWidget && IsKind_1406CBE60(pWidget->GetType(), sub_000000014066BE80()) ? pWidget : nullptr);
}

struct Status_1406CBE60
{
    int nStatus;                                       // +0x00
    int nFrame;                                        // +0x04
    char szName[0x10];                                 // +0x08
};
struct Data_1406CBE60
{
    char _unk0x0000[0x15C8];
    Status_1406CBE60 aStatuses[4];                 // +0x15C8
};
struct Tooltip_1406CBE60
{
    char _unk0x000[0x9E0];
    char tText[0x28];                                  // +0x9E0
};
struct Bar_1406CBE60
{
    char _unk0x000[0x188];
    Tooltip_1406CBE60* pTooltip;                   // +0x188
    int nStatus;                                       // +0x190

    void SetStatus(int nNewStatus);
};

// Shows a status on the bar's tooltip: its text and the frame of its icon.
// 0x1406CBE60
void Bar_1406CBE60::SetStatus(int nNewStatus)
{
    for (Status_1406CBE60& tStatus : static_cast<Data_1406CBE60*>(sub_00000001406ACEE0())->aStatuses)
    {
        Tooltip_1406CBE60* const pTip = pTooltip;
        if (!pTip || nNewStatus != tStatus.nStatus)
            continue;
        {
            const String_1406CBE60 tText(Localize_1406CBE60(tStatus.szName));
            sub_0000000140069E00(pTip->tText, tText.pData, tText.nSize);
        }
        Icon_1406CBE60* const pIcon = Cast_1406CBE60(reinterpret_cast<Widget*>(
            sub_0000000140667550(reinterpret_cast<Object_0000000140667550*>(pTooltip), "StatusIcon")));
        if (pIcon)
            pIcon->nFrame = tStatus.nFrame;
        nStatus = nNewStatus;
    }
}
