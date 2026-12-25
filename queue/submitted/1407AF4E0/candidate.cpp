struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) int __stdcall setsockopt(unsigned long long s, int nLevel, int nOption, const char* pValue, int nLength);

struct Lock_1407AF4E0
{
    CRITICAL_SECTION tSection;              // 0x00

    __forceinline void Enter() { EnterCriticalSection(&tSection); }
    __forceinline void Leave() { LeaveCriticalSection(&tSection); }
};

struct ScopedLock_1407AF4E0
{
    Lock_1407AF4E0* pLock;

    __forceinline ScopedLock_1407AF4E0(Lock_1407AF4E0& tLock) : pLock(&tLock) { tLock.Enter(); }
    __forceinline ~ScopedLock_1407AF4E0() { pLock->Leave(); }
};

struct Connection_1407AF4E0
{
    unsigned char pad00[0x18];              // 0x00
    long long hSocket;                      // 0x18
    unsigned char pad20[0x228];             // 0x20
    Lock_1407AF4E0 tLock;                   // 0x248
};

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param1_1407AF4E0 { bool value; };
// Turns the socket's no-delay option on, under the connection's lock.
// 0x00000001407AF4E0
void sub_00000001407AF4E0(Connection_1407AF4E0* pConnection, Param1_1407AF4E0 bOn_p)
{
    Param1_1407AF4E0 bOn_c = bOn_p;
    ScopedLock_1407AF4E0 tGuard(pConnection->tLock);
    if (pConnection->hSocket >= 0)
    {
        int nValue = 1;
        setsockopt(pConnection->hSocket, 6, 1, reinterpret_cast<const char*>(&nValue), sizeof(nValue));
    }
}

