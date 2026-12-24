// Day/night light: when the level or act changes, tells the listeners whether the new area is indoors-type; then
// blends the current light color towards the next one of the act's cycle by the time of day, and tells a second
// list of listeners the fraction and the cycle step.
struct Storage_14006E5A0
{
    unsigned long long aWords[5];

    Storage_14006E5A0(Storage_14006E5A0& other);
};
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

inline Storage_14006E5A0::Storage_14006E5A0(Storage_14006E5A0& other)
{
    aWords[0] = 1;
    sub_000000014006E5A0(this, &other);
}
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Registry_140244490;
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
void sub_000000014006E4A0(char* pTarget, const void* pEvent);   // 0x000000014006E4A0

class Handler_14006E4A0
{
public:
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(const void* pEvent);
};

struct Listener_14006E4A0
{
    Storage_14006E5A0 tHandler;             // 0x00
    unsigned long long n28;                 // 0x28

    Listener_14006E4A0(Listener_14006E4A0& other) : tHandler(other.tHandler), n28(other.n28)
    {
    }

    ~Listener_14006E4A0()
    {
        Handler_14006E4A0* pHandler = (*(const unsigned char*)&tHandler & 1)
            ? (Handler_14006E4A0*)(tHandler.aWords[0] & ~1ULL) : (Handler_14006E4A0*)&tHandler;
        if (pHandler)
        {
            pHandler->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)&tHandler);
        }
    }

    Handler_14006E4A0* Get()
    {
        return (*(const unsigned char*)&tHandler & 1)
            ? (Handler_14006E4A0*)(tHandler.aWords[0] & ~1ULL) : (Handler_14006E4A0*)&tHandler;
    }

    void operator()(const void* pEvent)
    {
        if (Get())
            Get()->Invoke(pEvent);
    }
};

struct ListenerList_14006E4A0
{
    Listener_14006E4A0* pData;              // 0x00
    unsigned long long nCount;              // 0x08
};

// 0x14006E4A0's body, inlined for the second list.
inline void Notify_140252040(char* pTarget, const void* pEvent)
{
    if (!*(const char*)sub_0000000140244490())
        return;
    ListenerList_14006E4A0* pList = (ListenerList_14006E4A0*)pTarget;
    for (Listener_14006E4A0* pListener = pList->pData; pListener != pList->pData + pList->nCount; ++pListener)
    {
        Listener_14006E4A0 tListener(*pListener);
        tListener(pEvent);
    }
}

struct CycleStep_140252040
{
    int nAngle;                             // 0x00
    int n04;                                // 0x04
    unsigned char nRed;                     // 0x08
    unsigned char nGreen;                   // 0x09
    unsigned char nBlue;                    // 0x0A
    unsigned char n0B;                      // 0x0B
};
extern CycleStep_140252040 g_00000001418FF9B0[];   // 0x00000001418FF9B0
extern CycleStep_140252040 g_00000001418FFA10[];   // 0x00000001418FFA10
extern CycleStep_140252040 g_00000001418FFA60[];   // 0x00000001418FFA60
extern int g_0000000141C3A2C0;   // 0x0000000141C3A2C0
extern int g_0000000141E7D7A8;   // 0x0000000141E7D7A8
extern bool g_0000000141E7D7A4;   // 0x0000000141E7D7A4

struct Environment_140252040
{
    int nStep;                              // 0x00
    int n04;                                // 0x04
    float fTime;                            // 0x08
    char pad0C[0x10];
    unsigned char nRed;                     // 0x1C
    unsigned char nGreen;                   // 0x1D
    unsigned char nBlue;                    // 0x1E
    char pad1F[0x0D];
    int nUnitsPerDegree;                    // 0x2C
    char pad30[4];
    int bEclipse;                           // 0x34
};

struct AreaEvent_140252040
{
    bool bActive;                           // 0x00
    bool bChanged;                          // 0x01
};
struct LightEvent_140252040
{
    float fFraction;                        // 0x00
    int nStep;                              // 0x04
};

inline bool IsEclipseArea_140252040(int nLevel)
{
    return nLevel >= 40 && nLevel <= 46;
}

// 0x0000000140252040
void sub_0000000140252040(Environment_140252040* pEnv, int nLevel, int nAct)
{
    if (*(const char*)sub_0000000140244490())
    {
        bool bOld = IsEclipseArea_140252040(g_0000000141E7D7A8);
        bool bNew = IsEclipseArea_140252040(nLevel);
        int nEclipse = pEnv->bEclipse;
        bool bEclipse = nEclipse != 0;
        if (bEclipse != g_0000000141E7D7A4 || bOld != bNew)
        {
            bool bChanged = nAct != g_0000000141C3A2C0 || bOld != bNew;
            bool bActive = bNew && bEclipse;
            char* pRegistry = (char*)sub_0000000140244490();
            AreaEvent_140252040 tArea;
            tArea.bActive = bActive;
            tArea.bChanged = bChanged;
            sub_000000014006E4A0(pRegistry + 0x468, &tArea);
            nEclipse = pEnv->bEclipse;
        }
        g_0000000141C3A2C0 = nAct;
        g_0000000141E7D7A8 = nLevel;
        g_0000000141E7D7A4 = nEclipse != 0;
    }

    int nStep = pEnv->nStep;
    int nNextStep = nStep + 1;
    if (nStep == 5)
        nNextStep = 0;
    CycleStep_140252040* pStep;
    CycleStep_140252040* pNext;
    if (nAct == 3)
    {
        pStep = &g_00000001418FF9B0[nStep];
        pNext = &g_00000001418FF9B0[nNextStep];
    }
    else if (!pEnv->bEclipse)
    {
        pStep = &g_00000001418FFA10[nStep];
        pNext = &g_00000001418FFA10[nNextStep];
    }
    else
    {
        pStep = &g_00000001418FFA60[nStep];
        pNext = &g_00000001418FFA60[nNextStep];
    }

    int nStart = pEnv->nUnitsPerDegree * pStep->nAngle;
    int nEnd = pEnv->nUnitsPerDegree * pNext->nAngle;
    double fElapsed;
    if (pEnv->fTime >= nStart)
        fElapsed = pEnv->fTime - (double)nStart;
    else
        fElapsed = pEnv->fTime + (pEnv->nUnitsPerDegree * 360.0 - nStart);
    double fTotal = nEnd;
    if (nStart <= nEnd)
        fTotal -= nStart;
    else
        fTotal += pEnv->nUnitsPerDegree * 360.0 - nStart;
    double fFraction = fElapsed / fTotal;

    char* pRegistry = (char*)sub_0000000140244490();
    // align(4): the original keeps this 8-byte event at a 4-byte boundary (rsp+0x24)
    __declspec(align(4)) LightEvent_140252040 tLight;
    tLight.nStep = nStep;
    tLight.fFraction = (float)fFraction;
    Notify_140252040(pRegistry + 0x448, &tLight);

    int nRed = (int)((pNext->nRed - pStep->nRed) * fFraction + 0.5);
    int nGreen = (int)((pNext->nGreen - pStep->nGreen) * fFraction + 0.5);
    int nBlue = (int)((pNext->nBlue - pStep->nBlue) * fFraction + 0.5);
    pEnv->nRed = pStep->nRed + nRed;
    pEnv->nGreen = pStep->nGreen + nGreen;
    pEnv->nBlue = pStep->nBlue + nBlue;
}
