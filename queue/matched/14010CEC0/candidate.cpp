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

extern bool g_0000000141E14B9C;                     // 0x0000000141E14B9C
extern bool g_0000000141E14BA4;                     // 0x0000000141E14BA4
extern FadeState g_0000000141ED4980;                // 0x0000000141ED4980
extern int g_0000000141ED9FF4;                      // 0x0000000141ED9FF4
extern int g_0000000141EDA028;                      // 0x0000000141EDA028
extern int g_0000000141EDA440;                      // 0x0000000141EDA440

struct Registry_14028B4C0;
Registry_14028B4C0* Events();   // 0x000000014028B4C0
void Notify(char* pTarget, const void* pEvent);   // 0x00000001400780C0

// 0x000000014010CEC0
void sub_000000014010CEC0()
{
    g_0000000141ED9FF4 = 0;
    g_0000000141EDA440 = 0;
    g_0000000141EDA028 = 0;

    if (g_0000000141E14B9C && g_0000000141E14BA4)
    {
        g_0000000141E14B9C = false;
        g_0000000141E14BA4 = false;
    }

    g_0000000141ED4980.b0 = false;
    g_0000000141ED4980.b1 = true;
    float fVal = g_0000000141ED4980.fVal;
    if (fVal <= 0.0f || fVal >= 140.0f)
    {
        g_0000000141ED4980.fVal = 0.0f;
    }
    else
    {
        float fRem = 140.0f - fVal;
        g_0000000141ED4980.fVal = fRem < 0.0f ? 0.0f : fRem;
    }

    char* pMgr = ((char*)Events());
    EventArg tArg;
    tArg.b0 = false;
    tArg.b1 = false;
    Notify(pMgr + 0x4C8, (const void*)&tArg.b0);
}
