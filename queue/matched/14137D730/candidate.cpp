// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// A formatted text.
struct String_0000000140BC1560
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_0000000140BC1560(const char* szFormat, ...);   // 0x0000000140BC1560
    ~String_0000000140BC1560()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    __forceinline const char* c_str() const { return pData; }
};
// The answers to the pings that went out.
struct PingResults
{
    char a00[0x38];
    const unsigned int* pTimes;             // 0x38
    unsigned long long nTimes;              // 0x40

    __forceinline const unsigned int* begin() const { return pTimes; }
    __forceinline const unsigned int* end() const { return pTimes + nTimes; }
};
struct IProgress
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Report(unsigned long long nId, int nLevel, const char* szText, const char* szName);
    virtual void Finish(unsigned long long nId);
};
struct IPorts
{
    virtual void Slot0(); virtual void Slot1();
    virtual void Release(unsigned short nPort);
};
struct ITimer
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual void Stop();
};
struct GameMaster
{
    char a000[0x40];
    IPorts* pPorts;                         // 0x040
    char a048[0x210 - 0x48];
    IProgress tProgress;                    // 0x210
    char a218[0x300 - 0x218];
    unsigned long long nTest;               // 0x300
};
// The next test: asks the server to answer from another address.
struct Next
{
    char a00[0x20];
    unsigned int nAddress;                  // 0x20
    unsigned short nPort;                   // 0x24
    ITimer* pTimer;                         // 0x28
    void* p30;                              // 0x30
    GameMaster* pMaster;                    // 0x38
    unsigned long long nId;                 // 0x40
};
struct OnFirstPing;
void sub_000000014137C800(const Next* pNext, unsigned int nAddress, unsigned short nPort, const OnFirstPing* pTest, ITimer* const* ppTimer);   // 0x000000014137C800
struct OnFirstPing
{
    const PingResults* pResults;            // 0x00
    void* p08;                              // 0x08
    GameMaster* pMaster;                    // 0x10
    unsigned long long nId;                 // 0x18
    Next tNext;                             // 0x20

    void Invoke() const;
};

// The answers of the first ping test are in: reports them. Without any the second test starts, otherwise games need no proxy.
// 0x000000014137D730
void OnFirstPing::Invoke() const
{
    unsigned int i = 0;
    for (const unsigned int& nTime : *pResults)
    {
        pMaster->tProgress.Report(nId, 1, String_0000000140BC1560("\tReceived data (Ping time: %u ms)", nTime).c_str(), String_0000000140BC1560("Ping.ReceivedData|Time=%u", nTime).c_str());
        if (++i >= 3)
            break;
    }
    if (pResults->nTimes == 0)
    {
        pMaster->tProgress.Report(nId, 3, "\tFailed. Did not receive any data", "Ping.NoData");
        sub_000000014137C800(&tNext, tNext.nAddress, tNext.nPort, this, &tNext.pTimer);
    }
    else
    {
        if (pResults->nTimes < 3)
            pMaster->tProgress.Report(nId, 2, "\tMissing some data", "Ping.PartialFailure");
        else
            pMaster->tProgress.Report(nId, 1, "\tSuccess", "Ping.Success");
        tNext.pMaster->pPorts->Release(tNext.nPort);
        tNext.pTimer->Stop();
        tNext.pMaster->tProgress.Report(tNext.nId, 1, "Games will not be proxied", "Proxy.NotRequired");
        tNext.pMaster->nTest = 0;
        tNext.pMaster->tProgress.Finish(tNext.nId);
    }
}
