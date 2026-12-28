// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// A formatted text.
struct String_0000000140B47220
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_0000000140B47220(const char* szFormat, ...);   // 0x0000000140B47220
    ~String_0000000140B47220()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    __forceinline const char* c_str() const { return pData; }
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
// The server's answer.
struct Response
{
    char a00[0x38];
    const String_0000000140B47220* pAddress;   // 0x38
};
struct IConnection
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Close(void* pHandle);
};
struct GameMaster
{
    char a000[0x28];
    IConnection* pConnection;               // 0x028
    char a030[0x40 - 0x30];
    IPorts* pPorts;                         // 0x040
    char a048[0x210 - 0x48];
    IProgress tProgress;                    // 0x210
    char a218[0x308 - 0x218];
    unsigned long long nTest;               // 0x308
};
struct Error
{
    int nCode;                              // 0x00
    int nDetail;                            // 0x04
    __forceinline bool Ok() const { return nCode == 0 && nDetail == 0; }

};
struct Proxied
{
    GameMaster* pMaster;                    // 0x00
    unsigned long long nId;                 // 0x08
    unsigned short nPort;                   // 0x10
    ITimer* pTimer;                         // 0x18
};
struct OnRemoteSend
{
    GameMaster* pMaster;                    // 0x00
    unsigned long long nId;                 // 0x08
    void* pHandle;                          // 0x10
    Proxied tProxied;                       // 0x18

    void Invoke(unsigned long long nError, const Response& tResponse) const;
};

// The server answered: reports the address it saw. When it could not send, the test is over and games need a proxy.
// 0x00000001412EF150
void OnRemoteSend::Invoke(unsigned long long nError, const Response& tResponse) const
{
    pMaster->tProgress.Report(nId, 2, String_0000000140B47220("External IP is %s", tResponse.pAddress->c_str()).c_str(), String_0000000140B47220("Udp.ExternalIp|address=%s", tResponse.pAddress->c_str()).c_str());
    if (reinterpret_cast<const Error&>(nError).Ok())
    {
        pMaster->tProgress.Report(nId, 2, "Remote send Success. Waiting for data...", "Udp.Success");
    }
    else
    {
        pMaster->tProgress.Report(nId, 3, "\tFailed. Are you authenticated?", "Udp.Failure");
        pMaster->pConnection->Close(pHandle);
        tProxied.pMaster->pPorts->Release(tProxied.nPort);
        tProxied.pTimer->Stop();
        tProxied.pMaster->tProgress.Report(tProxied.nId, 3, "Games will be proxied", "Proxy.Required");
        tProxied.pMaster->nTest = 0;
        tProxied.pMaster->tProgress.Finish(tProxied.nId);
    }
}
