// 0x00000001402D3320  D2Client\src\Game\BVT\CharacterCreationUtility.cpp
// D2R-only (BVT tests, 8 classes): selects a class on the character-create panel by sending the panel a
// "CharacterCreate" / "Select" UI event carrying the class name. The D2UI message (FNV-1a hash of the type name and
// the name itself) is Message.h's constructor as verified in queue/matched/1401E73E0.

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

struct D2AssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
};

bool sub_000000014007B970_ReportAssertValues(D2AssertSite* pSite, const char* const& str, const unsigned long long& hash);   // 0x000000014007B970

// Message.h's assert: the lambda captures the named values by reference and passes them to the reporter
#define D2_ASSERT_VALUES(expr, a, b) \
    do { if (!(expr)) { if ([&](...) -> bool { \
        static D2AssertSite site = { __FILE__, __LINE__, #a, "Assertion Failed" }; \
        return sub_000000014007B970_ReportAssertValues(&site, a, b); }()) __debugbreak(); } } while (0)

// FNV-1a, written recursively; its out-of-line copy is 0x140080D70
inline unsigned long long D2UI_HashString(const char* str, unsigned long long hash = 0xCBF29CE484222325ull)
{
    return *str ? D2UI_HashString(str + 1, (hash ^ static_cast<unsigned char>(*str)) * 0x100000001B3ull) : hash;
}

inline void D2UI_CopyString(char* pDest, const char* pSrc, unsigned long long nSize)
{
    const char* pEnd = pSrc;
    while (*pEnd)
    {
        ++pEnd;
    }
    unsigned long long nLength = pEnd - pSrc;
    unsigned long long nMax = nSize - 1;
    unsigned long long nCount = nLength < nMax ? nLength : nMax;
    while (nCount)
    {
        *pDest++ = *pSrc++;
        --nCount;
    }
    *pDest = 0;
}

struct D2UiMessage
{
    unsigned long long nHash = 0;                      // +0x00
    char szName[128] = {};                             // +0x08

    D2UiMessage() = default;

    D2UiMessage(const char* str)
    {
        nHash = D2UI_HashString(str);
#line 54 "D2UI\\include\\D2UI\\Message.h"
        D2_ASSERT_VALUES(nHash != 0, str, nHash);

        D2UI_CopyString(szName, str, sizeof(szName));
    }
};

struct D2UIMessageStrc;

struct D2UIEventTextStrc
{
    D2UIMessageStrc* pText = nullptr;

    void sub_000000014084BBA0(D2UIMessageStrc* pMessage);   // 0x000000014084BBA0
    // iblis: differs a member of the event's text holder: the verified definition takes the holder as a void*

    __forceinline ~D2UIEventTextStrc()
    {
        if (pText)
        {
            sub_000000014084BBA0(pText);
        }
    }
};

struct D2UIEventStrc
{
    D2UiMessage tTarget;                               // +0x00
    D2UiMessage tAction;                               // +0x88
    D2UIEventTextStrc tText;                           // +0x110
    bool bOwnsText = true;                             // +0x118

    __forceinline D2UIEventStrc(const D2UiMessage& tTargetMessage, const D2UiMessage& tActionMessage)
    {
        tTarget = tTargetMessage;
        tAction = tActionMessage;
    }

    D2UIEventStrc* SetText(const char* szText);   // 0x000000014084BC50
};

struct D2WidgetStrc
{
    char _unk0x00[0x51];
    bool bVisible;                                     // +0x51

    bool GetVisible() const
    {
        return bVisible;
    }
};

D2WidgetStrc* sub_0000000140846170(const char* szName);   // 0x0000000140846170
void sub_0000000140843D90(D2UIEventStrc* pEvent);   // 0x0000000140843D90
bool sub_0000000140077D80();   // 0x0000000140077D80
void sub_0000000140180A90(int nValue);   // 0x0000000140180A90

// 0x00000001402D3320
void sub_00000001402D3320_SelectClass(int nClass)
{
    D2WidgetStrc* characterCreatePanel = sub_0000000140846170("CharacterCreatePanel");
    if (!(characterCreatePanel && characterCreatePanel->GetVisible()))
    {
        if ([](...) -> bool
        {
#line 140 "D2Client\\src\\Game\\BVT\\CharacterCreationUtility.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: characterCreatePanel && characterCreatePanel->GetVisible()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    const char* szClassName;
    switch (nClass)
    {
    case 6:
        szClassName = "Assassin";
        break;
    case 4:
        szClassName = "Barbarian";
        break;
    case 5:
        szClassName = "Druid";
        break;
    case 2:
        szClassName = "Necromancer";
        break;
    case 3:
        szClassName = "Paladin";
        break;
    case 1:
        szClassName = "Sorceress";
        break;
    case 7:
        szClassName = "Warlock";
        break;
    case 0:
    default:
        szClassName = "Amazon";
        break;
    }

    {
        D2UiMessage tSelect("Select");
        D2UIEventStrc tEvent(D2UiMessage("CharacterCreate"), D2UiMessage(tSelect));
        sub_0000000140843D90(tEvent.SetText(szClassName));
    }

    if (sub_0000000140077D80())
    {
        sub_0000000140180A90(0);
    }
}
