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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pData, unsigned long long nSize);   // 0x000000014005CDB0
void* sub_0000000140084AD0(void* pString, const char* szFormat, ...);   // 0x0000000140084AD0

// A string with a buffer of its own for up to 15 characters; the top bit of its capacity marks storage it does not own.
struct StringData_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};

struct String_1400357E0 : StringData_1400357E0
{
    __forceinline String_1400357E0()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0xF;
        bNotOwned = 1;
        aBuffer[0] = '\0';
    }
    __forceinline explicit String_1400357E0(const char* szText)
    {
        sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0);
    }
    __forceinline String_1400357E0(const String_1400357E0& tOther)
    {
        sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
    }
    __forceinline String_1400357E0(String_1400357E0&& tOther)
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
            sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
    }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Text_140156D70;
struct Result_140156D70;
void sub_0000000140118C00(Text_140156D70* pData, Result_140156D70* pOut);   // 0x0000000140118C00

struct Text_140156D70
{
    StringData_1400357E0 tValue;            // 0x00
    bool bOwned;                            // 0x28

    __forceinline Text_140156D70(const char* szText, unsigned long long nSize) : bOwned(true)
    {
        sub_000000014005CDB0(static_cast<String_1400357E0*>(&tValue), szText, nSize);
    }
    __forceinline explicit Text_140156D70(const String_1400357E0& tText) : bOwned(true)
    {
        new (&tValue) String_1400357E0(tText);
    }
    __forceinline Text_140156D70(String_1400357E0&& tText) : bOwned(true)
    {
        new (&tValue) String_1400357E0(static_cast<String_1400357E0&&>(tText));
    }
    __forceinline ~Text_140156D70()
    {
        if (bOwned)
            static_cast<String_1400357E0&>(tValue).~String_1400357E0();
        bOwned = false;
    }
};

struct Result_140156D70
{
    union
    {
        String_1400357E0 tValue;            // 0x00
    };
    bool bOwned;                            // 0x28

    __forceinline Result_140156D70() : bOwned(false) {}
    __forceinline Result_140156D70& Assign(Text_140156D70&& tText)
    {
        sub_0000000140118C00(&tText, this);
        return *this;
    }
    Result_140156D70(Result_140156D70&& tOther);
    ~Result_140156D70() {}

};

// Assigns a zero-terminated text.
// 0x0000000140118AB0
static __declspec(noinline) Result_140156D70& sub_0000000140118AB0(Result_140156D70& tResult, const char* const& szText)
{
    return tResult.Assign(Text_140156D70(String_1400357E0(szText)));
}

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;             // 0x08

    StringView_1401A9400(const char* szText, unsigned long long nSize) : pData(szText), nSize(nSize) {}
    StringView_1401A9400(const StringView_1401A9400& tOther) : pData(tOther.pData), nSize(tOther.nSize) {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
unsigned long long sub_0000000140479150(const StringView_1401A9400* pData);   // 0x0000000140479150
// iblis: differs the same object under the type this unit uses

template <unsigned long long N>
inline const char* Localize(const char (&szName)[N])
{
    const StringView_1401A9400 tName(szName, N - 1);
    return static_cast<const char*>(sub_0000000140477D70(&tName));
}

inline unsigned long long CountCharacters(StringView_1401A9400 tText)
{
    return sub_0000000140479150(&tText);
}

inline bool IsSpace(unsigned char c)
{
    return c == ' ' || (c >= '\t' && c <= '\r');
}

union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
void sub_00000001402DB940();   // 0x00000001402DB940

struct ITextTest_1402DC800
{
    virtual void Destroy(int nFlags);
    virtual bool Test(const String_1400357E0& tText);
};

// A function object: in the slot itself, or on the heap when bit 0 is set.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
    char aStorage[0x40];

    // Builds the pattern of every character a profile name may hold.
    __forceinline Tagged14005F1C0() { sub_00000001402DB940(); }
    __forceinline ~Tagged14005F1C0()
    {
        ITextTest_1402DC800* pObject;
        if (nValue & 1)
        {
            pObject = reinterpret_cast<ITextTest_1402DC800*>(nValue & ~1ull);
            if (pObject != nullptr)
                goto destroy;
            return;
        }
        pObject = reinterpret_cast<ITextTest_1402DC800*>(this);
    destroy:
        pObject->Destroy(0);
        sub_000000014005EF70(this);
    }
    __forceinline ITextTest_1402DC800* Get()
    {
        return nValue & 1 ? reinterpret_cast<ITextTest_1402DC800*>(nValue & ~1ull) : reinterpret_cast<ITextTest_1402DC800*>(this);
    }
};

inline bool LOOTFILTER_HasInvalidCharacters(const char* szText)
{
    const String_1400357E0 tText(szText);
    static Tagged14005F1C0 tPattern;
    return !tPattern.Get()->Test(tText);
}

// Checks a loot filter profile's name: empty, longer than 14 characters, with a space at either end or with a character
// outside the allowed scripts, it returns the message to show.
// 0x00000001402DC800
Result_140156D70 sub_00000001402DC800(const StringView_1401A9400& tName)
{
    Result_140156D70 tMessage;
    const unsigned long long nSize = tName.nSize;
    if (nSize < 1)
        sub_0000000140118AB0(tMessage, Localize("LootFilterEmptyProfileName"));
    else
    {
        const char* szName = tName.pData;
        if (CountCharacters(StringView_1401A9400(szName, nSize)) > 14)
        {
            String_1400357E0 tText;
            const char* szFormat = Localize("LootFilterProfileNameTooLong");
            sub_0000000140084AD0(&tText, szFormat, szName);
            tMessage.Assign(Text_140156D70(tText));
        }
        else if (IsSpace(szName[0]) || IsSpace(szName[nSize - 1]))
            sub_0000000140118AB0(tMessage, Localize("LootFilterInvalidCharacters"));
    }
    if (!tMessage.bOwned)
    {
        if (LOOTFILTER_HasInvalidCharacters(tName.pData))
            sub_0000000140118AB0(tMessage, Localize("LootFilterInvalidCharacters"));
    }
    return tMessage;
}
