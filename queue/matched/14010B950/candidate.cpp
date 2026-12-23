extern "C" unsigned long long strlen(const char* pString);

// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName, 0xCBF29CE484222325ull);
}

struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

// A UI message: its target and action names' hashes and a copied payload.
struct Message_14014D780
{
    unsigned long long nAction;     // 0x00
    unsigned long long nTarget;     // 0x08
    void* pData;                    // 0x10
    bool bFlag;                     // 0x18
};

struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Post(Message_14014D780* pMessage);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Allocator_14014D780
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// the allocator, declared opaque so its virtual call is not devirtualized (as 0x1406577E0)
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern int g_00000001419D6558;   // 0x00000001419D6558
void sub_000000014010CF60(void* pSettings, unsigned long long nKey, const unsigned long long* pValue);   // 0x000000014010CF60

// Opens the given panel through the panel manager.
inline void OpenPanel_14010B950(const char* pPanel)
{
    Message_14014D780 tMessage;
    unsigned long long nTarget = HashName("OpenPanel");
    unsigned long long nAction = HashName("PanelManager");
    tMessage.pData = nullptr;
    tMessage.bFlag = true;
    tMessage.nAction = nAction;
    tMessage.nTarget = nTarget;
    if (pPanel)
    {
        sub_00000001406577E0((Buffer_1406577E0*)&tMessage, pPanel, strlen(pPanel) + 1);
        tMessage.bFlag = true;
    }
    if (g_0000000141EF6910)
        g_0000000141EF6910->Post(&tMessage);
    if (tMessage.pData)
        reinterpret_cast<Allocator_14014D780*>((char*)&g_0000000141A87F18)->Free(tMessage.pData);
}

// Records when the end-game timer runs out (90 seconds from now), opens its panel and clears 0x1419D6558.
// 0x000000014010B950
void sub_000000014010B950()
{
    unsigned long long nEnd = TIME_GetNanoseconds() + 90ull * 1000000000;
    sub_000000014010CF60(g_0000000141EF6918, 0, &nEnd);   // the second argument is never read and the original does not set it: its value is not known
    OpenPanel_14010B950("EndGameTimerPanel");
    g_00000001419D6558 = 0;
}
