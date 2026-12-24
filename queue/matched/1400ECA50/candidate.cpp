extern "C" unsigned long long strlen(const char* pString);

// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}

inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName, 0xCBF29CE484222325ull);
}

struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

// A UI message: its target and action names' hashes and a copied payload.
struct Message_1401224F0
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
    virtual void Post(Message_1401224F0* pMessage);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Allocator_1401224F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// the allocator, declared opaque so its virtual call is not devirtualized (as 0x1405E7EA0)
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern int g_00000001418E60CC;   // 0x00000001418E60CC
void sub_00000001400EDBA0(void* pSettings, unsigned long long nKey, const unsigned long long* pValue);   // 0x00000001400EDBA0

// Opens the given panel through the panel manager.
inline void OpenPanel_1400ECA50(const char* pPanel)
{
    Message_1401224F0 tMessage;
    unsigned long long nTarget = HashName("OpenPanel");
    unsigned long long nAction = HashName("PanelManager");
    tMessage.pData = nullptr;
    tMessage.bFlag = true;
    tMessage.nAction = nAction;
    tMessage.nTarget = nTarget;
    if (pPanel)
    {
        sub_00000001405E7EA0((Buffer_1405E7EA0*)&tMessage, pPanel, strlen(pPanel) + 1);
        tMessage.bFlag = true;
    }
    if (g_0000000141E076A8)
        g_0000000141E076A8->Post(&tMessage);
    if (tMessage.pData)
        reinterpret_cast<Allocator_1401224F0*>((char*)&g_0000000141998D18)->Free(tMessage.pData);
}

// Records when the end-game timer runs out (90 seconds from now), opens its panel and clears 0x1418E60CC.
// 0x00000001400ECA50
void sub_00000001400ECA50()
{
    unsigned long long nEnd = TIME_GetNanoseconds() + 90ull * 1000000000;
    sub_00000001400EDBA0(g_0000000141E076B0, 0, &nEnd);   // the second argument is never read and the original does not set it: its value is not known
    OpenPanel_1400ECA50("EndGameTimerPanel");
    g_00000001418E60CC = 0;
}
