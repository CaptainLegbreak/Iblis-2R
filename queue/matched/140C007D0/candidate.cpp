// Constructor of a named entry over a polymorphic base: the base keeps a short name, a long text and a value; the
// entry adds a label, an optional comment, a key and an optional id taken over from the caller.
#include <cstring>

extern "C" int __cdecl _purecall();   // 0x000000014156F44C

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

struct StringView_14008DAA0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
String_140035890* sub_000000014008DAA0(String_140035890* pString, const StringView_14008DAA0* pSource);   // 0x000000014008DAA0

struct StringView_0000000140C02510
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
String_140035890* sub_0000000140C02510(String_140035890* pString, const StringView_0000000140C02510* pView);   // 0x0000000140C02510

// A string with a 64-byte inline buffer.
struct String64_140C007D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x40];                     // 0x18

    __forceinline String64_140C007D0(const StringView_14008DAA0& tView)
    {
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        nSize = 0;
        pData[0] = '\0';
        const unsigned long long nLength = tView.nSize;
        const char* pSource = tView.pData;
        nCapacity = 0x3F;
        bNotOwned = 1;
        sub_000000014005CEC0((String_140035890*)this, nLength);
        if (nLength)
            memcpy(pData, pSource, nLength);
        pData[nLength] = '\0';
        nSize = nLength;
    }
};

// A string with a 256-byte inline buffer.
struct String256_140C007D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x100];                    // 0x18

    __forceinline String256_140C007D0(const StringView_14008DAA0& tView)
    {
        sub_000000014008DAA0((String_140035890*)this, &tView);
    }
};

// A string with a 56-byte inline buffer.
struct String56_140C007D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x38];                     // 0x18
};

struct OptionalString_140C007D0
{
    String56_140C007D0 tValue;              // 0x00
    bool bHasValue;                         // 0x50

    __forceinline OptionalString_140C007D0(const OptionalString_140C007D0& tOther)
    {
        bHasValue = tOther.bHasValue;
        if (bHasValue)
            sub_0000000140C02510((String_140035890*)&tValue, (const StringView_0000000140C02510*)&tOther.tValue);
    }
};

struct OptionalId_140C007D0
{
    long long nValue;                       // 0x00
    bool bHasValue;                         // 0x08

    __forceinline OptionalId_140C007D0(OptionalId_140C007D0&& tOther)
    {
        bHasValue = tOther.bHasValue;
        if (bHasValue)
            nValue = tOther.nValue;
        tOther.bHasValue = false;
    }
};

struct EntryBase_140C007D0
{
    EntryBase_140C007D0(const StringView_14008DAA0& tName, const StringView_14008DAA0& tText, int nValue)
        : bFlag(false), tName(tName), tText(tText), nValue(nValue), bActive(false)
    {
    }

    virtual void Slot0() = 0;
    virtual void Slot1();   // 0x000000014005F410
    virtual void* Destroy(unsigned int nFlags);

    bool bFlag;                             // 0x08
    String64_140C007D0 tName;               // 0x10
    String256_140C007D0 tText;              // 0x68
    int nValue;                             // 0x180
    int nCount;                             // 0x184
    bool bActive;                           // 0x188
};

struct Entry_140C007D0 : EntryBase_140C007D0
{
    Entry_140C007D0(const StringView_14008DAA0& tName, const StringView_14008DAA0& tText, int nValue,
                    const StringView_14008DAA0& tLabel, long long nKey, OptionalId_140C007D0 tId,
                    OptionalString_140C007D0 tComment);

    void Slot0() override;   // 0x00000001407D64A0
    void* Destroy(unsigned int nFlags) override;

    String64_140C007D0 tLabel;              // 0x190
    OptionalString_140C007D0 tComment;      // 0x1E8
    long long nKey;                         // 0x240
    OptionalId_140C007D0 tId;               // 0x248
};

// non-original: the two Destroy overrides need one marker each, so they are named here with their classes.
struct DestroyMarkers_140C007D0
{
    friend void* EntryBase_140C007D0::Destroy(unsigned int nFlags);   // 0x0000000140658040
    friend void* Entry_140C007D0::Destroy(unsigned int nFlags);   // 0x00000001406580E0
};

// 0x0000000140C007D0
Entry_140C007D0::Entry_140C007D0(const StringView_14008DAA0& tName, const StringView_14008DAA0& tText, int nValue,
                                 const StringView_14008DAA0& tLabel, long long nKey, OptionalId_140C007D0 tId,
                                 OptionalString_140C007D0 tComment)
    : EntryBase_140C007D0(tName, tText, nValue), tLabel(tLabel), tComment(tComment), nKey(nKey), tId(static_cast<OptionalId_140C007D0&&>(tId))
{
}
