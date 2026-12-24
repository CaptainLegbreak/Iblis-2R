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
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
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
void sub_0000000140118C00(Text_140156D70* pText, Result_140156D70* pOut);   // 0x0000000140118C00

struct Text_140156D70
{
    StringData_1400357E0 tValue;            // 0x00
    bool bOwned;                            // 0x28

    __forceinline Text_140156D70(const char* szText, unsigned long long nLength) : bOwned(true)
    {
        sub_000000014005CDB0(static_cast<String_1400357E0*>(&tValue), szText, nLength);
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
Result_140156D70& sub_0000000140118AB0(Result_140156D70& tResult, const char* const& szText)
{
    return tResult.Assign(Text_140156D70(String_1400357E0(szText)));
}
