// iblis: std:c++17
struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pTime);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
// Nanoseconds since 1970.
inline unsigned long long GetSystemTimeNanoseconds()
{
    D2FileTimeStrc tFile;
    g_0000000141C2D868(&tFile);
    union { D2FileTimeStrc t; unsigned long long n; } tValue;
    tValue.t.dwHighDateTime = tFile.dwHighDateTime;
    tValue.t.dwLowDateTime = tFile.dwLowDateTime;
    return (tValue.n - 0x19DB1DED53E8000) * 100;
}
// A time in nanoseconds.
struct Time
{
    unsigned long long n;                   // 0x00

    operator unsigned long long() const { return n; }
};
struct Text { const char* pData; const char* c_str() const { return pData; } };
// One of the servers to ping.
struct PingServer
{
    char a00[0x38];
    const Text* pAddress;                   // 0x38
    const Text* pRegion;                    // 0x40
    const Text& address() const { return *pAddress; }
    const Text& region() const { return *pRegion; }
};
struct Box { int n; __forceinline int operator++() { int t = n + 1; n = t; return t; } };
struct ServerIterator
{
    PingServer* const* pp;
    ServerIterator(PingServer* const* p) : pp(p) {}
    const PingServer& operator*() const { return **pp; }
    ServerIterator& operator++() { ++pp; return *this; }
    bool operator!=(const ServerIterator& t) const { return pp != t.pp; }
};
struct ServerList
{
    PingServer** ppElements; int nCurrent; int nAllocated;
    ServerIterator begin() const { return ServerIterator(ppElements); }
    ServerIterator end() const { return ServerIterator(ppElements + nCurrent); }
};
struct Message_141350DF0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual void Clear();
    char a08[0x38 - 0x08];
    union { struct { PingServer** ppServers; int nServers; int n44; };
     ServerList tList; };
    char a48[0x68 - 0x48];
    const ServerList& servers() const { return tList; }

    void MergeFrom(const Message_141350DF0& from);   // 0x0000000141350DF0
    void CopyFrom(const Message_141350DF0& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }
};
struct ILock
{
    virtual void Slot0();
    virtual void Lock(int n);
    virtual void Unlock();
};
struct Guard
{
    ILock* const pLock;
    Guard(ILock* const& p) : pLock(p) { pLock->Lock(0); }

    ~Guard() { pLock->Unlock(); }
};
struct sub_0000000141373680_Target;
bool sub_00000001412E6480(sub_0000000141373680_Target* pTarget, int nAnswer, const char* szAddress, const char* szRegion, unsigned long long nNow);   // 0x00000001412E6480
struct Error
{
    int nCode;
    int nDetail;

    bool Ok() const { return nCode == 0 && nDetail == 0; }
};
struct sub_0000000141373680_Target
{
    char unk0x00[8];
    ILock* pLock;                           // 0x08
    char unk0x10[0xE4 - 0x10];
    int nAnswers;                           // 0xE4
    int nServersFrom;                       // 0xE8  the answer the list is from
    int nFailures;                          // 0xEC
    char unk0xF0[8];
    Message_141350DF0 tServers;             // 0xF8
    char unk0x160[0x1A0 - 0x160];
    unsigned long long nLast;               // 0x1A0 nanoseconds
    char unk0x1A8[0x1D0 - 0x1A8];
    unsigned long long nTimer;              // 0x1D0
    __forceinline void OnList(const int nAnswer, const Message_141350DF0& tAnswer);
    bool PingV(int n, const char* a, const char* b, unsigned long long t) { return sub_00000001412E6480(this, n, a, b, t); }
};
bool sub_00000001412E6480(sub_0000000141373680_Target* pTarget, int nAnswer, const char* szAddress, const char* szRegion, unsigned long long nNow);   // 0x00000001412E6480
void sub_00000001412E5DA0(void* pTarget);   // 0x00000001412E5DA0
void sub_00000001412E57D0(sub_0000000141373680_Target* pTarget, int nValue);   // 0x00000001412E57D0
struct OnServers
{
    void* p00;                              // 0x00
    sub_0000000141373680_Target* pTarget;   // 0x08

    void sub_00000001412E85C0(const Error& tError, const Message_141350DF0& tAnswer);
};

void sub_0000000141373680_Target::OnList(const int nAnswer, const Message_141350DF0& tAnswer)
{
    Guard tGuard(pLock);
    tServers.CopyFrom(tAnswer);
    nServersFrom = nAnswer;
    const Time tNow = { GetSystemTimeNanoseconds() };
    bool bNew = false;
    for (const PingServer& r : tServers.servers())
    {
        if (PingV(nAnswer, r.address().c_str(), r.region().c_str(), tNow))
            bNew = true;
    }
    nTimer = 0;
    nLast = tNow;
    if (bNew)
        sub_00000001412E5DA0(this);
}
__forceinline void Failed(sub_0000000141373680_Target* p)
{
    ++p->nFailures;
    p->nTimer = 0;
    sub_00000001412E57D0(p, 500);
}
// The list of servers to ping came: keeps it, notes each server and starts to ping. After a failure it asks again in half a second.
// 0x00000001412E85C0
void OnServers::sub_00000001412E85C0(const Error& tError, const Message_141350DF0& tAnswer)
{
    const OnServers& t = *this;
    const Error tCopy = tError;
    if (tCopy.Ok())
        t.pTarget->OnList(++t.pTarget->nAnswers, tAnswer);
    else
        Failed(t.pTarget);
}
