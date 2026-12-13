struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) int __stdcall setsockopt(unsigned long long s, int nLevel, int nOption, const char* pValue, int nLength);

struct Connection_140820600
{
    unsigned char pad00[0x18];              // 0x00
    long long hSocket;                      // 0x18
    unsigned char pad20[0x228];             // 0x20
    CRITICAL_SECTION tLock;                 // 0x248
};

// 0x0000000140820600
void sub_0000000140820600(Connection_140820600* pConnection, bool bNoDelay)
{
    EnterCriticalSection(&pConnection->tLock);
    if (pConnection->hSocket >= 0)
    {
        int nValue = bNoDelay;
        setsockopt(pConnection->hSocket, 6, 1, reinterpret_cast<const char*>(&nValue), sizeof(nValue));
    }
    LeaveCriticalSection(&pConnection->tLock);
}
