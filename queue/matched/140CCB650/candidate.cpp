// iblis: std:c++17
#include <string.h>
// The loot filter copy window's messages: copying the chosen rule into the chosen profile, and a new choice of profile.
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
    __forceinline String_140035890(const String_140035890& tOther);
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
__forceinline String_140035890::String_140035890(const String_140035890& tOther)
{
    sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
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
struct Widget;
struct WidgetEvent;
void sub_0000000140CEC680(Widget* pPanel, WidgetEvent* pEvent);   // 0x0000000140CEC680
struct Input_140CEC8A0;
void sub_0000000140CEC8A0(Input_140CEC8A0* p);   // 0x0000000140CEC8A0
struct Event_140CCB650
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
};
void Member_140079D20(void* pObject);   // 0x0000000140085E30
// iblis: differs each member is freed as it stands, whatever it holds
struct Member_140CCB650
{
    char aData[0x20];

    ~Member_140CCB650() { Member_140079D20(this); }
};
// A rule of a loot filter.
struct Entry_1400968E0
{
    Entry_1400968E0(const Entry_1400968E0& tSource);   // 0x0000000140097710

    char pad00[8];
    String_140035890 tName;                 // 0x08
    char pad30[8];
    Member_140CCB650 t38;                           // 0x38
    Member_140CCB650 t58;                           // 0x58
    Member_140CCB650 t78;                           // 0x78
    Member_140CCB650 t98;                           // 0x98
    char padB8[8];
    Member_140CCB650 tC0;                           // 0xC0
    Member_140CCB650 tE0;                           // 0xE0
    char pad100[8];
};
struct Item_1401401B0;
struct Vector_1401401B0
{
    void PushBack(const Item_1401401B0& tValue);   // 0x00000001401401B0

    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
struct Rules_140CCB650
{
    Entry_1400968E0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
};
struct Entry_140CCB870;
struct LootFilter_140CB3FB0
{
    struct Name;
};
struct Table_140CCB870
{
    Entry_140CCB870* sub_000000014013F6E0(const LootFilter_140CB3FB0::Name* pKey);   // 0x000000014013F6E0
};
struct Item_140CCB650
{
    char pad000[0x7A0];
    String_140035890 tText;                 // 0x7A0
    char pad7C8[0x90E - 0x7C8];
    bool bHasSelection;                     // 0x90E
    bool bSelectionValid;                   // 0x90F
    char pad910[8];
    String_140035890 tSelection;            // 0x918

    String_140035890 GetText() const { return bHasSelection && bSelectionValid ? tSelection : tText; }
};
struct Profiles_140CCB650
{
    Table_140CCB870* pTable;                // 0x00
    Rules_140CCB650* pRules;                        // 0x08

    const Entry_1400968E0* GetRule(unsigned long long nRule) const
    {
        return pRules && nRule < pRules->nSize ? &pRules->pData[nRule] : nullptr;
    }
};
struct Object_140CC84C0;
void sub_0000000140CC9010(Object_140CC84C0* pObject);   // 0x0000000140CC9010
struct Panel_140CCB870;
void sub_0000000140CCB870(Panel_140CCB870* pThis);   // 0x0000000140CCB870
struct Panel_140CCB650
{
    char pad000[0x1A0];
    Object_140CC84C0* pOwner;               // 0x1A0
    Profiles_140CCB650* pProfiles;                  // 0x1A8
    char pad1B0[8];
    Item_140CCB650* pItem;                          // 0x1B8
    char pad1C0[8];
    unsigned long long nRule;               // 0x1C8
};
inline Vector_1401401B0* FindProfile_140CCB650(Profiles_140CCB650* pProfiles, const String_140035890& tName)
{
    return reinterpret_cast<Vector_1401401B0*>(pProfiles->pTable->sub_000000014013F6E0(reinterpret_cast<const LootFilter_140CB3FB0::Name*>(&tName)));
}

// 0x0000000140CCB650
void sub_0000000140CCB650(Panel_140CCB650* pPanel, Event_140CCB650* pEvent)
{
    if (pEvent->nTarget == HashName("LootFilterModalMessage"))
    {
        switch (pEvent->nEvent)
        {
        case 0x63830F62D79AC71AULL:         // "CopyRule"
            if (pPanel->pItem && pPanel->pProfiles)
            {
                if (Vector_1401401B0* pProfile = FindProfile_140CCB650(pPanel->pProfiles, pPanel->pItem->GetText()))
                {
                    Entry_1400968E0 tRule(*pPanel->pProfiles->GetRule(pPanel->nRule));
                    if (pProfile->nSize < 0x20)
                        pProfile->PushBack(reinterpret_cast<const Item_1401401B0&>(tRule));
                    if (pPanel->pOwner)
                        sub_0000000140CC9010(pPanel->pOwner);
                }
            }
            sub_0000000140CEC8A0(reinterpret_cast<Input_140CEC8A0*>(pPanel));
            return;
        case 0x66E0C75CE837BE46ULL:         // "UpdateSelectedProfile"
            sub_0000000140CCB870(reinterpret_cast<Panel_140CCB870*>(pPanel));
            return;
        }
    }
    sub_0000000140CEC680(reinterpret_cast<Widget*>(pPanel), reinterpret_cast<WidgetEvent*>(pEvent));
}
