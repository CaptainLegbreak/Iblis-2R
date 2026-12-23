// Schedules the next refresh: 100 ms from now when the last one is over a second old, otherwise a back-off of
// 500 ms per step (30 steps plus the retry count, capped at 10); then clears the pending state and, unless a
// session is active, drops the cached buffer.
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct Pending_14017DE20
{
    bool bPending;              // 0x00
    char pad01[0x3];
    unsigned int n04;           // 0x04
    unsigned int n08;           // 0x08
};

extern bool g_0000000141EDAE50;   // 0x0000000141EDAE50
extern unsigned int g_0000000141EDAE5C;   // 0x0000000141EDAE5C
extern unsigned int g_0000000141EDAE60;   // 0x0000000141EDAE60
extern unsigned int g_0000000141EDAF8C;   // 0x0000000141EDAF8C
extern int g_0000000141EDAFEC;   // 0x0000000141EDAFEC
extern int g_0000000141D68240;   // 0x0000000141D68240

void sub_000000014017DDC0();   // 0x000000014017DDC0

// 0x000000014017DE20
void sub_000000014017DE20()
{
    unsigned int nNowLocal = GetTickCount();
    unsigned int& nNow = nNowLocal;
    unsigned int nNext;
    if (nNow - g_0000000141EDAE5C > 1000)
    {
        nNext = nNow + 100;
    }
    else
    {
        unsigned int nRetries = g_0000000141EDAE60 < 10 ? g_0000000141EDAE60 : 10;
        nNext = nNow + (nRetries + 30) * 500;
    }
    g_0000000141EDAF8C = nNext;
    g_0000000141EDAFEC = 0;
    (*(Pending_14017DE20*)&g_0000000141EDAE50).bPending = false;
    (*(Pending_14017DE20*)&g_0000000141EDAE50).n04 = 0;
    (*(Pending_14017DE20*)&g_0000000141EDAE50).n08 = 0;
    if (!g_0000000141D68240)
        sub_000000014017DDC0();
}
