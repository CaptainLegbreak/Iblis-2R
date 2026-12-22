// 0x000000014007F750  pause: tell every listener, then (once) record the reason and schedule the resume time
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct Listener_14007F750
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void OnPause();
};

struct Manager_C84210
{
    char pad0[0x3D78];
    Listener_14007F750* aListeners[0x2B];   // 0x3D78
    _RTL_SRWLOCK tLock;                     // 0x3ED0
};

struct Service_14007F750
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Run();
};

void sub_0000000140C04A40();                    // 0x0000000140C04A40
Manager_C84210* sub_0000000140C84210();         // 0x0000000140C84210
bool sub_000000014007F6D0();                    // 0x000000014007F6D0
bool sub_00000001400A1550(bool bA, bool bB);    // 0x00000001400A1550
extern unsigned long long g_0000000141EC1640;   // 0x0000000141EC1640
extern int g_0000000141EC166C;                  // 0x0000000141EC166C
extern char g_0000000141A24A90;                 // 0x0000000141A24A90
extern unsigned char g_0000000141D6826D;        // 0x0000000141D6826D
extern int g_0000000141D68288;                  // 0x0000000141D68288
extern int g_0000000141D68298;                  // 0x0000000141D68298
extern int g_00000001419D40E4;                  // 0x00000001419D40E4

// 0x000000014007F750
void sub_000000014007F750(int nEvent)
{
    sub_0000000140C04A40();
    Manager_C84210* pManager = sub_0000000140C84210();
    AcquireSRWLockExclusive(&pManager->tLock);
    for (int i = 0; i < 0x2B; ++i)
        pManager->aListeners[i]->OnPause();
    ReleaseSRWLockExclusive(&pManager->tLock);

    if (g_0000000141EC1640 == 0 && !sub_000000014007F6D0())
    {
        g_0000000141EC166C = nEvent >= 0x21 ? 10 : nEvent;
        sub_00000001400A1550(true, false);
        g_0000000141EC1640 = TIME_GetNanoseconds() + 2500000000ull;
        reinterpret_cast<Service_14007F750*>(&g_0000000141A24A90)->Run();
        g_0000000141D6826D = 1;
        g_0000000141D68288 = 0;
        g_0000000141D68298 = 0;
        g_00000001419D40E4 = 0;
    }
}
