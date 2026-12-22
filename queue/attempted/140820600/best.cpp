struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) int __stdcall setsockopt(unsigned long long s, int nLevel, int nOption, const char* pValue, int nLength);

struct Lock_140820600
{
    CRITICAL_SECTION tSection;              // 0x00

    __forceinline void Enter() { EnterCriticalSection(&tSection); }
    __forceinline void Leave() { LeaveCriticalSection(&tSection); }
};

struct ScopedLock_140820600
{
    Lock_140820600* pLock;

    __forceinline ScopedLock_140820600(Lock_140820600& tLock) : pLock(&tLock) { tLock.Enter(); }
    __forceinline ~ScopedLock_140820600() { pLock->Leave(); }
};

struct Connection_140820600
{
    unsigned char pad00[0x18];              // 0x00
    long long hSocket;                      // 0x18
    unsigned char pad20[0x228];             // 0x20
    Lock_140820600 tLock;                   // 0x248
};

// Turns the socket's no-delay option on, under the connection's lock.
// 0x0000000140820600
void sub_0000000140820600(Connection_140820600* pConnection, bool bOn)
{
    ScopedLock_140820600 tGuard(pConnection->tLock);
    if (pConnection->hSocket >= 0)
    {
        int nValue = 1;
        setsockopt(pConnection->hSocket, 6, 1, reinterpret_cast<const char*>(&nValue), sizeof(nValue));
    }
}

