// plain
struct IProgress
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Report(unsigned long long nId, int nLevel, const char* szText, const char* szName);
    virtual void Finish(unsigned long long nId);
};
struct ILock
{
    virtual void Slot0();
    virtual void Lock(int nMilliseconds);
    virtual void Unlock();
};
struct Guard
{
    ILock* const pLock;

    __forceinline Guard(ILock* p) : pLock(p) { pLock->Lock(0); }
    __forceinline ~Guard() { pLock->Unlock(); }
};
struct IFirewall
{
    virtual void Slot0();
    virtual bool IsWhitelisted();
};
struct GameMaster
{
    char a000[0x20];
    ILock* pLock;                           // 0x020
    char a028[0x50 - 0x28];
    IFirewall* pFirewall;                   // 0x050
    char a058[0x210 - 0x58];
    IProgress tProgress;                    // 0x210
    char a218[0x308 - 0x218];
    unsigned long long nTest;               // 0x308

    __forceinline IProgress& Progress() { return tProgress; }
    __forceinline void Log(unsigned long long nId, int nLevel, const char* szText, const char* szName) { IProgress* const p = &tProgress; p->Report(nId, nLevel, szText, szName); }
    void Diagnose(unsigned long long nId);
};
struct alignas(16) Step
{
    void* a[2];                             // 0x00

    __forceinline Step(GameMaster* p, unsigned long long n) { a[0] = p; a[1] = (void*)n; }
};

// The same, not aligned.
struct End
{
    void* a[2];                             // 0x00

    __forceinline End(GameMaster* p, unsigned long long n) { a[0] = p; a[1] = (void*)n; }
};
struct Ends
{
    End t00;                               // 0x00
    End t10;                               // 0x10

    __forceinline Ends(const End& a, const End& b) : t00(a), t10(b) {}
};
struct Tests
{
    Step t00;                               // 0x00
    Ends t10;                               // 0x10
    Step t30;                               // 0x30

    __forceinline Tests(const Step& a, Ends b, const Step& c) : t00(a), t10(b), t30(c) {}
};
struct PingTest
{
    Step t00;                               // 0x00
    Tests tTests;                           // 0x10

    __forceinline PingTest(const Step& a, const Tests& b) : t00(a), tTests(b) {}
};
struct UpnpTest
{
    GameMaster* pMaster;                    // 0x00
    unsigned long long nId;                 // 0x08
    Tests tTests;                           // 0x10
    PingTest tPing;                         // 0x50

    __forceinline UpnpTest(GameMaster* p, unsigned long long n, const Tests& b, const PingTest& c) : pMaster(p), nId(n), tTests(b), tPing(c) {}
};
struct BindTest
{
    GameMaster* pMaster;                    // 0x00
    unsigned long long nId;                 // 0x08
    UpnpTest tUpnp;                         // 0x10

    __forceinline BindTest(GameMaster* p, unsigned long long n, const UpnpTest& b) : pMaster(p), nId(n), tUpnp(b) {}
    void sub_00000001412F0870() const;   // 0x00000001412F0870
};

// Starts the network test: reports the firewall and goes on to binding the port. Only one test runs at a time.
// 0x00000001412EDD80
void GameMaster::Diagnose(unsigned long long nId)
{
    Guard tGuard(pLock);
    IProgress& rProgress = tProgress;
    if (nTest)
    {
        rProgress.Report(nId, 3, "Network Diagnostic already in progress", "AlreadyInProgress");
        rProgress.Finish(nId);
        return;
    }
    nTest = nId;
    tProgress.Report(nId, 0, "Starting Network Diagnostic", "Commencing");
    const Ends tEnds(End(this, nId), End(this, nId));
    const Tests tTests(Step(this, nId), tEnds, Step(this, nId));
    const BindTest tBind(this, nId, UpnpTest(this, nId, tTests, PingTest(Step(this, nId), tTests)));
    rProgress.Report(nId, 0, "Checking firewall...", "Firewall.Commencing");
    if (pFirewall->IsWhitelisted())
        rProgress.Report(nId, 1, "\tGame is whitelisted in the Windows firewall", "Firewall.Whitelisted");
    else
        tProgress.Report(nId, 2, "\tGame is not whitelisted in Windows firewall", "Firewall.NotWhitelisted");
    tBind.sub_00000001412F0870();
}

