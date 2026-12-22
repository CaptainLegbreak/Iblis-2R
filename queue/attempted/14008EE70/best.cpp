// Reports progress on an achievement to Steam: when the stats interface is up and both Steam flags are set, and the
// achievement (below 45) is not yet unlocked, raises its stored progress to the new value (capped at its maximum)
// and stores the stats.
struct ISteamUserStats_14008EE70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void GetAchievement(const char* szName, bool* pAchieved);   // 0x30
};

struct Context_1407B7D20
{
    ISteamUserStats_14008EE70* pInterface;
};

struct Context_140145EC0
{
    void* pInterface;
};

struct sub_00000001407B6C00_Client
{
    char unk0x00[0x80];
    void* (*pRelease)(void* pContextData);   // +0x80
};
// iblis: differs the +0x80 entry returns the initialised context here
typedef sub_00000001407B6C00_Client* sub_00000001407B6C00_ClientPtr;
extern sub_00000001407B6C00_ClientPtr g_0000000141F40E20;   // 0x0000000141F40E20

extern char g_000000014198BDE8[];   // 0x000000014198BDE8
extern Context_140145EC0 g_000000014198BDF8;   // 0x000000014198BDF8
extern char g_0000000141D32F78[];   // 0x0000000141D32F78
extern Context_1407B7D20 g_0000000141D32F88;   // 0x0000000141D32F88
extern unsigned char g_0000000141EC1681;   // 0x0000000141EC1681
extern unsigned char g_0000000141EC1682;   // 0x0000000141EC1682

int sub_0000000140212F60(char* pBuffer, const char* pFormat, ...);   // 0x0000000140212F60
void sub_00000001407C5550();   // 0x00000001407C5550

struct Progress_14008EE70
{
    char unk00[8];
    unsigned long long nCurrent;            // 0x08
    unsigned long long nMaximum;            // 0x10
    char unk18[0x28 - 0x18];
};
extern Progress_14008EE70 g_0000000141EFA140[45];   // 0x0000000141EFA140

inline Context_140145EC0* GetUtils_14008EE70()
{
    if (g_0000000141F40E20)
    {
        void* (*pInit)(void* pContextData) = g_0000000141F40E20->pRelease;
        return (Context_140145EC0*)pInit(g_000000014198BDE8);
    }
    return &g_000000014198BDF8;
}

inline Context_1407B7D20* GetUserStats_14008EE70()
{
    if (g_0000000141F40E20)
    {
        void* (*pInit)(void* pContextData) = g_0000000141F40E20->pRelease;
        return (Context_1407B7D20*)pInit(g_0000000141D32F78);
    }
    return &g_0000000141D32F88;
}

template <class T> inline const T& Min_14008EE70(const T& a, const T& b) { return b < a ? b : a; }

// 0x000000014008EE70
void sub_000000014008EE70(void* pUnused, unsigned char nAchievement, unsigned long long nValue)
{
    (void)pUnused;
    if (!GetUtils_14008EE70()->pInterface || !g_0000000141EC1682 || !g_0000000141EC1681)
        return;
    if (nAchievement >= 45)
        return;
    bool bAchieved = false;
    char szName[32];
    sub_0000000140212F60(szName, "%d", nAchievement);
    GetUserStats_14008EE70()->pInterface->GetAchievement(szName, &bAchieved);
    if (bAchieved)
        return;
    Progress_14008EE70* pProgress = &g_0000000141EFA140[nAchievement];
    if (pProgress->nCurrent < nValue || nValue >= pProgress->nMaximum)
    {
        pProgress->nCurrent = Min_14008EE70(nValue, pProgress->nMaximum);
        sub_00000001407C5550();
    }
}
