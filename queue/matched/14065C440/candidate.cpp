extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

struct StringView_1401A9400
{
    const char* pData;                                 // +0x00
    unsigned long long nSize;                          // +0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline unsigned long long Length_14065C440(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}

// A string with a 16-character buffer of its own; the capacity's top bit marks storage it does not own.
struct String_14065C440
{
    char* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08
    unsigned long long nCapacity : 63;                 // +0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                                  // +0x18

    explicit String_14065C440(const char* szText)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), szText, Length_14065C440(szText));
    }
    ~String_14065C440()
    {
        if (!bNotOwned)
        {
            char* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The localized text of a name.
inline const char* Localize_14065C440(const char* szName)
{
    StringView_1401A9400 tName;
    tName.pData = szName;
    const unsigned long long nName = Length_14065C440(szName);
    tName.nSize = nName;
    return static_cast<const char*>(sub_0000000140477D70(&tName));
}

struct WidgetType
{
    char _unk0x00[0x10];
    WidgetType* parent;                                // +0x10
};
WidgetType* sub_00000001405FC540();   // 0x00000001405FC540

struct Widget
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10();
    virtual WidgetType* GetType();                     // 0x58
};
struct Icon_14065C440 : Widget
{
    char _unk0x008[0x90 - 0x8];
    int nFrame;                                        // +0x90
};
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
void* sub_000000014063D720();   // 0x000000014063D720

inline bool IsKind_14065C440(const WidgetType* pType, const WidgetType* pWanted)
{
    for (; pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// The widget as an icon, or null when it is of another type.
inline Icon_14065C440* Cast_14065C440(Widget* pWidget)
{
    return static_cast<Icon_14065C440*>(pWidget && IsKind_14065C440(pWidget->GetType(), sub_00000001405FC540()) ? pWidget : nullptr);
}

struct Status_14065C440
{
    int nStatus;                                       // +0x00
    int nFrame;                                        // +0x04
    char szName[0x10];                                 // +0x08
};
struct Data_14065C440
{
    char _unk0x0000[0x13C8];
    Status_14065C440 aStatuses[4];                 // +0x15C8
};
struct Tooltip_14065C440
{
    char _unk0x000[0x9E0];
    char tText[0x28];                                  // +0x9E0
};
struct Bar_14065C440
{
    char _unk0x000[0x188];
    Tooltip_14065C440* pTooltip;                   // +0x188
    int nStatus;                                       // +0x190

    void SetStatus(int nNewStatus);
};

// Shows a status on the bar's tooltip: its text and the frame of its icon.
// 0x14065C440
void Bar_14065C440::SetStatus(int nNewStatus)
{
    for (Status_14065C440& tStatus : static_cast<Data_14065C440*>(sub_000000014063D720())->aStatuses)
    {
        Tooltip_14065C440* const pTip = pTooltip;
        if (!pTip || nNewStatus != tStatus.nStatus)
            continue;
        {
            const String_14065C440 tText(Localize_14065C440(tStatus.szName));
            sub_00000001400648B0(pTip->tText, tText.pData, tText.nSize);
        }
        Icon_14065C440* const pIcon = Cast_14065C440(reinterpret_cast<Widget*>(
            sub_00000001405F7C10(reinterpret_cast<Object_00000001405F7C10*>(pTooltip), "StatusIcon")));
        if (pIcon)
            pIcon->nFrame = tStatus.nFrame;
        nStatus = nNewStatus;
    }
}
