// iblis: std:c++17
struct Answers_141373CB0;
struct Loop_141373CB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Start(Answers_141373CB0* pAnswers);
    virtual void Slot3();
    virtual bool IsReady();
};
struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;             // 0x00
    unsigned int dwHighDateTime;            // 0x04
};
typedef void (*GetSystemTimeFn_141373CB0)(D2FileTimeStrc* pTime);
extern GetSystemTimeFn_141373CB0 g_0000000141D1CA40;   // 0x0000000141D1CA40
// A time in nanoseconds.
struct Time_141373CB0
{
    long long n;                            // 0x00
};
inline Time_141373CB0 Now_141373CB0()
{
    D2FileTimeStrc tFile;
    g_0000000141D1CA40(&tFile);
    union { D2FileTimeStrc t; unsigned long long n; } tValue;
    tValue.t.dwHighDateTime = tFile.dwHighDateTime;
    tValue.t.dwLowDateTime = tFile.dwLowDateTime;
    const unsigned long long nTicks = tValue.n - 116444736000000000ull;
    return Time_141373CB0{static_cast<long long>(nTicks * 100)};
}
inline Time_141373CB0 operator-(const Time_141373CB0& a, const Time_141373CB0& b) { return Time_141373CB0{a.n - b.n}; }
inline Time_141373CB0 Ms_141373CB0(int n) { return Time_141373CB0{n * 1000000ll}; }
struct Map_141373CB0
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Map_141373CB0() : nBuckets(8)
    {
        nCount = 0;
        ppBuckets = nullptr;
        fMaxLoad = 1.0f;
    }
};
struct Vector_141373CB0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Vector_141373CB0() : pData(nullptr), nSize(0), nCapacity(0) {}
};
struct Object_1413DF010
{
    const void* pVtbl;                      // 0x00
    char a08[0x60];                         // 0x08

    Object_1413DF010();   // 0x00000001413DF010
};
struct Owner_141373F60
{
    void SchedulePingKill();   // 0x0000000141373F60
};
struct sub_0000000141373680_Target;
void sub_0000000141374480(sub_0000000141373680_Target* pTarget, int nValue);   // 0x0000000141374480
extern void* g_00000001417FF730[];   // 0x00000001417FF730
extern void* g_00000001417FF708[];   // 0x00000001417FF708
extern void* g_00000001417FF840[];   // 0x00000001417FF840
extern void* g_00000001417FF6F8[];   // 0x00000001417FF6F8

struct Settings_141373CB0
{
    int nPullAfter;                         // 0x00
    int nPulls;                             // 0x04
    int nPingAfter;                         // 0x08
    int nKillAfter;                         // 0x0C
    unsigned long long nTries;              // 0x10

    Settings_141373CB0() : nPullAfter(300000), nPulls(5), nPingAfter(4000), nKillAfter(5000), nTries(3) {}
};
struct Requests_141373CB0
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    Vector_141373CB0 tList;                 // 0x10
    Map_141373CB0 tMap;                     // 0x28

    Requests_141373CB0() : pVtbl(g_00000001417FF708), p08(nullptr) {}
};
struct Client_141373CB0;
struct Waiting_141373CB0
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    Map_141373CB0 tMap;                             // 0x10

    Waiting_141373CB0() : pVtbl(g_00000001417FF6F8), p08(nullptr) {}
};
struct Answers_141373CB0
{
    void** pVtbl;                           // 0x00
    Client_141373CB0* pClient;                      // 0x08

    Answers_141373CB0(Client_141373CB0* p) : pVtbl(g_00000001417FF840), pClient(p) {}
};
// The client that pings the servers of a region.
struct Client_141373CB0
{
    void** pVtbl;                           // 0x000
    void* p008;                             // 0x008
    Loop_141373CB0* pLoop;                  // 0x010
    void* p018;                             // 0x018
    void* p020;                             // 0x020
    void* p028;                             // 0x028
    void* p030;                             // 0x030
    void* p038;                             // 0x038
    Requests_141373CB0 tRequests;           // 0x040
    Answers_141373CB0 tAnswers;             // 0x088
    Waiting_141373CB0 tWaiting;             // 0x098
    Settings_141373CB0 tSettings;           // 0x0C8
    void* p0E0;                             // 0x0E0
    int n0E8;                               // 0x0E8
    Object_1413DF010 tIps;                  // 0x0F0
    Map_141373CB0 tMap158;                  // 0x158
    Map_141373CB0 tMap178;                  // 0x178
    Time_141373CB0 tLastPull;               // 0x198
    Map_141373CB0 tMap1A0;                  // 0x1A0
    void* p1C0;                             // 0x1C0
    void* p1C8;                             // 0x1C8
    Vector_141373CB0 tList1D0;              // 0x1D0

    Client_141373CB0(void* pThe008, Loop_141373CB0* pTheLoop, void* pThe018, void* pThe020, void* pThe028, void* pThe030, void* pThe038);
};

// 0x0000000141373CB0
Client_141373CB0::Client_141373CB0(void* pThe008, Loop_141373CB0* pTheLoop, void* pThe018, void* pThe020, void* pThe028, void* pThe030, void* pThe038)
    : pVtbl(g_00000001417FF730), p008(pThe008), pLoop(pTheLoop), p018(pThe018), p020(pThe020), p028(pThe028), p030(pThe030), p038(pThe038)
    , tAnswers(this), p0E0(nullptr), n0E8(0), tLastPull(Now_141373CB0() - Ms_141373CB0(tSettings.nPullAfter)), p1C8(nullptr)
{
    pLoop->Start(&tAnswers);
    if (pLoop->IsReady())
        sub_0000000141374480(reinterpret_cast<sub_0000000141373680_Target*>(this), 1);
    reinterpret_cast<Owner_141373F60*>(this)->SchedulePingKill();
}
