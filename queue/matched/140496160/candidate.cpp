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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct TextString : String_1400357E0
{
    __forceinline TextString(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(this, pText, nLength);
    }
    __forceinline ~TextString()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Message_140496160
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    const char* szValue;                    // 0x10
    bool bHasValue;                         // 0x18

    const char* GetValue() const { return szValue && bHasValue ? szValue : nullptr; }
};
struct View_140496160
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    bool empty() const { return nSize == 0; }
};
struct Link_140496160
{
    const char* pData;                      // 0x000
    unsigned long long nSize;               // 0x008
    char unk0x10[0x409];
    bool bAppendId;                         // 0x419
};
struct Panel_140496390
{
    char unk0x00[0x51];
    bool bEnabled;                          // 0x051
    char unk0x52[0x12E];
    Link_140496160 tLink;                   // 0x180
};
struct String64_140496160
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x40];                     // 0x18
    __forceinline ~String64_140496160()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct Point_140496160
{
    int nX;
    int nY;
};
struct Overrides_140B89610
{
    std::optional<unsigned int> tFirst;     // 0x00
    std::optional<Point_140496160> tSecond;   // 0x08
    std::optional<Point_140496160> tFourth;   // 0x14
    char aThird[0x58];                      // 0x20
    bool bHasThird;                         // 0x78

    __forceinline Overrides_140B89610() : bHasThird(false) {}
    __forceinline ~Overrides_140B89610()
    {
        if (bHasThird)
            reinterpret_cast<String64_140496160*>(aThird)->~String64_140496160();
    }
};
void sub_0000000140B89610(Overrides_140B89610* pOut);   // 0x0000000140B89610
String_1400357E0* sub_000000014005ECC0(String_1400357E0* pString, const char* pFormat, ...);   // 0x000000014005ECC0
void sub_0000000140B40060(void* pUnused, const char* pText);   // 0x0000000140B40060
void sub_00000001405F7FA0(Panel_140496390* pThis, const Message_140496160* pMessage);   // 0x00000001405F7FA0
// iblis: differs the same object under the type this unit uses
void sub_0000000140496390(Panel_140496390* pThis, const Message_140496160* pMessage);   // 0x0000000140496390
void sub_00000001404965F0(Panel_140496390* pThis);   // 0x00000001404965F0
// iblis: differs the same object under the type this unit uses
bool sub_000000014007E000();   // 0x000000014007E000
struct HWND__;
extern HWND__* g_0000000141E37328;   // 0x0000000141E37328
extern "C" __declspec(dllimport) int __stdcall ShowWindow(HWND__* hWnd, int nCmdShow);

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    template <unsigned long long N>
    StringView_1401A9400(const char (&szText)[N]) : pData(szText), nSize(N - 1) {}
};
const char* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
// iblis: differs the same object under the type this unit uses
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// An empty button callback: no target, and its storage is freed through the UI heap if one was allocated.
struct MessageOptions_140CC7CC0
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    void* pBuffer;                          // 0x10
    bool bFlag;                             // 0x18

    MessageOptions_140CC7CC0() : n00(0), n08(0), pBuffer(nullptr), bFlag(true) {}
    ~MessageOptions_140CC7CC0()
    {
        if (pBuffer)
            reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141998D18)->Free(pBuffer);
    }
};
void sub_00000001405E6BF0(const char* szText, const char* szButton, MessageOptions_140CC7CC0* pOptions);   // 0x00000001405E6BF0
// iblis: differs the same object under the type this unit uses

inline const char* UI_GetString(const StringView_1401A9400& tName)
{
    return sub_0000000140477D70(&tName);
}

inline void UI_AppendId(String_1400357E0* pUrl)
{
    Overrides_140B89610 tOverrides;
    sub_0000000140B89610(&tOverrides);
    if (tOverrides.tFirst)
        sub_000000014005ECC0(pUrl, "%u", *tOverrides.tFirst);
}

// What the panel does with a message: opens its link, closes it, or asks for a restart of the game.
// 0x0000000140496160
void sub_0000000140496160(Panel_140496390* pThis, const Message_140496160* pMessage)
{
    switch (pMessage->nTarget)
    {
    case 0xD106C9EABF113DA5:
        sub_0000000140496390(pThis, pMessage);
        break;
    case 0x50AA4E1E5C7039F3:
        switch (pMessage->nAction)
        {
        case 0x733249C013F3FDE7:
            {
                const Link_140496160* pLink = &pThis->tLink;
                if (pThis->bEnabled && pLink && pLink->nSize)
                {
                    TextString tUrl(pLink->pData, pLink->nSize);
                    if (pLink->bAppendId)
                        UI_AppendId(&tUrl);
                    sub_0000000140B40060(nullptr, tUrl.pData);
                    ShowWindow(g_0000000141E37328, 6);
                    if (pLink->nSize)   // handled: the original still knows the link here (it keeps it in rdi)
                        return;
                }
            }
            break;
        case 0x4404C865F45FFBA7:
            sub_00000001404965F0(pThis);
            break;
        case 0x2997C528DEC363D:
            if (sub_000000014007E000())
            {
                MessageOptions_140CC7CC0 tOptions;
                StringView_1401A9400 tKey("strOk");
                const char* szButton = sub_0000000140477D70(&tKey);
                tKey = StringView_1401A9400("UpsellRestartGame");
                const char* szText = sub_0000000140477D70(&tKey);
                sub_00000001405E6BF0(szText, szButton, &tOptions);
            }
            break;
        }
        break;
    default:
        sub_00000001405F7FA0(pThis, pMessage);
        break;
    }
}
