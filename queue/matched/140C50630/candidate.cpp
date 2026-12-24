// iblis: std:c++17
#include <string.h>
// The loot filter copy window's messages: copying the chosen rule into the chosen profile, and a new choice of profile.
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
}
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline String_1400357E0(const char* szText);
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength);
    __forceinline String_1400357E0(const String_1400357E0& tOther);
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
__forceinline String_1400357E0::String_1400357E0(const char* szText)
{
    sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0);
}
__forceinline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDB0(this, pText, nLength);
}
__forceinline String_1400357E0::String_1400357E0(const String_1400357E0& tOther)
{
    sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
}
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_0000000140477D70(const StringView* pName);   // 0x0000000140477D70
// iblis: differs the same object under the type this unit uses
inline const char* Localize(const StringView& tKey)
{
    return sub_0000000140477D70(&tKey);
}
struct Widget;
struct WidgetEvent;
void sub_0000000140C6BB70(Widget* pPanel, WidgetEvent* pEvent);   // 0x0000000140C6BB70
struct Input_140C6BD90;
void sub_0000000140C6BD90(Input_140C6BD90* p);   // 0x0000000140C6BD90
struct Event_140C50630
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
};
void Member_14006EFD0(void* pObject);   // 0x0000000140077120
// iblis: differs each member is freed as it stands, whatever it holds
struct Member_140C50630
{
    char aData[0x20];

    ~Member_140C50630() { Member_14006EFD0(this); }
};
// A rule of a loot filter.
struct Entry_140086290
{
    Entry_140086290(const Entry_140086290& tSource);   // 0x00000001400870C0

    char pad00[8];
    String_1400357E0 tName;                 // 0x08
    char pad30[8];
    Member_140C50630 t38;                           // 0x38
    Member_140C50630 t58;                           // 0x58
    Member_140C50630 t78;                           // 0x78
    Member_140C50630 t98;                           // 0x98
    char padB8[8];
    Member_140C50630 tC0;                           // 0xC0
    Member_140C50630 tE0;                           // 0xE0
    char pad100[8];
};
struct Item_14011AD90;
struct Vector_14011AD90
{
    void PushBack(const Item_14011AD90& tValue);   // 0x000000014011AD90

    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
struct Rules_140C50630
{
    Entry_140086290* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
};
struct Entry_140C50850;
struct LootFilter_140C37830
{
    struct Name;
};
struct Table_140C50850
{
    Entry_140C50850* sub_000000014011A2A0(const LootFilter_140C37830::Name* pKey);   // 0x000000014011A2A0
};
struct Item_140C50630
{
    char pad000[0x7A0];
    String_1400357E0 tText;                 // 0x7A0
    char pad7C8[0x90E - 0x7C8];
    bool bHasSelection;                     // 0x90E
    bool bSelectionValid;                   // 0x90F
    char pad910[8];
    String_1400357E0 tSelection;            // 0x918

    String_1400357E0 GetText() const { return bHasSelection && bSelectionValid ? tSelection : tText; }
};
struct Profiles_140C50630
{
    Table_140C50850* pTable;                // 0x00
    Rules_140C50630* pRules;                        // 0x08

    const Entry_140086290* GetRule(unsigned long long nRule) const
    {
        return pRules && nRule < pRules->nSize ? &pRules->pData[nRule] : nullptr;
    }
};
struct Object_140C4D2B0;
void sub_0000000140C4DE00(Object_140C4D2B0* pObject);   // 0x0000000140C4DE00
struct Panel_140C50850;
void sub_0000000140C50850(Panel_140C50850* pThis);   // 0x0000000140C50850
struct Panel_140C50630
{
    char pad000[0x1A0];
    Object_140C4D2B0* pOwner;               // 0x1A0
    Profiles_140C50630* pProfiles;                  // 0x1A8
    char pad1B0[8];
    Item_140C50630* pItem;                          // 0x1B8
    char pad1C0[8];
    unsigned long long nRule;               // 0x1C8
};
inline Vector_14011AD90* FindProfile_140C50630(Profiles_140C50630* pProfiles, const String_1400357E0& tName)
{
    return reinterpret_cast<Vector_14011AD90*>(pProfiles->pTable->sub_000000014011A2A0(reinterpret_cast<const LootFilter_140C37830::Name*>(&tName)));
}

// 0x0000000140C50630
void sub_0000000140C50630(Panel_140C50630* pPanel, Event_140C50630* pEvent)
{
    if (pEvent->nTarget == HashName("LootFilterModalMessage"))
    {
        switch (pEvent->nEvent)
        {
        case 0x63830F62D79AC71AULL:         // "CopyRule"
            if (pPanel->pItem && pPanel->pProfiles)
            {
                if (Vector_14011AD90* pProfile = FindProfile_140C50630(pPanel->pProfiles, pPanel->pItem->GetText()))
                {
                    Entry_140086290 tRule(*pPanel->pProfiles->GetRule(pPanel->nRule));
                    if (pProfile->nSize < 0x20)
                        pProfile->PushBack(reinterpret_cast<const Item_14011AD90&>(tRule));
                    if (pPanel->pOwner)
                        sub_0000000140C4DE00(pPanel->pOwner);
                }
            }
            sub_0000000140C6BD90(reinterpret_cast<Input_140C6BD90*>(pPanel));
            return;
        case 0x66E0C75CE837BE46ULL:         // "UpdateSelectedProfile"
            sub_0000000140C50850(reinterpret_cast<Panel_140C50850*>(pPanel));
            return;
        }
    }
    sub_0000000140C6BB70(reinterpret_cast<Widget*>(pPanel), reinterpret_cast<WidgetEvent*>(pEvent));
}
