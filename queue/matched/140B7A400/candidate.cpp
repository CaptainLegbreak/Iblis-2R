struct curltime_140B7A400
{
    long long tv_sec;                       // 0x00
    int tv_usec;                            // 0x08
};

struct Curl_tree_140B7A400
{
    char aUnknown00[0x20];
    curltime_140B7A400 key;                 // 0x20
};

struct Curl_multi_140B7A400;
typedef int (*TimerFn_140B7A400)(Curl_multi_140B7A400* pMulti, long nTimeoutMs, void* pUser);

struct Curl_multi_140B7A400
{
    char aUnknown000[0xB0];
    Curl_tree_140B7A400* pTimeTree;         // 0xB0
    char aUnknownB8[0x150 - 0xB8];
    TimerFn_140B7A400 pfnTimer;             // 0x150
    void* pTimerUser;                       // 0x158
    curltime_140B7A400 tTimerLastCall;      // 0x160
};

int sub_0000000140B7A270(Curl_multi_140B7A400* pMulti, long* pTimeoutMs);   // 0x0000000140B7A270
extern const curltime_140B7A400 g_00000001416A7D58 = { 0, 0 };   // 0x00000001416A7D58

inline int CompareTimes(const curltime_140B7A400& a, const curltime_140B7A400& b)
{
    return a.tv_sec < b.tv_sec ? -1 : a.tv_sec > b.tv_sec ? 1 : a.tv_usec < b.tv_usec ? -1 : a.tv_usec > b.tv_usec ? 1 : 0;
}

// Tells the application's timer callback about the next timeout, but only when it changed since the last call;
// -1 when there is none.
// 0x0000000140B7A400
void sub_0000000140B7A400(Curl_multi_140B7A400* pMulti)
{
    if (!pMulti->pfnTimer)
        return;
    long nTimeoutMs;
    {
        long nValue;
        if (sub_0000000140B7A270(pMulti, &nValue))
            return;
        nTimeoutMs = nValue;
    }
    if (nTimeoutMs < 0)
    {
        if (CompareTimes(g_00000001416A7D58, pMulti->tTimerLastCall))
        {
            pMulti->tTimerLastCall = g_00000001416A7D58;
            pMulti->pfnTimer(pMulti, -1, pMulti->pTimerUser);
        }
        return;
    }
    if (CompareTimes(pMulti->pTimeTree->key, pMulti->tTimerLastCall) == 0)
        return;
    pMulti->tTimerLastCall = pMulti->pTimeTree->key;
    pMulti->pfnTimer(pMulti, nTimeoutMs, pMulti->pTimerUser);
}
