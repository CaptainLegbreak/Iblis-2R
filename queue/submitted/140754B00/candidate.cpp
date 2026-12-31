struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
union D2LargeIntegerStrc
{
    struct
    {
        unsigned int dwLowPart;
        unsigned int dwHighPart;
    };
    long long nQuadPart;
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
extern long long g_0000000141E09D98;   // 0x0000000141E09D98

struct ISteam_140748070
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Set(const char* szValue);
    virtual void Slot8();
    virtual void Slot9();
    virtual void Commit();
};
struct Context_140748070
{
    ISteam_140748070* pInterface;
};
struct sub_0000000140746EF0_Client
{
    char unk0x00[0x80];
    Context_140748070* (*pRelease)(void* pContextData);              // +0x80
};
// iblis: differs the +0x80 entry returns the initialised context here
typedef sub_0000000140746EF0_Client* sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0
extern char g_0000000141C43D58[];   // 0x0000000141C43D58
extern Context_140748070 g_0000000141C43D68;   // 0x0000000141C43D68

struct Settings_140748070
{
    char unk0x00[8];
    bool bEnabled;                          // 0x08
};
extern Settings_140748070* g_0000000141D3A9F8;   // 0x0000000141D3A9F8
int sub_00000001401CFEF0(char* pBuffer, const char* pFormat, ...);   // 0x00000001401CFEF0

// One achievement's progress: how much is done and how much of it completes the achievement.
struct Achievement_140754CE0
{
    unsigned char nId;                      // 0x00
    unsigned long long nDone;               // 0x08
    unsigned long long nRequired;           // 0x10
    bool bReport;                           // 0x18
    unsigned long long nReported;           // 0x20
};
extern Achievement_140754CE0 g_0000000141E0AED0[];   // 0x0000000141E0AED0

void sub_0000000140748070(void* pUnused, unsigned char nValue, unsigned long long nPos, unsigned long long nEnd);   // 0x0000000140748070
void sub_0000000140756110(Achievement_140754CE0* pAchievement);   // 0x0000000140756110
bool sub_0000000140756670();   // 0x0000000140756670

inline Context_140748070* GetContext_140748070()
{
    if (g_0000000141E51BB0)
    {
        Context_140748070* (*pInit)(void* pContextData) = g_0000000141E51BB0->pRelease;
        return pInit(g_0000000141C43D58);
    }
    return &g_0000000141C43D68;
}
inline bool IsComplete(unsigned char nId)
{
    const Achievement_140754CE0 tAchievement = g_0000000141E0AED0[nId];
    return nId < 45 && tAchievement.nDone >= tAchievement.nRequired;
}
inline void Unlock(unsigned char nId)
{
    char szValue[32];
    sub_00000001401CFEF0(szValue, "%d", nId);
    if (g_0000000141D3A9F8->bEnabled)
    {
        GetContext_140748070()->pInterface->Set(szValue);
        GetContext_140748070()->pInterface->Commit();
    }
}
inline long long GetSystemTimeNanoseconds()
{
    D2FileTimeStrc tTime;
    g_0000000141C2D868(&tTime);
    D2LargeIntegerStrc tValue;
    tValue.dwHighPart = tTime.dwHighDateTime;
    tValue.dwLowPart = tTime.dwLowDateTime;
    return (tValue.nQuadPart - 116444736000000000ll) * 100;
}

__forceinline unsigned long long GetMinutesSince(const long long& nStart) { return static_cast<unsigned long long>((GetSystemTimeNanoseconds() - nStart) / 60000000000ll); }
inline long long GetNow()
{
    D2FileTimeStrc tTime;
    g_0000000141C2D868(&tTime);
    D2LargeIntegerStrc tValue;
    tValue.dwHighPart = tTime.dwHighDateTime;
    tValue.dwLowPart = tTime.dwLowDateTime;
    const long long nTime = tValue.nQuadPart - 116444736000000000ll;
    for (int i = 0; i < 1; ++i) {}   // non-original: it keeps the subtraction apart from the multiplication
    return nTime * 100;
}

// Passes an achievement's progress on to Steam, and saves the progress when five minutes have passed since the last time.
// 0x0000000140754B00
void sub_0000000140754B00(unsigned char nStep, Achievement_140754CE0* pAchievement)
{
    if (IsComplete(pAchievement->nId))
    {
        Unlock(pAchievement->nId);
    }
    else if (pAchievement->bReport)
    {
        const unsigned long long nRequired = pAchievement->nRequired;
        const unsigned long long nDone = pAchievement->nDone;
        unsigned long long nTotal = nRequired;
        if (nTotal == 0)
            nTotal = 1;
        if ((nDone - pAchievement->nReported) * 100 / nTotal >= 5)
        {
            sub_0000000140748070(nullptr, pAchievement->nId, pAchievement->nDone, nRequired);
            pAchievement->nReported = pAchievement->nDone;
        }
    }
    sub_0000000140756110(pAchievement);
    if (GetMinutesSince(g_0000000141E09D98) > 5)
    {
        g_0000000141E09D98 = GetNow();
        sub_0000000140756670();
    }
}
