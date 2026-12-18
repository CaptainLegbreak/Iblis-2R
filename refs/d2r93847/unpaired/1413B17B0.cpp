// 0x00000001413B17B0  Source/D2BackendServices/ClientTerrorZoneService.cpp
// D2R-only (Terror Zones): the "desecrated zone unique token gained" notification. Looks the string up, posts it to
// the notification manager (0x14085E5C0), sends the HUD a "NotificationMessage" / "TerrorZoneNotification" UI event
// carrying the text when the UI is up (0x140077E10), and plays sound 0x12E8. The D2UI message and event layouts are
// Message.h's as verified in queue/matched/1402D3320.
#include "D2Assert.h"

typedef unsigned long long Size;

extern "C" Size strlen(const char* szString);
extern "C" void* memcpy(void* pDest, const void* pSrc, Size nSize);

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
};

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);   // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct BlzString;
void sub_0000000140076210_Reserve(BlzString* pString, Size nCapacity);   // 0x0000000140076210
// iblis: differs the same blz::string reserve; the tree names the 256-byte-buffer string LootFilterString, this one has a 16-byte buffer

struct BlzStringView
{
    const char* pData;
    Size nLength;
};

struct BlzString
{
    char* szData;                                     // +0x00
    Size nLength;                                    // +0x08
    Size nCapacity;                                  // +0x10
    char aBuffer[0x10];                              // +0x18

    BlzString(const BlzString& tOther);

    void Assign(const char* szString, Size nLength);   // 0x0000000140076190
    // iblis: differs blz::string's (pointer, length) construction; the tree declares it with untyped arguments

    BlzString(const char* szString, Size nLength)
    {
        Assign(szString, nLength);
    }

    BlzString(const char* szString)
    {
        const Size n = *szString ? strlen(szString) : 0;
        szData = aBuffer;
        nLength = 0;
        nCapacity = 0x800000000000000F;
        szData[0] = '\0';
        sub_0000000140076210_Reserve(this, n);
        if (n)
        {
            memcpy(szData, szString, n);
        }
        szData[n] = '\0';
        nLength = n;
    }

    ~BlzString()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pBlock = szData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pBlock);
        }
    }
};

struct D2NotificationIconStrc
{
    int nId;
    BlzStringView tName;
};

struct D2NotificationIconArgStrc
{
    int nId;
    BlzString tName;

    D2NotificationIconArgStrc(const D2NotificationIconStrc& tIcon) : nId(tIcon.nId), tName(tIcon.tName.pData, tIcon.tName.nLength)
    {
    }
};

struct D2OptionalArgStrc
{
    unsigned long long nValue;
    bool bHasValue;

    D2OptionalArgStrc() : bHasValue(false)
    {
    }

    D2OptionalArgStrc(const D2OptionalArgStrc& tOther);

    ~D2OptionalArgStrc()
    {
    }
};

extern D2NotificationIconStrc g_00000001429D1B38;   // 0x00000001429D1B38

const char* sub_0000000143E2B736_Unknown(BlzStringView tKey);
void* sub_000000014085E5C0();   // 0x000000014085E5C0
void sub_0000000143E2B7F0_Unknown(void* pManager, const BlzString& tText, void* p3, void* p4, D2NotificationIconArgStrc tIcon,
    D2OptionalArgStrc t6, D2OptionalArgStrc t7, D2OptionalArgStrc t8, D2OptionalArgStrc t9, bool b10);
bool sub_0000000140077E10();   // 0x0000000140077E10
void sub_0000000140247AC0(const char* szText, D2UIEventStrc* pEvent);   // 0x0000000140247AC0
void sub_00000001401A0780(int nValue, int a2, int a3, int a4, bool a5);   // 0x00000001401A0780

// 0x00000001413B17B0
void sub_00000001413B17B0_NotifyUniqueTokenGained()
{
    BlzString tText(sub_0000000143E2B736_Unknown(BlzStringView{ "DesecratedZoneUniqueTokenGained", 0x1F }));
    void* pManager = sub_000000014085E5C0();
    sub_0000000143E2B7F0_Unknown(pManager, tText, nullptr, nullptr, D2NotificationIconArgStrc(g_00000001429D1B38),
        D2OptionalArgStrc(), D2OptionalArgStrc(), D2OptionalArgStrc(), D2OptionalArgStrc(), false);

    if (sub_0000000140077E10())
    {
        D2UiMessage tTarget("NotificationMessage");
        D2UIEventStrc tEvent(D2UiMessage(tTarget), D2UiMessage("TerrorZoneNotification"));
        sub_0000000140247AC0(tText.szData, &tEvent);
    }

    sub_00000001401A0780(0x12E8, 0, 0, 0, false);
}
