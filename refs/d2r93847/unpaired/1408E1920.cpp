// 0x00000001408E1920  (D2R-only)
// A skill button's message handler: an InputMessage for one of the button's press actions activates the button
// (0x140876180). For the hotkey action, the button is pressed with the cursor position when the key is 0x3B, or with
// Quick Cast on (0x1400E1C60) when it is a skill hotkey (0x0E-0x15, 0x2E-0x35). Every message then goes on to the
// base handler. The message type is built as in the verified 0x1401E73E0.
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

struct D2UiInputMessage : D2UiMessage
{
    unsigned long long nAction;                        // +0x88
    char _unk0x90[0x80];
    const int* pKey;                                   // +0x110
};

struct D2CursorPosition
{
    int nX;
    int nY;
};

struct D2ButtonWidgetStrc
{
    virtual void vfn00();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual bool PressAt(D2CursorPosition tPosition);
};

struct D2SettingStrc;
D2SettingStrc* sub_00000001400E1C60();   // 0x00000001400E1C60
int sub_0000000140D2E490(D2SettingStrc* pSetting);   // 0x0000000140D2E490
int sub_000000014014F1F0();   // 0x000000014014F1F0
int sub_000000014014F200();   // 0x000000014014F200
bool sub_0000000140876180(D2ButtonWidgetStrc* pButton);   // 0x0000000140876180
void sub_0000000140843FC0();   // 0x0000000140843FC0
void sub_00000001408767E0(D2ButtonWidgetStrc* pButton, const D2UiMessage& message);   // 0x00000001408767E0

// 0x00000001408E1920
void sub_00000001408E1920(D2ButtonWidgetStrc* pButton, const D2UiMessage& message)
{
    if (message == D2UiMessage("InputMessage"))
    {
        const D2UiInputMessage& input = static_cast<const D2UiInputMessage&>(message);
        bool bPressed = false;
        switch (input.nAction)
        {
        case 0x02D5172CAC7C938Cull:
        case 0x603DF8041FE5534Dull:
        case 0x681C0F1F0A501EB1ull:
        case 0x87A68230A588578Dull:
        case 0xB9DE53B4AD0A6606ull:
        case 0xBDF8DAFF2E44666Full:
            bPressed = sub_0000000140876180(pButton);
            break;

        case 0x4969A1819CF7201Aull:
        {
            const int nKey = *input.pKey;
            bool bHotkey = nKey == 0x3B;
            if (!bHotkey && sub_0000000140D2E490(sub_00000001400E1C60()))
            {
                bHotkey = (unsigned int)(nKey - 0x0E) <= 7 || (unsigned int)(nKey - 0x2E) <= 7;
            }

            D2CursorPosition tPosition;
            tPosition.nX = sub_000000014014F1F0();
            tPosition.nY = sub_000000014014F200();
            if (bHotkey)
            {
                bPressed = pButton->PressAt(tPosition);
            }
            break;
        }
        }

        if (bPressed)
        {
            sub_0000000140843FC0();
        }
    }

    sub_00000001408767E0(pButton, message);
}
