// Shows the "SharedStashCantInsertItem" message (looked up in the string table) with the UI's current message style
// and no extra options.
extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_14008DCB0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    __forceinline String_14008DCB0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength);
    }
    __forceinline String_14008DCB0(const char* szText)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), szText, *szText ? strlen(szText) : 0);
    }
    __forceinline String_14008DCB0(const String_14008DCB0& other)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), other.pData, other.nSize);
    }
    ~String_14008DCB0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct StringView_1401EB9D0
{
    const char* pData;
    unsigned long long nSize;
    StringView_1401EB9D0() {}
    StringView_1401EB9D0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

__forceinline const char* Localize_14016B2D0(const StringView_1401EB9D0& tKey)
{
    return (const char*)sub_00000001404C3C50(&tKey);
}

struct MessageStyle_14016B2D0
{
    int nKind;                              // 0x00
    String_14008DCB0 tFont;                 // 0x08
};

struct Option_14016B2D0
{
    void* pValue;                           // 0x00
    bool bSet;                              // 0x08

    Option_14016B2D0() : bSet(false) {}
    Option_14016B2D0(const Option_14016B2D0& other) : pValue(other.pValue), bSet(other.bSet) {}
    ~Option_14016B2D0() {}
};

struct UI_14065E330
{
    char pad000[0xC3AC0];
    MessageStyle_14016B2D0 tMessageStyle;   // 0xC3AC0
};
UI_14065E330* sub_000000014065E330();   // 0x000000014065E330
// iblis: differs the UI object, seen through the field this unit reads
void sub_000000014065E980(UI_14065E330* pUI, const String_14008DCB0& tText, int nButtons, int nFlags, MessageStyle_14016B2D0 tStyle,
                          Option_14016B2D0 tFirst, Option_14016B2D0 tSecond, Option_14016B2D0 tThird, Option_14016B2D0 tFourth, bool bModal);   // 0x000000014065E980

// 0x000000014016B2D0
void sub_000000014016B2D0()
{
    UI_14065E330* pUI = sub_000000014065E330();
    sub_000000014065E980(pUI, String_14008DCB0(Localize_14016B2D0(StringView_1401EB9D0("SharedStashCantInsertItem", 0x19))), 1, 0, pUI->tMessageStyle,
                         Option_14016B2D0(), Option_14016B2D0(), Option_14016B2D0(), Option_14016B2D0(), false);
}
