// 0x00000001401E73E0  Source/D2Client/UI/Widgets/HireablesPanel.cpp
// D2R-only (hirelings panel). The panel's message handler: an InputMessage goes to the panel's input handler
// first, then every message goes on to the base widget's handler. A D2UI message carries the FNV-1a hash of its
// type name and the name itself (up to 127 characters), built by Message.h's constructor.
#include "D2Assert.h"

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

    D2UiMessage(const char* str)
    {
        nHash = D2UI_HashString(str);
#line 54 "D2UI\\include\\D2UI\\Message.h"
        D2_ASSERT_VALUES(nHash != 0, str, nHash);

        D2UI_CopyString(szName, str, sizeof(szName));
    }

    bool operator==(const D2UiMessage& other) const
    {
        return nHash == other.nHash;
    }
};

struct D2UiHireablesPanel;

void sub_00000001401E71C0_OnInputMessage(D2UiHireablesPanel* pPanel, const D2UiMessage& message);   // 0x00000001401E71C0
void sub_0000000140856B00_OnMessage(D2UiHireablesPanel* pPanel, const D2UiMessage& message);   // 0x0000000140856B00

// 0x00000001401E73E0
void sub_00000001401E73E0_OnMessage(D2UiHireablesPanel* pPanel, const D2UiMessage& message)
{
    if (message == D2UiMessage("InputMessage"))
    {
        sub_00000001401E71C0_OnInputMessage(pPanel, message);
    }
    sub_0000000140856B00_OnMessage(pPanel, message);
}
