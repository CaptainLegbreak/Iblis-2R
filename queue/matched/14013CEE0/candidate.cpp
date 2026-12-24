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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_140118C00
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    __forceinline String_140118C00(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength);
    }
    __forceinline String_140118C00(const char* szText)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), szText, *szText ? strlen(szText) : 0);
    }
    __forceinline String_140118C00(const String_140118C00& other)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), other.pData, other.nSize);
    }
    ~String_140118C00()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct StringView_1401A9400
{
    const char* pData;
    unsigned long long nSize;
    StringView_1401A9400() {}
    StringView_1401A9400(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

__forceinline const char* Localize_14013CEE0(const StringView_1401A9400& tKey)
{
    return (const char*)sub_0000000140477D70(&tKey);
}

struct MessageStyle_14013CEE0
{
    int nKind;                              // 0x00
    String_140118C00 tFont;                 // 0x08
};

struct Option_14013CEE0
{
    void* pValue;                           // 0x00
    bool bSet;                              // 0x08

    Option_14013CEE0() : bSet(false) {}
    Option_14013CEE0(const Option_14013CEE0& other) : pValue(other.pValue), bSet(other.bSet) {}
    ~Option_14013CEE0() {}
};

struct UI_1405EE970
{
    char pad000[0xC3AC0];
    MessageStyle_14013CEE0 tMessageStyle;   // 0xC3AC0
};
UI_1405EE970* sub_00000001405EE970();   // 0x00000001405EE970
// iblis: differs the UI object, seen through the field this unit reads
void sub_00000001405EEFC0(UI_1405EE970* pUI, const String_140118C00& tText, int nButtons, int nFlags, MessageStyle_14013CEE0 tStyle,
                          Option_14013CEE0 tFirst, Option_14013CEE0 tSecond, Option_14013CEE0 tThird, Option_14013CEE0 tFourth, bool bModal);   // 0x00000001405EEFC0

// 0x000000014013CEE0
void sub_000000014013CEE0()
{
    UI_1405EE970* pUI = sub_00000001405EE970();
    sub_00000001405EEFC0(pUI, String_140118C00(Localize_14013CEE0(StringView_1401A9400("SharedStashCantInsertItem", 0x19))), 1, 0, pUI->tMessageStyle,
                         Option_14013CEE0(), Option_14013CEE0(), Option_14013CEE0(), Option_14013CEE0(), false);
}
