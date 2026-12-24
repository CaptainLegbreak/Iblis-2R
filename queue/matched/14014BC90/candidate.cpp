// Schedules the next refresh: 100 ms from now when the last one is over a second old, otherwise a back-off of
// 500 ms per step (30 steps plus the retry count, capped at 10); then clears the pending state and, unless a
// session is active, drops the cached buffer.
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct Pending_14014BC90
{
    bool bPending;              // 0x00
    char pad01[0x3];
    unsigned int n04;           // 0x04
    unsigned int n08;           // 0x08
};

extern bool g_0000000141DEBBF0;   // 0x0000000141DEBBF0
extern unsigned int g_0000000141DEBBFC;   // 0x0000000141DEBBFC
extern unsigned int g_0000000141DEBC00;   // 0x0000000141DEBC00
extern unsigned int g_0000000141DEBD1C;   // 0x0000000141DEBD1C
extern int g_0000000141DEBD7C;   // 0x0000000141DEBD7C
extern int g_0000000141C7909C;   // 0x0000000141C7909C

void sub_000000014014BC30();   // 0x000000014014BC30

// 0x000000014014BC90
void sub_000000014014BC90()
{
    unsigned int nNowLocal = GetTickCount();
    unsigned int& nNow = nNowLocal;
    unsigned int nNext;
    if (nNow - g_0000000141DEBBFC > 1000)
    {
        nNext = nNow + 100;
    }
    else
    {
        unsigned int nRetries = g_0000000141DEBC00 < 10 ? g_0000000141DEBC00 : 10;
        nNext = nNow + (nRetries + 30) * 500;
    }
    g_0000000141DEBD1C = nNext;
    g_0000000141DEBD7C = 0;
    (*(Pending_14014BC90*)&g_0000000141DEBBF0).bPending = false;
    (*(Pending_14014BC90*)&g_0000000141DEBBF0).n04 = 0;
    (*(Pending_14014BC90*)&g_0000000141DEBBF0).n08 = 0;
    if (!g_0000000141C7909C)
        sub_000000014014BC30();
}
