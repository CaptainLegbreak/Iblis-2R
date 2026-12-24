// iblis: std:c++17
#include <string.h>
// The loot filter import window's messages: pasting the text from the clipboard, and importing the filter it holds.
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_00000001400649B0(szName, 0xCBF29CE484222325ull);
}
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_140035890()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline String_140035890(const char* szText);
    __forceinline String_140035890(const char* pText, unsigned long long nLength);
    __forceinline ~String_140035890()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0
__forceinline String_140035890::String_140035890(const char* szText)
{
    sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0);
}
__forceinline String_140035890::String_140035890(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDA0(this, pText, nLength);
}
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_00000001404C3C50(const StringView* pName);   // 0x00000001404C3C50
// iblis: differs the same object under the type this unit uses
inline const char* Localize(const StringView& tKey)
{
    return sub_00000001404C3C50(&tKey);
}
struct Element_1400964F0
{
    char unk0x00[0x108];
};
void sub_00000001400964F0(Element_1400964F0* pFirst, Element_1400964F0* pLast);   // 0x00000001400964F0

// A loot filter as it is read: its rules and its name.
struct LootFilter_140CB3FB0
{
    struct Rules
    {
        Element_1400964F0* pData;           // 0x00
        unsigned long long nSize;           // 0x08
        long long nCapacity;                // 0x10
        __forceinline Rules() : pData(nullptr), nSize(0), nCapacity(0) {}
        __forceinline ~Rules()
        {
            sub_00000001400964F0(pData, pData + nSize);
            if (nCapacity >= 0)
            {
                Element_1400964F0* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
        }
    } tRules;
    struct Name
    {
        char* pData;                        // 0x18
        unsigned long long nSize;           // 0x20
        long long nCapacity;                // 0x28
        char aBuffer[16];                   // 0x30
        __forceinline Name()
        {
            nSize = 0;
            pData = aBuffer;
            nCapacity = 0x800000000000000Full;
            pData[0] = '\0';
        }
        __forceinline ~Name()
        {
            if (nCapacity >= 0)
            {
                char* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
        }
    } tName;

    __forceinline LootFilter_140CB3FB0() {}
};
struct Member_000000014006A120
{
    ~Member_000000014006A120();   // 0x000000014006A120
    char aData[0x40];
};
struct Object_00000001407C68F0
{
    Object_00000001407C68F0();   // 0x0000000140069180
    ~Object_00000001407C68F0() { Clear(); }
    void Clear();   // 0x0000000140069EC0

    char aHead[0x20];                       // 0x00
    Member_000000014006A120 tMember;        // 0x20
};
bool sub_00000001407C8A30(Object_00000001407C68F0* pJson, const char* szText, unsigned long long nLength, const char* szPath);   // 0x00000001407C8A30
// iblis: differs the same object under the type this unit uses
bool sub_0000000140187600(Object_00000001407C68F0* pJson, LootFilter_140CB3FB0* pFilter);   // 0x0000000140187600
struct Widget;
struct WidgetEvent;
void sub_0000000140CEC680(Widget* pPanel, WidgetEvent* pEvent);   // 0x0000000140CEC680
struct Input_140CEC8A0;
void sub_0000000140CEC8A0(Input_140CEC8A0* p);   // 0x0000000140CEC8A0
struct Event_140CB3B70
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
};
char* sub_0000000140BBA460();   // 0x0000000140BBA460
void sub_0000000140CB3D80(struct Panel_140CB3B70* pPanel, const String_140035890* pText);   // 0x0000000140CB3D80
struct Filters_140D17840;
bool sub_0000000140D17840(Filters_140D17840* pFilters, LootFilter_140CB3FB0* pFilter);   // 0x0000000140D17840
struct Object_140CC84C0;
void sub_0000000140CC8F10(Object_140CC84C0* pObject);   // 0x0000000140CC8F10
// iblis: differs it takes the window, which its definition names as this
struct Panel_140CB3B70
{
    char pad000[0x1A0];
    Object_140CC84C0* pOwner;                           // 0x1A0
    Filters_140D17840* pFilters;            // 0x1A8
    char* pText;                            // 0x1B0
    unsigned long long nText;               // 0x1B8
};

inline bool ReadFilter_140CB3B70(const Panel_140CB3B70* pThis, LootFilter_140CB3FB0* pFilter)
{
    bool bRead = false;
    Object_00000001407C68F0 tJson;
    if (sub_00000001407C8A30(&tJson, pThis->pText, pThis->nText, "unknown file"))
        bRead = sub_0000000140187600(&tJson, pFilter);
    return bRead;
}

// 0x0000000140CB3B70
void sub_0000000140CB3B70(Panel_140CB3B70* pPanel, Event_140CB3B70* pEvent)
{
    if (pEvent->nTarget == HashName("LootFilterModalMessage"))
    {
        switch (pEvent->nEvent)
        {
        case 0x02444B27D6083961ULL:         // "ImportProfile"
        {
            LootFilter_140CB3FB0 tFilter;
            if (ReadFilter_140CB3B70(pPanel, &tFilter) && sub_0000000140D17840(pPanel->pFilters, &tFilter) && pPanel->pOwner)
            {
                sub_0000000140CC8F10(pPanel->pOwner);
                sub_0000000140CEC8A0(reinterpret_cast<Input_140CEC8A0*>(pPanel));
            }
            pPanel->pText[0] = 0;
            pPanel->nText = 0;
            break;
        }
        case 0xA2BB52A43C1ED8D6ULL:         // "PasteFromClipboard"
            if (const char* szText = sub_0000000140BBA460())
            {
                String_140035890 tText(szText);
                sub_0000000140CB3D80(pPanel, &tText);
            }
            break;
        }
    }
    else
        sub_0000000140CEC680(reinterpret_cast<Widget*>(pPanel), reinterpret_cast<WidgetEvent*>(pEvent));
}
