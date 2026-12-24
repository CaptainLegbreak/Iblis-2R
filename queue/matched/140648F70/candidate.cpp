extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860
__forceinline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}
extern unsigned long long g_0000000141D39DB8;   // 0x0000000141D39DB8

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
inline void* Localize_140648F70(const char* pKey, unsigned long long nSize)
{
    StringView_1401A9400 tKey;
    tKey.pData = pKey;
    tKey.nSize = nSize;
    return sub_0000000140477D70(&tKey);
}

class Heap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void free(void* p);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct MessageOptions_140CC7CC0
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    void* pBuffer;                          // 0x10
    bool bFlag;                             // 0x18
    ~MessageOptions_140CC7CC0()
    {
        if (pBuffer)
            ((Heap*)((char*)&g_0000000141998D18))->free(pBuffer);
    }
};
void sub_00000001405E6BF0(const char* pszText, void* pButton, MessageOptions_140CC7CC0* pOptions);   // 0x00000001405E6BF0

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(MessageOptions_140CC7CC0* pMessage);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

void sub_00000001406172E0(char* pThis, bool bFlag);   // 0x00000001406172E0
// iblis: differs the second argument is a bool (only dl is set)

struct ReportPanel_140648F70
{
    void* pVtbl;                            // 0x000
    const char* szName;                     // 0x008
    char pad010[0x1A0 - 0x10];
    bool bShowThanks;                       // 0x1A0
    char pad1A1[7];
    MessageOptions_140CC7CC0 tOnResult;     // 0x1A8
    char pad1C8[0x1F0 - 0x1C8];
    char* pSpinner;                         // 0x1F0
};
struct ReportResult_140648F70
{
    ReportPanel_140648F70* pPanel;          // 0x00
    bool bSucceeded;                        // 0x08
    char pad09[7];
    const char* pszError;                   // 0x10
};

// Handles the answer to a player report: runs the panel's result message, then on success stops the spinner, notes
// the time and closes the panel (after a thank-you box when the panel asks for one); on failure shows the error.
// 0x0000000140648F70
void sub_0000000140648F70(const ReportResult_140648F70* pResult)
{
    ReportPanel_140648F70* pPanel = pResult->pPanel;
    if (pPanel->tOnResult.n00 && pPanel->tOnResult.n08 && g_0000000141E076A8)
        g_0000000141E076A8->Send(&pPanel->tOnResult);
    if (pResult->bSucceeded)
    {
        ReportPanel_140648F70* pReport = pResult->pPanel;
        if (pReport->pSpinner)
            sub_00000001406172E0(pReport->pSpinner, true);
        g_0000000141D39DB8 = TIME_GetNanoseconds();
        auto nAction = sub_000000014005FAB0("losePanel", 0xaf63fe4c86022652ull);
        auto nTarget = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
        const char* szName = pReport->szName;
        MessageOptions_140CC7CC0 tClose;
        tClose.pBuffer = nullptr;
        tClose.bFlag = true;
        tClose.n00 = nTarget;
        tClose.n08 = nAction;
        if (szName)
        {
            sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tClose), szName, strlen(szName) + 1);
            tClose.bFlag = true;
        }
        if (pReport->bShowThanks)
        {
            StringView_1401A9400 tKey;
            tKey.pData = "strOk";
            tKey.nSize = 5;
            void* pButton = sub_0000000140477D70(&tKey);
            tKey.pData = "ReportThanks";
            tKey.nSize = 12;
            const char* pszText = (const char*)sub_0000000140477D70(&tKey);
            sub_00000001405E6BF0(pszText, pButton, &tClose);
        }
        else if (g_0000000141E076A8)
            g_0000000141E076A8->Send(&tClose);
    }
    else
    {
        MessageOptions_140CC7CC0 tOptions;
        tOptions.n00 = 0;
        tOptions.n08 = 0;
        tOptions.pBuffer = nullptr;
        tOptions.bFlag = true;
        sub_00000001405E6BF0(pResult->pszError, Localize_140648F70("strOk", 5), &tOptions);
    }
}
