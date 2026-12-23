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

struct State_1404EE360;
void sub_00000001404EE360(State_1404EE360* pBase);   // 0x00000001404EE360
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

struct Value_140517F90
{
    int nFirst;                                        // +0x00
    unsigned long long nTime;                          // +0x08
};
struct Map_140517F90
{
    Value_140517F90* sub_0000000140517F90(const unsigned long long& nKeyRef);   // 0x0000000140517F90
};
struct Text_1404EF0B0
{
    const unsigned char* pBegin;                       // +0x00
    const unsigned char* pEnd;                         // +0x08
};
struct Queues_1404EF0B0
{
    void Add(int nValue, const Text_1404EF0B0* pText);   // 0x00000001404EF0B0
};

struct Transport_1404EF5B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Send(unsigned long long nPacket, void* pPeer, const unsigned char* pData, unsigned long long nSize);   // 0x30
};
struct Registry_1404EF5B0
{
    char _unk0x000000[0x5087E0];
    Transport_1404EF5B0 tTransport;                // +0x5087E0
};

struct Session_1404EF5B0
{
    char _unk0x00[0x14];
    int nState;                                        // +0x14
    void* pPeer;                                       // +0x18
    char _unk0x20[0x30 - 0x20];
    unsigned long long nLastSent;                      // +0x30
    unsigned long long nNextPacket;                    // +0x38
    Map_140517F90 tPackets;                            // +0x40
    char _unk0x41[0x20328 - 0x41];
    Queues_1404EF0B0* pQueues;                         // +0x20328
    int nPhase;                                        // +0x20330

    void Send(const Text_1404EF0B0* pText);
    void SendNumbered(const Text_1404EF0B0* pText);
    void SendQueued(const Text_1404EF0B0* pText);
};

// Sends a numbered packet and notes when it went.
inline void Session_1404EF5B0::SendNumbered(const Text_1404EF0B0* pText)
{
    const unsigned long long nPacket = nNextPacket++;
    nPhase = 2;
    const unsigned long long nNow = TIME_GetNanoseconds();
    nLastSent = nNow;
    Value_140517F90* const pValue = tPackets.sub_0000000140517F90(nPacket);
    pValue->nFirst = 0;
    pValue->nTime = nNow;
    const unsigned char* const pData = pText->pBegin;
    const unsigned long long nSize = pText->pEnd - pData;
    void* const pTo = pPeer;
    reinterpret_cast<Registry_1404EF5B0*>(sub_0000000140C062C0())->tTransport.Send(nPacket, pTo, pData, nSize);
}

// Queues a packet for the peer.
inline void Session_1404EF5B0::SendQueued(const Text_1404EF0B0* pText)
{
    nLastSent = TIME_GetNanoseconds();
    pQueues->Add(0, pText);
}

// Sends a packet to the peer, or queues it while the session is still being set up.
// 0x1404EF5B0
void Session_1404EF5B0::Send(const Text_1404EF0B0* pText)
{
    if (nState == 3)
    {
        if (!pPeer)
            return;
        if (nPhase == 3)
        {
            sub_00000001404EE360(reinterpret_cast<State_1404EE360*>(this));
            return;
        }
        SendNumbered(pText);
    }
    else if (nState == 1)
    {
        SendQueued(pText);
    }
}
