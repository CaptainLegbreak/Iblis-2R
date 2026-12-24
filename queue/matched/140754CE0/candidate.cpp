int sub_00000001401CFEF0(char* pBuffer, const char* pFormat, ...);   // 0x00000001401CFEF0

struct ISteamUserStats_140754CE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual bool GetAchievement(const char* pName, bool* pAchieved);
};

struct Context_140748070
{
    ISteamUserStats_140754CE0* pUserStats;
};

struct SteamClient_140754CE0
{
    char aPad00[0x80];
    Context_140748070* (*pContextInit)(void* pContextData);   // 0x80
};

struct sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0
// iblis: differs this unit's own view of the types; same registers and sizes
extern char g_0000000141C43D58[];                    // 0x0000000141C43D58
extern Context_140748070 g_0000000141C43D68;    // 0x0000000141C43D68

// One achievement's progress: a mask of the steps done and the mask of steps that completes it.
struct Achievement_140754CE0
{
    unsigned char nId;                  // 0x00
    unsigned long long nDone;           // 0x08
    unsigned long long nRequired;       // 0x10
    char aPad18[0x10];
};

extern Achievement_140754CE0 g_0000000141E0AED0[];   // 0x0000000141E0AED0

void sub_0000000140754B00(unsigned char nStep, Achievement_140754CE0* pAchievement);   // 0x0000000140754B00

// Marks step nStep of achievement nId done, unless Steam says the achievement is already unlocked, and passes the
// progress on.
// 0x0000000140754CE0
void sub_0000000140754CE0(void* pThis, unsigned char nId, unsigned char nStep)
{
    if (nId >= 45)
        return;
    bool bAchieved = false;
    char szName[32];
    sub_00000001401CFEF0(szName, "%d", nId);
    Context_140748070* pContext;
    if ((*(SteamClient_140754CE0**)&g_0000000141E51BB0))
    {
        Context_140748070* (*pContextInit)(void*) = (*(SteamClient_140754CE0**)&g_0000000141E51BB0)->pContextInit;
        pContext = pContextInit(g_0000000141C43D58);
    }
    else
        pContext = &g_0000000141C43D68;
    pContext->pUserStats->GetAchievement(szName, &bAchieved);
    [&]() -> void
    {
        if (bAchieved)
            return;
        Achievement_140754CE0* pAchievement = &g_0000000141E0AED0[nId];
        unsigned long long nDone = pAchievement->nDone;
        unsigned long long nBit = 1ull << nStep;
        if ((nDone & nBit) && (pAchievement->nRequired & nDone) != pAchievement->nRequired)
            return;
        nDone |= nBit;
        pAchievement->nDone = nDone;
        sub_0000000140754B00(nStep, pAchievement);
    }();
}
