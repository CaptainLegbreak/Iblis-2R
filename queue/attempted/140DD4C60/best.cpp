// Under the owner's lock (when it has one), hands the pending object to a handler and forgets it once handled.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct sub_0000000140DD4C60_Owner
{
    char pad0x000[0xC10];
    CRITICAL_SECTION* pLock;                // 0xC10
};

struct sub_0000000140DD4C60_Screen
{
    char pad0x000[0x28];
    sub_0000000140DD4C60_Owner* pOwner;     // 0x28
    char pad0x030[0x1A0];
    void* pPending;                         // 0x1D0

    int Flush();
};

// Holds a critical section for its scope when there is one.
struct sub_0000000140DD4C60_Guard
{
    CRITICAL_SECTION* pLock;
    explicit sub_0000000140DD4C60_Guard(sub_0000000140DD4C60_Owner* pOwner) : pLock(pOwner->pLock)
    {
        if (pLock)
            EnterCriticalSection(pLock);
    }
    ~sub_0000000140DD4C60_Guard()
    {
        if (pLock)
            LeaveCriticalSection(pLock);
    }
};

struct sub_0000000140DD4C60_Screen;
int sub_0000000140D9E440(sub_0000000140DD4C60_Screen* pScreen, void* pPending);   // 0x0000000140D9E440

// 0x0000000140DD4C60
int sub_0000000140DD4C60_Screen::Flush()
{
    if (!pPending)
        return 0;
    {
        sub_0000000140DD4C60_Guard tGuard(pOwner);
        if (!sub_0000000140D9E440(this, pPending))
            pPending = nullptr;
    }
    return 0;
}
