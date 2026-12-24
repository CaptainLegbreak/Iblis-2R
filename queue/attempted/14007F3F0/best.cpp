// Reports progress on an achievement to Steam: when the stats interface is up and both Steam flags are set, and the
// achievement (below 45) is not yet unlocked, raises its stored progress to the new value (capped at its maximum)
// and stores the stats.
struct ISteamUserStats_14007F3F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void GetAchievement(const char* szName, bool* pAchieved);   // 0x30
};

struct Context_140748070
{
    ISteamUserStats_14007F3F0* pInterface;
};

struct Context_1401203D0
{
    void* pInterface;
};

struct sub_0000000140746EF0_Client
{
    char unk0x00[0x80];
    void* (*pRelease)(void* pContextData);   // +0x80
};
// iblis: differs the +0x80 entry returns the initialised context here
typedef sub_0000000140746EF0_Client* sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0

extern char g_000000014189CDE8[];   // 0x000000014189CDE8
extern Context_1401203D0 g_000000014189CDF8;   // 0x000000014189CDF8
extern char g_0000000141C43D58[];   // 0x0000000141C43D58
extern Context_140748070 g_0000000141C43D68;   // 0x0000000141C43D68
extern unsigned char g_0000000141DD23A9;   // 0x0000000141DD23A9
extern unsigned char g_0000000141DD23AA;   // 0x0000000141DD23AA

int sub_00000001401CFEF0(char* pBuffer, const char* pFormat, ...);   // 0x00000001401CFEF0
void sub_0000000140754B00();   // 0x0000000140754B00

struct Progress_14007F3F0
{
    char unk00[8];
    unsigned long long nCurrent;            // 0x08
    unsigned long long nMaximum;            // 0x10
    char unk18[0x28 - 0x18];
};
extern Progress_14007F3F0 g_0000000141E0AED0[45];   // 0x0000000141E0AED0

inline Context_1401203D0* GetUtils_14007F3F0()
{
    if (g_0000000141E51BB0)
    {
        void* (*pInit)(void* pContextData) = g_0000000141E51BB0->pRelease;
        return (Context_1401203D0*)pInit(g_000000014189CDE8);
    }
    return &g_000000014189CDF8;
}

inline Context_140748070* GetUserStats_14007F3F0()
{
    if (g_0000000141E51BB0)
    {
        void* (*pInit)(void* pContextData) = g_0000000141E51BB0->pRelease;
        return (Context_140748070*)pInit(g_0000000141C43D58);
    }
    return &g_0000000141C43D68;
}

template <class T> inline const T& Min_14007F3F0(const T& a, const T& b) { return b < a ? b : a; }

// 0x000000014007F3F0
void sub_000000014007F3F0(void* pUnused, unsigned char nAchievement, unsigned long long nValue)
{
    (void)pUnused;
    if (!GetUtils_14007F3F0()->pInterface || !g_0000000141DD23AA || !g_0000000141DD23A9)
        return;
    if (nAchievement >= 45)
        return;
    bool bAchieved = false;
    char szName[32];
    sub_00000001401CFEF0(szName, "%d", nAchievement);
    GetUserStats_14007F3F0()->pInterface->GetAchievement(szName, &bAchieved);
    if (bAchieved)
        return;
    Progress_14007F3F0* pProgress = &g_0000000141E0AED0[nAchievement];
    if (pProgress->nCurrent < nValue || nValue >= pProgress->nMaximum)
    {
        pProgress->nCurrent = Min_14007F3F0(nValue, pProgress->nMaximum);
        sub_0000000140754B00();
    }
}
