extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

struct StringView_1401A9400
{
    const char* pData;                                 // +0x00
    unsigned long long nSize;                          // +0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)
struct String_14005CEA0;
String_14005CEA0* sub_000000014005ECC0(String_14005CEA0* pString, const char* pFormat, ...);   // 0x000000014005ECC0
const char* sub_0000000140130810(unsigned int nCommand, int nSlot, bool bWithFlags);   // 0x0000000140130810
// iblis: differs the caller sets only r8b, so the last parameter is a bool
void sub_00000001405FD830(void* pObject);   // 0x00000001405FD830

struct OptionalInt_140C567B0
{
    int nValue;                                        // +0x00
    bool bHasValue;                                    // +0x04

    OptionalInt_140C567B0() : bHasValue(false) {}
    explicit OptionalInt_140C567B0(int nNew) : nValue(nNew), bHasValue(true) {}
};
struct Object;
void sub_00000001405FE410(Object* pObject, int nFirst, int nSecond, const OptionalInt_140C567B0& tThird, const OptionalInt_140C567B0& tFourth);   // 0x00000001405FE410
extern int g_0000000141DD2398;   // 0x0000000141DD2398

#pragma pack(push, 2)
struct Entry14006F640
{
    unsigned int nKey;                                 // +0x00
    unsigned short nKind;                              // +0x04
    unsigned int nState;                               // +0x06
};
#pragma pack(pop)
extern char g_00000001418FA580[];   // 0x00000001418FA580
// iblis: differs the table under its own type

inline unsigned long long Length_140C56820(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}

// The localized text of a name.
inline const char* Localize_140C56820(const char* szName, unsigned long long nName)
{
    StringView_1401A9400 tName;
    tName.pData = szName;
    tName.nSize = nName;
    return static_cast<const char*>(sub_0000000140477D70(&tName));
}

// Places the button's frames; what is not given stays as it is.
inline void SetFrames_140C56820(void* pButton, int nFirst, int nSecond, const OptionalInt_140C567B0& tThird = OptionalInt_140C567B0(), const OptionalInt_140C567B0& tFourth = OptionalInt_140C567B0())
{
    sub_00000001405FE410(reinterpret_cast<Object*>(pButton), nFirst, nSecond, tThird, tFourth);
}

// The key bound to a command in one of its two slots, or 0xFFFF.
inline unsigned short GetKey_140C56820(unsigned int nCommand, unsigned int nSlot)
{
    for (int i = 0; i < 138; ++i)
    {
        const Entry14006F640& t = ((Entry14006F640*)g_00000001418FA580)[i];
        if (t.nKey == nCommand && t.nState == nSlot)
            return t.nKind;
    }
    return 0xFFFF;
}

struct Frames_140C56820
{
    int nNormal;                                       // +0x00
    int nPressed;                                      // +0x04
    int nHovered;                                      // +0x08
};
struct RunButton_140C56820
{
    char _unk0x000[0x88];
    char tText[0xA00];                                 // +0x088
    Frames_140C56820 tWalk;                        // +0xA88
    Frames_140C56820 tRun;                         // +0xA94

    void Refresh();
};

// Gives the button the frames for walking or running, and a tooltip that names its keys.
// 0x140C56820
void RunButton_140C56820::Refresh()
{
    sub_00000001405FD830(this);
    if (g_0000000141DD2398)
        SetFrames_140C56820(this, tRun.nNormal, tRun.nPressed, OptionalInt_140C567B0(tRun.nHovered));
    else
        SetFrames_140C56820(this, tWalk.nNormal, tWalk.nPressed, OptionalInt_140C567B0(tWalk.nHovered));
    const char* const szTip = Localize_140C56820("RunOn", 5);
    char* const pTip = tText;
    sub_00000001400648B0(pTip, szTip, Length_140C56820(szTip));
    const char* const szKey = Localize_140C56820("minipanelspecial", 16);
    if (GetKey_140C56820(0x23, 1) != 0xFFFF)
        sub_000000014005ECC0(reinterpret_cast<String_14005CEA0*>(tText), szKey, sub_0000000140130810(0x23, 1, true));
    if (GetKey_140C56820(0x23, 0) != 0xFFFF)
        sub_000000014005ECC0(reinterpret_cast<String_14005CEA0*>(tText), szKey, sub_0000000140130810(0x23, 0, true));
}
