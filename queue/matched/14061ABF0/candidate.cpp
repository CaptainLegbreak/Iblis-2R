extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

struct StringView_1401A9400
{
    const char* pData;                                 // +0x00
    unsigned long long nSize;                          // +0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);   // 0x00000001414E2DA0
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline unsigned long long Length_14061ABF0(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}

// A string with a 16-character buffer of its own; the capacity's top bit marks storage it does not own.
struct String_14061ABF0
{
    char* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08
    unsigned long long nCapacity : 63;                 // +0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                                  // +0x18

    explicit String_14061ABF0(const char* szText)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), szText, Length_14061ABF0(szText));
    }
    ~String_14061ABF0()
    {
        if (!bNotOwned)
        {
            char* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The localized text of a name.
inline const char* Localize_14061ABF0(const char* szName, unsigned long long nName)
{
    StringView_1401A9400 tName;
    tName.pData = szName;
    tName.nSize = nName;
    return static_cast<const char*>(sub_0000000140477D70(&tName));
}

struct Panel_140607800
{
    char _unk0x000[0x88];
    char tText[0x28];                                  // +0x088

    void sub_0000000140607800();   // 0x0000000140607800
};
struct Option_14061ABF0
{
    StringView_1401A9400 tName;                        // +0x00
    char _unk0x10[0x18];
};
struct Selector_14061ABF0
{
    char _unk0x000[0x558];
    Option_14061ABF0 aOptions[0x10];               // +0x558
    bool aEnabled[0x10];                               // +0x7D8
    int nOptions;                                      // +0x7E8
    int nCurrent;                                      // +0x7EC
    char _unk0x7F0[0x8];
    Panel_140607800* pText;                            // +0x7F8

    void Select(int nOption);
};

inline bool Equals_14061ABF0(const String_14061ABF0& tLeft, const char* szRight)
{
    const unsigned long long nRight = Length_14061ABF0(szRight);
    const unsigned long long nCommon = !(nRight < tLeft.nSize) ? tLeft.nSize : nRight;
    if (nCommon && memcmp(tLeft.pData, szRight, nCommon) != 0)
        return false;
    return static_cast<int>(tLeft.nSize) == static_cast<int>(nRight);
}

// Moves the selector to an option, unless it is off, and shows its localized name, or the name itself when it has
// no translation.
// 0x14061ABF0
void Selector_14061ABF0::Select(int nOption)
{
    const int nLast = nOptions - 1;
    nOption = nOption < 0 ? 0 : nLast < nOption ? nLast : nOption;
    if (aEnabled[nOption])
        nCurrent = nOption;
    String_14061ABF0 tText(Localize_14061ABF0(aOptions[nCurrent].tName.pData, aOptions[nCurrent].tName.nSize));
    if (Equals_14061ABF0(tText, Localize_14061ABF0("strMissingString", 16)))
        sub_00000001400648B0(&tText, aOptions[nCurrent].tName.pData, aOptions[nCurrent].tName.nSize);
    Panel_140607800* const pShown = pText;
    sub_00000001400648B0(pShown->tText, tText.pData, tText.nSize);
    pShown->sub_0000000140607800();
}
