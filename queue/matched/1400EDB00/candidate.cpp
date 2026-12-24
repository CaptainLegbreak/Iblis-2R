struct FadeState
{
    bool b0;
    bool b1;
    float fVal;
};

struct EventArg
{
    bool b0;
    bool b1;
};

extern bool g_0000000141D2591C;                     // 0x0000000141D2591C
extern bool g_0000000141D25924;                     // 0x0000000141D25924
extern FadeState g_0000000141DE56A8;                // 0x0000000141DE56A8
extern int g_0000000141DEAD54;                      // 0x0000000141DEAD54
extern int g_0000000141DEAD88;                      // 0x0000000141DEAD88
extern int g_0000000141DEB1A0;                      // 0x0000000141DEB1A0

struct Registry_140244490;
Registry_140244490* Events();   // 0x0000000140244490
void Notify(char* pTarget, const void* pEvent);   // 0x000000014006E4A0

// 0x00000001400EDB00
void sub_00000001400EDB00()
{
    g_0000000141DEAD54 = 0;
    g_0000000141DEB1A0 = 0;
    g_0000000141DEAD88 = 0;

    if (g_0000000141D2591C && g_0000000141D25924)
    {
        g_0000000141D2591C = false;
        g_0000000141D25924 = false;
    }

    g_0000000141DE56A8.b0 = false;
    g_0000000141DE56A8.b1 = true;
    float fVal = g_0000000141DE56A8.fVal;
    if (fVal <= 0.0f || fVal >= 140.0f)
    {
        g_0000000141DE56A8.fVal = 0.0f;
    }
    else
    {
        float fRem = 140.0f - fVal;
        g_0000000141DE56A8.fVal = fRem < 0.0f ? 0.0f : fRem;
    }

    char* pMgr = ((char*)Events());
    EventArg tArg;
    tArg.b0 = false;
    tArg.b1 = false;
    Notify(pMgr + 0x4C8, (const void*)&tArg.b0);
}
