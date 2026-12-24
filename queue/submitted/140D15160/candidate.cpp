// iblis: std:c++17
#include <string.h>
// The volume options go back to the values from before, none above the master volume, and their sliders show it.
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
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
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
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
// The recorded body of the search, so that the compiler knows which registers it leaves alone, as the link step did.
namespace callee_140667600
{
struct Widget {
    void* virtualTable;
    const char* name;
    unsigned char reserved[72];
    Widget** begin;
    unsigned long long count;
};

static __declspec(noinline) Widget* UI_FindDescendantByName(Widget* root, const char* name)
{
    Widget** end = root->begin + root->count;
    for (Widget** it = root->begin; it != end; ++it) {
        Widget* child = *it;
        const char* left = child->name;
        const char* right = name;
        unsigned int a = static_cast<unsigned char>(*left++);
        unsigned int b = static_cast<unsigned char>(*right++);
        while (a) {
            if (a != b)
                goto searchChildren;
            a = static_cast<unsigned char>(*left++);
            b = static_cast<unsigned char>(*right++);
        }
        if (a == b)
            return child;
    searchChildren:
        Widget* match = UI_FindDescendantByName(child, name);
        if (match)
            return match;
    }
    return nullptr;
}
}
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_00000001406B5A30();   // 0x00000001406B5A30
struct sub_0000000140823E40_Pipe;
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs it hands on the value its second step gives, which this caller uses
struct Object_1408241E0;
void sub_00000001408241E0(Object_1408241E0* pThis);   // 0x00000001408241E0
bool sub_00000001407CCD80(const char* szName, int* pValue);   // 0x00000001407CCD80
struct ScrollController_1406B6360;
void sub_00000001406B6360(ScrollController_1406B6360* pThis, int nValue, bool bManual, bool bNotify);   // 0x00000001406B6360
// What a setting's row calls: held in place or, with its lowest bit set, elsewhere.
struct Call_140D15160
{
    struct Target
    {
        virtual void Slot0();
        virtual int Run(const void* pArgument);
    };
    unsigned long long nTarget;             // 0x00
    char pad08[0x20];

    Target* Get()
    {
        unsigned long long* pStorage = &nTarget;
        if (*reinterpret_cast<unsigned char*>(pStorage) & 1)
            pStorage = reinterpret_cast<unsigned long long*>(*pStorage & ~1ull);
        return reinterpret_cast<Target*>(pStorage);
    }
};
struct Setting_140D15160
{
    char pad00[0xC];
    int nValue;                             // 0x0C
    char pad10[0x48 - 0x10];
    String_140035890 tName;                 // 0x48
    char pad70[0xC8 - 0x70];
    Call_140D15160 tStore;                          // 0xC8
    Call_140D15160 tLimit;                          // 0xF0

    void Apply(Call_140D15160* pStore, int nLimited) { nValue = pStore->Get()->Run(&nLimited); }
    void Set(const unsigned int& nNew)
    {
        Call_140D15160* pStore = &tStore;
        Apply(pStore, tLimit.Get()->Run(&nNew));
        sub_00000001408241E0(reinterpret_cast<Object_1408241E0*>(this));
    }
};
struct Row_140D15160
{
    char pad00[0x10];
    Setting_140D15160* pSetting;                    // 0x10
    const char* szWidget;                   // 0x18
    char pad20[0x20];
    Call_140D15160 tShow;                           // 0x40
};
struct Key_140CE3CA0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
Row_140D15160* sub_0000000140D10430(Widget* pPanel, const Key_140CE3CA0* pName);   // 0x0000000140D10430
// iblis: differs the panel is a widget here, and the entry found is an option's row
struct Slider_140D15160 : Widget
{
    char pad68[0x5B8 - 0x68];
    unsigned int nMaximum;                  // 0x5B8
    char pad5BC[0x5C4 - 0x5BC];
    int nValue;                             // 0x5C4
};
struct Group_140D15160
{
    sub_0000000140823E40_Pipe* pMaster;     // 0x00
    const char** pNames;                    // 0x08
    unsigned long long nNames;              // 0x10
};
inline String_140035890 operator+(String_140035890 tLeft, const char* szRight)
{
    return tLeft.append(szRight, strlen(szRight));
}

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_140D15160(Widget* pPanel, const char* szName)
{
    Widget* pChild = reinterpret_cast<Widget*>(callee_140667600::UI_FindDescendantByName(reinterpret_cast<callee_140667600::Widget*>(pPanel), szName));
    if (pChild)
    {
        WidgetType* pWanted = reinterpret_cast<WidgetType*>(pfnType());
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pChild;
        }
    }
    return nullptr;
}

// 0x0000000140D15160
void sub_0000000140D15160(const Group_140D15160* pGroup, Widget* pPanel)
{
    const unsigned int nMaster = pGroup->pMaster ? sub_0000000140823E40(pGroup->pMaster) : 100;
    for (const char** pp = pGroup->pNames, **ppEnd = pGroup->pNames + pGroup->nNames; pp != ppEnd; ++pp)
    {
        const char* szName = *pp;
        Key_140CE3CA0 tKey;
        tKey.pData = szName;
        unsigned long long nName;
        if (*szName)
            nName = strlen(szName);
        else
            nName = 0;
        tKey.nSize = nName;
        Row_140D15160* pRow = sub_0000000140D10430(pPanel, &tKey);
        if (!pRow)
            continue;
        auto* const pNamed = pRow->pSetting;
        unsigned int nValue = 100;
        const String_140035890 tPrevious = pNamed->tName + " Previous Value";
        sub_00000001407CCD80(tPrevious.pData, reinterpret_cast<int*>(&nValue));
        const unsigned int nNew = nMaster < nValue ? nMaster : nValue;
        auto& tSetting = *pRow->pSetting;
        nValue = nNew;
        tSetting.Set(nValue);
        pRow->tShow.Get()->Run(pPanel);
        if (Slider_140D15160* pSlider = static_cast<Slider_140D15160*>(FindTyped_140D15160<EnumType_000000014014D5A0, sub_00000001406B5A30>(pPanel, pRow->szWidget)))
        {
            pSlider->nMaximum = nMaster;
            sub_00000001406B6360(reinterpret_cast<ScrollController_1406B6360*>(pSlider), pSlider->nValue, true, true);
            sub_00000001406B6360(reinterpret_cast<ScrollController_1406B6360*>(pSlider), nNew, true, true);
        }
    }
}
