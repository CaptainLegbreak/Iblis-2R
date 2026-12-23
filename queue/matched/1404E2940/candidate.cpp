// iblis: std:c++17
#include <optional>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct TextString : String_140035890
{
    __forceinline TextString(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(this, pText, nLength);
    }
    __forceinline ~TextString()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Message_1404E2940
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    const char* szValue;                    // 0x10
    bool bHasValue;                         // 0x18

    const char* GetValue() const { return szValue && bHasValue ? szValue : nullptr; }
};
struct View_1404E2940
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    bool empty() const { return nSize == 0; }
};
struct Link_1404E2940
{
    const char* pData;                      // 0x000
    unsigned long long nSize;               // 0x008
    char unk0x10[0x409];
    bool bAppendId;                         // 0x419
};
struct Panel_1404E2B70
{
    char unk0x00[0x51];
    bool bEnabled;                          // 0x051
    char unk0x52[0x12E];
    Link_1404E2940 tLink;                   // 0x180
};
struct String64_1404E2940
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x40];                     // 0x18
    __forceinline ~String64_1404E2940()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct Point_1404E2940
{
    int nX;
    int nY;
};
struct Overrides_140C04090
{
    std::optional<unsigned int> tFirst;     // 0x00
    std::optional<Point_1404E2940> tSecond;   // 0x08
    std::optional<Point_1404E2940> tFourth;   // 0x14
    char aThird[0x58];                      // 0x20
    bool bHasThird;                         // 0x78

    __forceinline Overrides_140C04090() : bHasThird(false) {}
    __forceinline ~Overrides_140C04090()
    {
        if (bHasThird)
            reinterpret_cast<String64_1404E2940*>(aThird)->~String64_1404E2940();
    }
};
void sub_0000000140C04090(Overrides_140C04090* pOut);   // 0x0000000140C04090
String_140035890* sub_000000014005EE10(String_140035890* pString, const char* pFormat, ...);   // 0x000000014005EE10
void sub_0000000140BBA110(void* pUnused, const char* pText);   // 0x0000000140BBA110
void sub_00000001406678E0(Panel_1404E2B70* pThis, const Message_1404E2940* pMessage);   // 0x00000001406678E0
// iblis: differs the same object under the type this unit uses
void sub_00000001404E2B70(Panel_1404E2B70* pThis, const Message_1404E2940* pMessage);   // 0x00000001404E2B70
void sub_00000001404E2DD0(Panel_1404E2B70* pThis);   // 0x00000001404E2DD0
// iblis: differs the same object under the type this unit uses
bool sub_000000014008D160();   // 0x000000014008D160
struct HWND__;
extern void* g_0000000141F26598;   // 0x0000000141F26598
// iblis: differs the same object under the type this unit uses
extern "C" __declspec(dllimport) int __stdcall ShowWindow(HWND__* hWnd, int nCmdShow);

struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    template <unsigned long long N>
    StringView_1401EB9D0(const char (&szText)[N]) : pData(szText), nSize(N - 1) {}
};
const char* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
// iblis: differs the same object under the type this unit uses
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

// An empty button callback: no target, and its storage is freed through the UI heap if one was allocated.
struct MessageOptions_140D4BA40
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    void* pBuffer;                          // 0x10
    bool bFlag;                             // 0x18

    MessageOptions_140D4BA40() : n00(0), n08(0), pBuffer(nullptr), bFlag(true) {}
    ~MessageOptions_140D4BA40()
    {
        if (pBuffer)
            reinterpret_cast<IAllocator_415AEB00*>(g_0000000141A87F18)->Free(pBuffer);
    }
};
void sub_0000000140656520(const char* szText, const char* szButton, MessageOptions_140D4BA40* pOptions);   // 0x0000000140656520
// iblis: differs the same object under the type this unit uses

inline const char* UI_GetString(const StringView_1401EB9D0& tName)
{
    return sub_00000001404C3C50(&tName);
}

inline void UI_AppendId(String_140035890* pUrl)
{
    Overrides_140C04090 tOverrides;
    sub_0000000140C04090(&tOverrides);
    if (tOverrides.tFirst)
        sub_000000014005EE10(pUrl, "%u", *tOverrides.tFirst);
}

// What the panel does with a message: opens its link, closes it, or asks for a restart of the game.
// 0x00000001404E2940
void sub_00000001404E2940(Panel_1404E2B70* pThis, const Message_1404E2940* pMessage)
{
    switch (pMessage->nTarget)
    {
    case 0xD106C9EABF113DA5:
        sub_00000001404E2B70(pThis, pMessage);
        break;
    case 0x50AA4E1E5C7039F3:
        switch (pMessage->nAction)
        {
        case 0x733249C013F3FDE7:
            {
                const Link_1404E2940* pLink = &pThis->tLink;
                if (pThis->bEnabled && pLink && pLink->nSize)
                {
                    TextString tUrl(pLink->pData, pLink->nSize);
                    if (pLink->bAppendId)
                        UI_AppendId(&tUrl);
                    sub_0000000140BBA110(nullptr, tUrl.pData);
                    ShowWindow((HWND__*)g_0000000141F26598, 6);
                    if (pLink->nSize)   // handled: the original still knows the link here (it keeps it in rdi)
                        return;
                }
            }
            break;
        case 0x4404C865F45FFBA7:
            sub_00000001404E2DD0(pThis);
            break;
        case 0x2997C528DEC363D:
            if (sub_000000014008D160())
            {
                MessageOptions_140D4BA40 tOptions;
                StringView_1401EB9D0 tKey("strOk");
                const char* szButton = sub_00000001404C3C50(&tKey);
                tKey = StringView_1401EB9D0("UpsellRestartGame");
                const char* szText = sub_00000001404C3C50(&tKey);
                sub_0000000140656520(szText, szButton, &tOptions);
            }
            break;
        }
        break;
    default:
        sub_00000001406678E0(pThis, pMessage);
        break;
    }
}
