extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)

struct StringView_1401EB9D0
{
    const char* pData;                                 // +0x00
    unsigned long long nSize;                          // +0x08
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)
struct String_14005CEC0;
String_14005CEC0* sub_000000014005EE10(String_14005CEC0* pString, const char* pFormat, ...);   // 0x000000014005EE10
const char* sub_000000014015B830(unsigned int nCommand, int nSlot, bool bWithFlags);   // 0x000000014015B830
// iblis: differs the caller sets only r8b, so the last parameter is a bool
void sub_000000014066D170(void* pObject);   // 0x000000014066D170

struct OptionalInt_140CD1830
{
    int nValue;                                        // +0x00
    bool bHasValue;                                    // +0x04

    OptionalInt_140CD1830() : bHasValue(false) {}
    explicit OptionalInt_140CD1830(int nNew) : nValue(nNew), bHasValue(true) {}
};
struct Object;
void sub_000000014066DD50(Object* pObject, int nFirst, int nSecond, const OptionalInt_140CD1830& tThird, const OptionalInt_140CD1830& tFourth);   // 0x000000014066DD50
extern int g_0000000141EC1670;   // 0x0000000141EC1670

#pragma pack(push, 2)
struct Entry14007A650
{
    unsigned int nKey;                                 // +0x00
    unsigned short nKind;                              // +0x04
    unsigned int nState;                               // +0x06
};
#pragma pack(pop)
extern char g_00000001419E95F0[];   // 0x00000001419E95F0
// iblis: differs the table under its own type

inline unsigned long long Length_140CD18A0(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}

// The localized text of a name.
inline const char* Localize_140CD18A0(const char* szName, unsigned long long nName)
{
    StringView_1401EB9D0 tName;
    tName.pData = szName;
    tName.nSize = nName;
    return static_cast<const char*>(sub_00000001404C3C50(&tName));
}

// Places the button's frames; what is not given stays as it is.
inline void SetFrames_140CD18A0(void* pButton, int nFirst, int nSecond, const OptionalInt_140CD1830& tThird = OptionalInt_140CD1830(), const OptionalInt_140CD1830& tFourth = OptionalInt_140CD1830())
{
    sub_000000014066DD50(reinterpret_cast<Object*>(pButton), nFirst, nSecond, tThird, tFourth);
}

// The key bound to a command in one of its two slots, or 0xFFFF.
inline unsigned short GetKey_140CD18A0(unsigned int nCommand, unsigned int nSlot)
{
    for (int i = 0; i < 138; ++i)
    {
        const Entry14007A650& t = ((Entry14007A650*)g_00000001419E95F0)[i];
        if (t.nKey == nCommand && t.nState == nSlot)
            return t.nKind;
    }
    return 0xFFFF;
}

struct Frames_140CD18A0
{
    int nNormal;                                       // +0x00
    int nPressed;                                      // +0x04
    int nHovered;                                      // +0x08
};
struct RunButton_140CD18A0
{
    char _unk0x000[0x88];
    char tText[0xA00];                                 // +0x088
    Frames_140CD18A0 tWalk;                        // +0xA88
    Frames_140CD18A0 tRun;                         // +0xA94

    void Refresh();
};

// Gives the button the frames for walking or running, and a tooltip that names its keys.
// 0x140CD18A0
void RunButton_140CD18A0::Refresh()
{
    sub_000000014066D170(this);
    if (g_0000000141EC1670)
        SetFrames_140CD18A0(this, tRun.nNormal, tRun.nPressed, OptionalInt_140CD1830(tRun.nHovered));
    else
        SetFrames_140CD18A0(this, tWalk.nNormal, tWalk.nPressed, OptionalInt_140CD1830(tWalk.nHovered));
    const char* const szTip = Localize_140CD18A0("RunOn", 5);
    char* const pTip = tText;
    sub_0000000140069E00(pTip, szTip, Length_140CD18A0(szTip));
    const char* const szKey = Localize_140CD18A0("minipanelspecial", 16);
    if (GetKey_140CD18A0(0x23, 1) != 0xFFFF)
        sub_000000014005EE10(reinterpret_cast<String_14005CEC0*>(tText), szKey, sub_000000014015B830(0x23, 1, true));
    if (GetKey_140CD18A0(0x23, 0) != 0xFFFF)
        sub_000000014005EE10(reinterpret_cast<String_14005CEC0*>(tText), szKey, sub_000000014015B830(0x23, 0, true));
}
