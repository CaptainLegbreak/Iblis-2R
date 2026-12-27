// iblis: std:c++17
#include <cstring>
#include <new>
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int QueryPerformanceCounter(_LARGE_INTEGER* pCount);
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1412BE3B0
{
    virtual void Destroy(int nFlags);
};
extern void* g_000000014170C878[];   // 0x000000014170C878
struct Client_1412BE3B0;
struct Connected_1412BE3B0
{
    Client_1412BE3B0* pClient;               // 0x00
    long long nTime;                        // 0x08
};
struct Callback_1412BE3B0
{
    Tagged14005F1C0 tTagged;                // 0x00
    void* aStorage[4];                      // 0x08

    Callback_1412BE3B0(const Connected_1412BE3B0& t)
    {
        new (aStorage) Connected_1412BE3B0(t);
        tTagged.nValue = reinterpret_cast<unsigned long long>(g_000000014170C878);
    }
    ~Callback_1412BE3B0()
    {
        Target_1412BE3B0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
    Target_1412BE3B0* Get()
    {
        return (*(const unsigned char*)&tTagged.nValue & 1) ? (Target_1412BE3B0*)(tTagged.nValue & ~1ull) : (Target_1412BE3B0*)this;
    }
};
struct Executor_1412BE3B0
{
    virtual void Slot0();
    virtual void* Post(const String_1400357E0& tName, const Callback_1412BE3B0& tCallback);
};
struct Connection_1407AF4E0;
void sub_00000001407AF4E0(void* pConnection);   // 0x00000001407AF4E0
struct Handles_1412BE3B0;
struct Client_1412BE3B0
{
    char pad000[8];
    void* pConnection;                      // 0x008
    char pad010[8];
    Executor_1412BE3B0* pExecutor;           // 0x018
    char pad020[0x10];
    char aHandles[0x2B0 - 0x30];            // 0x030
    bool bWaiting;                          // 0x2B0
    bool bConnected;                        // 0x2B1
    _RTL_SRWLOCK tLock;                     // 0x2B8

    void OnConnected(void* pSocket);
};
void sub_00000001412BFAC0(Handles_1412BE3B0* pHandles, void* const* ppHandle);   // 0x00000001412BFAC0

inline Connected_1412BE3B0 Before(Client_1412BE3B0* pThis, void* pSocket)
{
    _LARGE_INTEGER tNow;
    QueryPerformanceCounter(&tNow);
    if (pSocket)
        sub_00000001407AF4E0(pThis->pConnection);
    if (pThis->bWaiting)
    {
        AcquireSRWLockExclusive(&pThis->tLock);
        pThis->bConnected = true;
        ReleaseSRWLockExclusive(&pThis->tLock);
    }
    return Connected_1412BE3B0{ pThis, tNow.QuadPart };
}
inline long long Time(Client_1412BE3B0* pThis, void* pSocket)
{
    _LARGE_INTEGER tNow;
    QueryPerformanceCounter(&tNow);
    if (pSocket)
        sub_00000001407AF4E0(pThis->pConnection);
    if (pThis->bWaiting)
    {
        AcquireSRWLockExclusive(&pThis->tLock);
        pThis->bConnected = true;
        ReleaseSRWLockExclusive(&pThis->tLock);
    }
    return tNow.QuadPart;
}
inline void Keep(Client_1412BE3B0* pThis, void* pHandle) { sub_00000001412BFAC0(reinterpret_cast<Handles_1412BE3B0*>(pThis->aHandles), &pHandle); }
// The socket is open: notes the time and has the client's own thread go on from there.
// 0x00000001412BE3B0
void sub_00000001412BE3B0(Client_1412BE3B0* pThis, void* pSocket)
{
    const long long nTime = Time(pThis, pSocket);
    void* pHandle = pThis->pExecutor->Post(String_1400357E0("TcpClientImpl::bsSocketConnected", 32), Callback_1412BE3B0(Connected_1412BE3B0{ pThis, nTime }));
    sub_00000001412BFAC0(reinterpret_cast<Handles_1412BE3B0*>(pThis->aHandles), &pHandle);
}
