// iblis: std:c++17
struct Answers_1412E5000;
struct Loop_1412E5000
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Start(Answers_1412E5000* pAnswers);
    virtual void Slot3();
    virtual bool IsReady();
};
struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;             // 0x00
    unsigned int dwHighDateTime;            // 0x04
};
typedef void (*GetSystemTimeFn_1412E5000)(D2FileTimeStrc* pTime);
extern GetSystemTimeFn_1412E5000 g_0000000141C2D868;   // 0x0000000141C2D868
// A time in nanoseconds.
struct Time_1412E5000
{
    long long n;                            // 0x00
};
inline Time_1412E5000 Now_1412E5000()
{
    D2FileTimeStrc tFile;
    g_0000000141C2D868(&tFile);
    union { D2FileTimeStrc t; unsigned long long n; } tValue;
    tValue.t.dwHighDateTime = tFile.dwHighDateTime;
    tValue.t.dwLowDateTime = tFile.dwLowDateTime;
    const unsigned long long nTicks = tValue.n - 116444736000000000ull;
    return Time_1412E5000{static_cast<long long>(nTicks * 100)};
}
inline Time_1412E5000 operator-(const Time_1412E5000& a, const Time_1412E5000& b) { return Time_1412E5000{a.n - b.n}; }
inline Time_1412E5000 Ms_1412E5000(int n) { return Time_1412E5000{n * 1000000ll}; }
struct Map_1412E5000
{
    unsigned long long nBuckets;            // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Map_1412E5000() : nBuckets(8)
    {
        nCount = 0;
        ppBuckets = nullptr;
        fMaxLoad = 1.0f;
    }
};
struct Vector_1412E5000
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Vector_1412E5000() : pData(nullptr), nSize(0), nCapacity(0) {}
};
struct Object_141350690
{
    const void* pVtbl;                      // 0x00
    char a08[0x60];                         // 0x08

    Object_141350690();   // 0x0000000141350690
};
struct Owner_1412E52B0
{
    void SchedulePingKill();   // 0x00000001412E52B0
};
struct sub_0000000141373680_Target;
void sub_00000001412E57D0(sub_0000000141373680_Target* pTarget, int nValue);   // 0x00000001412E57D0
extern void* g_00000001417125B0[];   // 0x00000001417125B0
// iblis: differs the same object, under the type this unit uses
extern void* g_0000000141712638[];   // 0x0000000141712638
extern void* g_0000000141712518[];   // 0x0000000141712518
extern void* g_00000001417125A0[];   // 0x00000001417125A0

struct Settings_1412E5000
{
    int nPullAfter;                         // 0x00
    int nPulls;                             // 0x04
    int nPingAfter;                         // 0x08
    int nKillAfter;                         // 0x0C
    unsigned long long nTries;              // 0x10

    Settings_1412E5000() : nPullAfter(300000), nPulls(5), nPingAfter(4000), nKillAfter(5000), nTries(3) {}
};
struct Requests_1412E5000
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    Vector_1412E5000 tList;                 // 0x10
    Map_1412E5000 tMap;                     // 0x28

    Requests_1412E5000() : pVtbl(g_0000000141712638), p08(nullptr) {}
};
struct Client_1412E5000;
struct Waiting_1412E5000
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    Map_1412E5000 tMap;                             // 0x10

    Waiting_1412E5000() : pVtbl(g_00000001417125A0), p08(nullptr) {}
};
struct Answers_1412E5000
{
    void** pVtbl;                           // 0x00
    Client_1412E5000* pClient;                      // 0x08

    Answers_1412E5000(Client_1412E5000* p) : pVtbl(g_0000000141712518), pClient(p) {}
};
// The client that pings the servers of a region.
struct Client_1412E5000
{
    void** pVtbl;                           // 0x000
    void* p008;                             // 0x008
    Loop_1412E5000* pLoop;                  // 0x010
    void* p018;                             // 0x018
    void* p020;                             // 0x020
    void* p028;                             // 0x028
    void* p030;                             // 0x030
    void* p038;                             // 0x038
    Requests_1412E5000 tRequests;           // 0x040
    Answers_1412E5000 tAnswers;             // 0x088
    Waiting_1412E5000 tWaiting;             // 0x098
    bool b0C8 = false;                      // 0x0C8
    Settings_1412E5000 tSettings;           // 0x0D0
    void* p0E0;                             // 0x0E8
    int n0E8;                               // 0x0F0
    Object_141350690 tIps;                  // 0x0F8
    Map_1412E5000 tMap158;                  // 0x160
    Map_1412E5000 tMap178;                  // 0x180
    Time_1412E5000 tLastPull;               // 0x1A0
    Map_1412E5000 tMap1A0;                  // 0x1A8
    void* p1C0;                             // 0x1C8
    void* p1C8;                             // 0x1D0
    Vector_1412E5000 tList1D0;              // 0x1D8

    Client_1412E5000(void* pThe008, Loop_1412E5000* pTheLoop, void* pThe018, void* pThe020, void* pThe028, void* pThe030, void* pThe038);
};

// 0x00000001412E5000
Client_1412E5000::Client_1412E5000(void* pThe008, Loop_1412E5000* pTheLoop, void* pThe018, void* pThe020, void* pThe028, void* pThe030, void* pThe038)
    : pVtbl(g_00000001417125B0), p008(pThe008), pLoop(pTheLoop), p018(pThe018), p020(pThe020), p028(pThe028), p030(pThe030), p038(pThe038)
    , tAnswers(this), p0E0(nullptr), n0E8(0), tLastPull(Now_1412E5000() - Ms_1412E5000(tSettings.nPullAfter)), p1C8(nullptr)
{
    pLoop->Start(&tAnswers);
    if (pLoop->IsReady())
        sub_00000001412E57D0(reinterpret_cast<sub_0000000141373680_Target*>(this), 1);
    reinterpret_cast<Owner_1412E52B0*>(this)->SchedulePingKill();
}
