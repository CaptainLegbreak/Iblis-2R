#include <cstring>
#include <new>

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
void sub_000000014005CDA0(String_140035890* pString, const char* pData, unsigned long long nSize);   // 0x000000014005CDA0
void* sub_000000014005EDE0(void* pString, const char* szFormat, ...);   // 0x000000014005EDE0

// A string with a buffer of its own for up to 15 characters; the top bit of its capacity marks storage it does not own.
struct StringData_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};

struct String_140035890 : StringData_140035890
{
    __forceinline String_140035890()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0xF;
        bNotOwned = 1;
        aBuffer[0] = '\0';
    }
    __forceinline explicit String_140035890(const char* szText)
    {
        sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0);
    }
    __forceinline String_140035890(const String_140035890& tOther)
    {
        sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
    }
    __forceinline String_140035890(String_140035890&& tOther)
    {
        if (*reinterpret_cast<const long long*>(&tOther.nSize + 1) >= 0)
        {
            pData = tOther.pData;
            bNotOwned = 0;
            nSize = tOther.nSize;
            nCapacity = tOther.nCapacity;
            tOther.pData = tOther.aBuffer;
            tOther.nSize = 0;
            tOther.nCapacity = 0xF;
            tOther.bNotOwned = 1;
            tOther.pData[0] = '\0';
        }
        else
            sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
    }
    __forceinline ~String_140035890()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Text_14008DF30;
struct Result_14008DF30;
void sub_000000014008DCB0(Text_14008DF30* pData, Result_14008DF30* pOut);   // 0x000000014008DCB0

struct Text_14008DF30
{
    StringData_140035890 tValue;            // 0x00
    bool bOwned;                            // 0x28

    __forceinline Text_14008DF30(const char* szText, unsigned long long nSize) : bOwned(true)
    {
        sub_000000014005CDA0(static_cast<String_140035890*>(&tValue), szText, nSize);
    }
    __forceinline explicit Text_14008DF30(const String_140035890& tText) : bOwned(true)
    {
        new (&tValue) String_140035890(tText);
    }
    __forceinline Text_14008DF30(String_140035890&& tText) : bOwned(true)
    {
        new (&tValue) String_140035890(static_cast<String_140035890&&>(tText));
    }
    __forceinline ~Text_14008DF30()
    {
        if (bOwned)
            static_cast<String_140035890&>(tValue).~String_140035890();
        bOwned = false;
    }
};

struct Result_14008DF30
{
    union
    {
        String_140035890 tValue;            // 0x00
    };
    bool bOwned;                            // 0x28

    __forceinline Result_14008DF30() : bOwned(false) {}
    __forceinline Result_14008DF30& Assign(Text_14008DF30&& tText)
    {
        sub_000000014008DCB0(&tText, this);
        return *this;
    }
    Result_14008DF30(Result_14008DF30&& tOther);
    ~Result_14008DF30() {}

};

// Assigns a zero-terminated text.
// 0x000000014013E060
static __declspec(noinline) Result_14008DF30& sub_000000014013E060(Result_14008DF30& tResult, const char* const& szText)
{
    return tResult.Assign(Text_14008DF30(String_140035890(szText)));
}

struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;             // 0x08

    StringView_1401EB9D0(const char* szText, unsigned long long nSize) : pData(szText), nSize(nSize) {}
    StringView_1401EB9D0(const StringView_1401EB9D0& tOther) : pData(tOther.pData), nSize(tOther.nSize) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
unsigned long long sub_00000001404C50D0(const StringView_1401EB9D0* pData);   // 0x00000001404C50D0
// iblis: differs the same object under the type this unit uses

template <unsigned long long N>
inline const char* Localize(const char (&szName)[N])
{
    const StringView_1401EB9D0 tName(szName, N - 1);
    return static_cast<const char*>(sub_00000001404C3C50(&tName));
}

inline unsigned long long CountCharacters(StringView_1401EB9D0 tText)
{
    return sub_00000001404C50D0(&tText);
}

inline bool IsSpace(unsigned char c)
{
    return c == ' ' || (c >= '\t' && c <= '\r');
}

union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
void sub_0000000140324E30();   // 0x0000000140324E30

struct ITextTest_140325CF0
{
    virtual void Destroy(int nFlags);
    virtual bool Test(const String_140035890& tText);
};

// A function object: in the slot itself, or on the heap when bit 0 is set.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
    char aStorage[0x40];

    // Builds the pattern of every character a profile name may hold.
    __forceinline Tagged14005F1C0() { sub_0000000140324E30(); }
    __forceinline ~Tagged14005F1C0()
    {
        ITextTest_140325CF0* pObject;
        if (nValue & 1)
        {
            pObject = reinterpret_cast<ITextTest_140325CF0*>(nValue & ~1ull);
            if (pObject != nullptr)
                goto destroy;
            return;
        }
        pObject = reinterpret_cast<ITextTest_140325CF0*>(this);
    destroy:
        pObject->Destroy(0);
        sub_000000014005F1C0(this);
    }
    __forceinline ITextTest_140325CF0* Get()
    {
        return nValue & 1 ? reinterpret_cast<ITextTest_140325CF0*>(nValue & ~1ull) : reinterpret_cast<ITextTest_140325CF0*>(this);
    }
};

inline bool LOOTFILTER_HasInvalidCharacters(const char* szText)
{
    const String_140035890 tText(szText);
    static Tagged14005F1C0 tPattern;
    return !tPattern.Get()->Test(tText);
}

// Checks a loot filter profile's name: empty, longer than 14 characters, with a space at either end or with a character
// outside the allowed scripts, it returns the message to show.
// 0x0000000140325CF0
Result_14008DF30 sub_0000000140325CF0(const StringView_1401EB9D0& tName)
{
    Result_14008DF30 tMessage;
    const unsigned long long nSize = tName.nSize;
    if (nSize < 1)
        sub_000000014013E060(tMessage, Localize("LootFilterEmptyProfileName"));
    else
    {
        const char* szName = tName.pData;
        if (CountCharacters(StringView_1401EB9D0(szName, nSize)) > 14)
        {
            String_140035890 tText;
            const char* szFormat = Localize("LootFilterProfileNameTooLong");
            sub_000000014005EDE0(&tText, szFormat, szName);
            tMessage.Assign(Text_14008DF30(tText));
        }
        else if (IsSpace(szName[0]) || IsSpace(szName[nSize - 1]))
            sub_000000014013E060(tMessage, Localize("LootFilterInvalidCharacters"));
    }
    if (!tMessage.bOwned)
    {
        if (LOOTFILTER_HasInvalidCharacters(tName.pData))
            sub_000000014013E060(tMessage, Localize("LootFilterInvalidCharacters"));
    }
    return tMessage;
}
