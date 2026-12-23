int sub_0000000140212F60(char* pBuffer, const char* pFormat, ...);   // 0x0000000140212F60

struct ISteamUserStats_1407C5730
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual bool GetAchievement(const char* pName, bool* pAchieved);
};

struct Context_1407B7D20
{
    ISteamUserStats_1407C5730* pUserStats;
};

struct SteamClient_1407C5730
{
    char aPad00[0x80];
    Context_1407B7D20* (*pContextInit)(void* pContextData);   // 0x80
};

struct sub_00000001407B6C00_ClientPtr;
extern sub_00000001407B6C00_ClientPtr g_0000000141F40E20;   // 0x0000000141F40E20
// iblis: differs this unit's own view of the types; same registers and sizes
extern char g_0000000141D32F78[];                    // 0x0000000141D32F78
extern Context_1407B7D20 g_0000000141D32F88;    // 0x0000000141D32F88
// iblis: differs this unit's own view of the types; same registers and sizes

// One achievement's progress: a mask of the steps done and the mask of steps that completes it.
struct Achievement_1407C5730
{
    unsigned char nId;                  // 0x00
    unsigned long long nDone;           // 0x08
    unsigned long long nRequired;       // 0x10
    char aPad18[0x10];
};

extern Achievement_1407C5730 g_0000000141EFA140[];   // 0x0000000141EFA140

void sub_00000001407C5550(unsigned char nStep, Achievement_1407C5730* pAchievement);   // 0x00000001407C5550

// Marks step nStep of achievement nId done, unless Steam says the achievement is already unlocked, and passes the
// progress on.
// 0x00000001407C5730
void sub_00000001407C5730(void* pThis, unsigned char nId, unsigned char nStep)
{
    if (nId >= 45)
        return;
    bool bAchieved = false;
    char szName[32];
    sub_0000000140212F60(szName, "%d", nId);
    Context_1407B7D20* pContext;
    if ((*(SteamClient_1407C5730**)&g_0000000141F40E20))
    {
        Context_1407B7D20* (*pContextInit)(void*) = (*(SteamClient_1407C5730**)&g_0000000141F40E20)->pContextInit;
        pContext = pContextInit(g_0000000141D32F78);
    }
    else
        pContext = &g_0000000141D32F88;
    pContext->pUserStats->GetAchievement(szName, &bAchieved);
    [&]() -> void
    {
        if (bAchieved)
            return;
        Achievement_1407C5730* pAchievement = &g_0000000141EFA140[nId];
        unsigned long long nDone = pAchievement->nDone;
        unsigned long long nBit = 1ull << nStep;
        if ((nDone & nBit) && (pAchievement->nRequired & nDone) != pAchievement->nRequired)
            return;
        nDone |= nBit;
        pAchievement->nDone = nDone;
        sub_00000001407C5550(nStep, pAchievement);
    }();
}
