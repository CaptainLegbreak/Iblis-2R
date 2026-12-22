// Closes the current connection's socket: unless it is already closed, marks it closing, runs its close hook, puts
// the socket back in blocking mode and closes it, then marks it closed. Returns 0, or 0x3F4 with no connection.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001411702B0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_00000001411702B0
{
    void* pObject;                                  // 0x00
    RefCount_00000001411702B0* pRefCount;           // 0x08

    void Release()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_00000001411702B0* pCount = pRefCount;
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

void sub_0000000141162AA0(SharedPtr_00000001411702B0* pResult);   // 0x0000000141162AA0
typedef unsigned long long SOCKET;
extern "C" __declspec(dllimport) int __stdcall ioctlsocket(SOCKET s, long cmd, unsigned long* argp);
extern "C" __declspec(dllimport) int __stdcall closesocket(SOCKET s);

class Connection_141170150
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void OnClose();                         // +0x30

    char pad0x08[0x08];
    SOCKET hSocket;                                 // 0x10
    char pad0x18[0x08];
    int n20;                                        // 0x20
    int nState;                                     // 0x24
};

// 0x0000000141170150
int sub_0000000141170150()
{
    SharedPtr_00000001411702B0 tShared;
    sub_0000000141162AA0(&tShared);
    Connection_141170150* pConnection = (Connection_141170150*)tShared.pObject;
    if (pConnection)
    {
        if (pConnection->nState != 3)
        {
            pConnection->nState = 2;
            pConnection->OnClose();
            SOCKET hSocket = pConnection->hSocket;
            if (hSocket != (SOCKET)-1)
            {
                unsigned long nBlocking = 0;
                ioctlsocket(hSocket, 0x8004667E, &nBlocking);
                closesocket(hSocket);
            }
            pConnection->n20 = 0;
            pConnection->nState = 3;
        }
        tShared.Release();
        return 0;
    }
    tShared.Release();
    return 0x3F4;
}
