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
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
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
void sub_000000014008DCB0(Text_14008DF30* pText, Result_14008DF30* pOut);   // 0x000000014008DCB0

struct Text_14008DF30
{
    StringData_140035890 tValue;            // 0x00
    bool bOwned;                            // 0x28

    __forceinline Text_14008DF30(const char* szText, unsigned long long nLength) : bOwned(true)
    {
        sub_000000014005CDA0(static_cast<String_140035890*>(&tValue), szText, nLength);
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
Result_14008DF30& sub_000000014013E060(Result_14008DF30& tResult, const char* const& szText)
{
    return tResult.Assign(Text_14008DF30(String_140035890(szText)));
}
