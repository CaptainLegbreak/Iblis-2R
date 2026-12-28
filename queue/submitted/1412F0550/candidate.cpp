// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
// A formatted text.
struct String_0000000140B47220
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_0000000140B47220()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
    String_0000000140B47220(const char* szFormat, ...);   // 0x0000000140B47220
    String_0000000140B47220(const char* pText, unsigned long long nLength, int) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    ~String_0000000140B47220()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    __forceinline const char* c_str() const { return pData; }
    __forceinline void Take(String_0000000140B47220&& t) { reinterpret_cast<String_14007A040*>(this)->MoveFrom(reinterpret_cast<String_14007A040&>(t)); }
    __forceinline unsigned long long Find(char c) const
    {
        const char* const pText = pData;
        const unsigned long long nLength = nSize;
        unsigned long long i = 0;
        for (; i + 1 <= nLength; ++i)
        {
            const char* const pAt = pText + i;
            unsigned long long j = 0;
            for (;;)
            {
                if (j >= 1)
                    return i;
                if (pAt[j] != (&c)[j])
                    break;
                ++j;
            }
        }
        return ~0ull;
    }
    __forceinline String_0000000140B47220 Left(unsigned long long n) const { return String_0000000140B47220(pData, n >= nSize ? nSize : n, 0); }
};
// A host and port: kind 2, the host text, the address and the port.
struct Address_1412BF6B0
{
    int nKind;                              // 0x00
    String_0000000140B47220 tHost;          // 0x08
    unsigned int nAddress;                  // 0x30
    unsigned short nPort;                   // 0x34

    Address_1412BF6B0(unsigned int n) : nKind(2), nAddress(n), nPort(0) {}
    String_0000000140B47220 sub_00000001412BF6B0() const;   // 0x00000001412BF6B0
};
struct IProgress
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Report(unsigned long long nId, int nLevel, const char* szText, const char* szName);
    virtual void Finish(unsigned long long nId);
};
struct ITimers
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Stop(unsigned long long nId);
};
struct GameMaster
{
    char a000[0x28];
    ITimers* pTimers;                       // 0x028
    char a030[0x210 - 0x30];
    IProgress tProgress;                    // 0x210
};
struct Ref_1412F5A30 { void* p; void* pCounts; };
struct Next { char a[0x38]; };
struct Closure_1412EF340 { char a[0x50]; };
void sub_00000001412EEA50(void* pNext, int nFlags, unsigned short nPort, void* pFirst, void* pSecond);   // 0x00000001412EEA50
void sub_00000001412EF340(Closure_1412EF340* pClosure, unsigned short nPort, const Ref_1412F5A30& tFirst, const Ref_1412F5A30& tSecond);   // 0x00000001412EF340
struct OnUpnp
{
    GameMaster* pMaster;                    // 0x00
    unsigned long long nTimer;              // 0x08
    unsigned long long nId;                 // 0x10
    Next tNext;                             // 0x18
    unsigned long long n50;                 // 0x50
    Ref_1412F5A30 tFirst;                   // 0x58
    Ref_1412F5A30 tSecond;                  // 0x68
    Closure_1412EF340 tPunch;               // 0x78
    unsigned short nPort;                   // 0xc8

    void sub_00000001412F0550(bool bOpened, unsigned int nAddress, unsigned short nExternal);
};

// The router's answer to the request for a port: reports it, then goes on with the ping test, or with the nat punch when there was none.
// 0x00000001412F0550
void OnUpnp::sub_00000001412F0550(bool bOpened, unsigned int nAddress, unsigned short nExternal)
{
    pMaster->pTimers->Stop(nTimer);
    if (nAddress)
    {
        String_0000000140B47220 tText = Address_1412BF6B0(nAddress).sub_00000001412BF6B0();
        tText.Take(tText.Left(tText.Find(':')));
        pMaster->tProgress.Report(nId, 1, String_0000000140B47220("\tUPNP reported External IP is %s", tText.c_str()).c_str(), String_0000000140B47220("Upnp.ExternalIp|address=%s", tText.c_str()).c_str());
    }
    if (bOpened)
    {
        pMaster->tProgress.Report(nId, 1, String_0000000140B47220("\tSuccess. External port is %u", nExternal).c_str(), String_0000000140B47220("Upnp.Success|port=%u", nExternal).c_str());
        sub_00000001412EEA50(&tNext, 0, nExternal, &tFirst, &tSecond);
    }
    else
    {
        pMaster->tProgress.Report(nId, 2, "\tFailed. Maybe UPNP not supported?", "Upnp.Failed");
        sub_00000001412EF340(&tPunch, nPort, tFirst, tSecond);
    }
}
