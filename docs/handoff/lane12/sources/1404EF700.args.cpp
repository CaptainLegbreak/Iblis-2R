union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

// The transport that sends requests (lives at +0x5087E0 in the registry).
struct Transport_1404EF700
{
    virtual void Vf0(); virtual void Vf1(); virtual void Vf2(); virtual void Vf3();
    virtual void Send(unsigned long long nId, void* pPayload, unsigned short nType, bool bFlag);   // 0x20
};

struct Pending_1404EF700
{
    int nKind;                              // 0x00
    unsigned long long nTime;               // 0x08
};

struct Map_1404EF700
{
    void* aData[2];
};
Pending_1404EF700* sub_0000000140517F90(Map_1404EF700* pMap, const unsigned long long* pKey);   // 0x0000000140517F90

__forceinline void SetPending(Pending_1404EF700* p, int nKind, unsigned long long nTime)
{
    p->nKind = nKind;
    p->nTime = nTime;
}

struct Request_1404EF700
{
    char pad00[0x14];
    int nState;                             // 0x14
    void* pReply3;                          // 0x18
    void* pReply2;                          // 0x20
    char pad28[0x10];
    unsigned long long nNextId;             // 0x38
    Map_1404EF700 tPending;                 // 0x40
    void* pBlocker;                         // 0x50
    char pad58[0x2F0 - 0x58];
    bool bClosed;                           // 0x2F0

    void sub_00000001404EED80();   // 0x00000001404EED80
    void sub_00000001404EF700(void* pPayload, unsigned short nType, void* p4, void* p5, void* p6, void* p7, void* p8, bool bFlag);
};

// Sends a request unless one is already running or answered: resets, takes the next id, records it as pending with
// the current time, then hands it to the transport.
// 0x00000001404EF700
void Request_1404EF700::sub_00000001404EF700(void* pPayload, unsigned short nType, void* p4, void* p5_p, void* p6, void* p7, void* p8, bool bFlag)
{
    void* p5 = p5_p;
    if (nState == 1)
        return;
    if (nState == 3)
    {
        if (pReply3)
            return;
    }
    else if (nState == 2)
    {
        if (pReply2)
            return;
    }
    if (bClosed || pBlocker)
        return;
    sub_00000001404EED80();
    unsigned long long nId = nNextId++;
    nState = 3;
    SetPending(sub_0000000140517F90(&tPending, &nId), 1, TIME_GetNanoseconds());
    Transport_1404EF700* pTransport = (Transport_1404EF700*)((char*)sub_0000000140C062C0() + 0x5087E0);
    pTransport->Send(nId, pPayload, nType, bFlag);
}
