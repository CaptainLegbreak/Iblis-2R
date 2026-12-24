// A WebSocket connection's control-frame handler: a close frame goes to the close handler; a ping is answered
// with a pong (no more often than the pong interval allows); a pong pushes the ping deadline out by the ping
// interval.
struct Duration_141243070
{
    long long nTicks;
};

// non-original: std::chrono-style time point arithmetic
struct TimePoint_141243070
{
    long long nTicks;

    TimePoint_141243070 operator+(const Duration_141243070& tDuration) const
    {
        TimePoint_141243070 tResult;
        tResult.nTicks = nTicks + tDuration.nTicks;
        return tResult;
    }
    bool operator<(const TimePoint_141243070& tOther) const { return nTicks < tOther.nTicks; }
};

struct Clock_141243070
{
    virtual void Slot0();
    virtual TimePoint_141243070 Now();
};

struct Connection_141243190
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsServer();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void OnClose(unsigned char nOpcode, const void* pPayload, unsigned long long nLength);   // 0x58
    char aUnknown08[0x228 - 0x08];
    unsigned long long nClock;              // 0x228: the clock, or a tagged pointer to it
    char aUnknown230[0x250 - 0x230];
    Duration_141243070 tPongInterval;       // 0x250
    Duration_141243070 tPingInterval;       // 0x258
    char aUnknown260[0x270 - 0x260];
    TimePoint_141243070 tPingDeadline;      // 0x270
    TimePoint_141243070 tNextPong;          // 0x278

    Clock_141243070* GetClock()
    {
        unsigned long long* pStorage = &nClock;
        if (*reinterpret_cast<unsigned char*>(pStorage) & 1)
            pStorage = reinterpret_cast<unsigned long long*>(*pStorage & ~1ull);
        return reinterpret_cast<Clock_141243070*>(pStorage);
    }

    void SendFrame(unsigned char nOpcode, const void* pPayload, unsigned long long nLength);   // 0x0000000141243190
    void OnControlFrame(unsigned char nOpcode, const void* pPayload, unsigned long long nLength);
};

// 0x0000000141243070
void Connection_141243190::OnControlFrame(unsigned char nOpcode, const void* pPayload, unsigned long long nLength)
{
    switch (static_cast<int>(nOpcode))
    {
    case 8:
        OnClose(nOpcode, pPayload, nLength);
        break;
    case 9:
    {
        const TimePoint_141243070 tCheck = GetClock()->Now();
        if (tNextPong < tCheck)
        {
            const TimePoint_141243070 tNow = GetClock()->Now();
            tNextPong = tNow + tPongInterval;
            SendFrame(10, pPayload, nLength);
        }
        break;
    }
    case 10:
    {
        const TimePoint_141243070 tNow = GetClock()->Now();
        tPingDeadline = tNow + tPingInterval;
        break;
    }
    }
}
