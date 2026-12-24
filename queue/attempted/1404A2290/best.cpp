// Advances a connection: restarts it when it is closed or ready, answers 'i' while it waits, and in state 3 records
// a timed request and hands it to the registry before restarting.
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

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

struct State_1404A1590;
void sub_00000001404A1590(State_1404A1590* pState);   // 0x00000001404A1590

struct Value_1404A9BD0
{
    int nFirst;                             // 0x00
    unsigned long long nSecond;             // 0x08
};
struct Map_1404A9BD0
{
    unsigned long long nBucketCount;        // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Value_1404A9BD0* sub_00000001404A9BD0(const unsigned long long& nKeyRef);   // 0x00000001404A9BD0
};

struct Requests_1404A2290
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Add(unsigned long long nKey, void* pHolder);   // 0x28
};

struct Registry_140B8B7B0
{
    char unk0x000000[0x5087E0];
    Requests_1404A2290 tRequests;           // 0x5087E0
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

struct Session_1404A2290
{
    char unk0x00000[0x20038];
    int nState;                             // 0x20038
};

struct Span_1404A2290
{
    const char* pBegin;
    const char* pEnd;
};

struct Connection_1404A2290
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Send(Span_1404A2290* pSpan);   // 0x30
    virtual void Slot38();
    virtual bool IsReady();                     // 0x40

    char unk0x08[0x0C];
    int nState;                             // 0x14
    void* pHolder;                          // 0x18
    void* pLink;                            // 0x20
    char unk0x28[0x10];
    unsigned long long nNextRequest;        // 0x38
    Map_1404A9BD0 tRequests;                // 0x40
    char unk0x60[0x2F0 - 0x60];
    bool bWaiting;                          // 0x2F0
    char unk0x2F1[0x20328 - 0x2F1];
    Session_1404A2290* pSession;            // 0x20328

    void Update();
    void Restart() { sub_00000001404A1590((State_1404A1590*)this); }
    void SendIdle()
    {
        char c = 'i';
        Span_1404A2290 tSpan = { &c, &c + 1 };
        Send(&tSpan);
    }
};

// 0x00000001404A2290
void Connection_1404A2290::Update()
{
    if (nState == 2 && !pLink)
    {
        Restart();
        return;
    }
    if (IsReady() && ((nState == 2 && pLink) || nState == 1))
    {
        Restart();
        return;
    }
    if ((nState == 2 && pLink) || pSession->nState == 2)
    {
        SendIdle();
        return;
    }
    if (nState != 3)
        return;
    {
        unsigned long long nKey = nNextRequest++;
        unsigned long long nTime = TIME_GetNanoseconds();
        Value_1404A9BD0* pValue = tRequests.sub_00000001404A9BD0(nKey);
        pValue->nFirst = 2;
        pValue->nSecond = nTime;
        void* pOwner = pHolder;
        bWaiting = true;
        sub_0000000140B8B7B0()->tRequests.Add(nKey, pOwner);
    }
    Restart();
}
