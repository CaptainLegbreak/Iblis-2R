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
};

void sub_0000000141162AA0(SharedPtr_00000001411702B0* pResult);   // 0x0000000141162AA0
extern "C" __declspec(dllimport) int __stdcall ioctlsocket(unsigned long long s, long cmd, unsigned long* argp);
extern "C" __declspec(dllimport) int __stdcall closesocket(unsigned long long s);

// A connection with its socket.
class Connection_141170150
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnClose();

    char pad08[8];
    unsigned long long hSocket;                     // 0x10
    char pad18[8];
    int nError;                                     // 0x20
    int nState;                                     // 0x24, 2: closing, 3: closed

    __forceinline int Close()
    {
        if (nState != 3)
        {
            nState = 2;
            OnClose();
            unsigned long long hOld = hSocket;
            if (hOld != ~0ull)
            {
                unsigned long nNonBlocking = 0;
                ioctlsocket(hOld, 0x8004667E, &nNonBlocking);
                closesocket(hOld);
            }
            nError = 0;
            nState = 3;
        }
        return 0;
    }
};

// Drops one use of the shared object, destroying it (and its count block) on the last ones.
inline void Release_141170150(SharedPtr_00000001411702B0& tShared)
{
    if (tShared.pRefCount && _InterlockedExchangeAdd(&tShared.pRefCount->nUses, -1) == 1)
    {
        RefCount_00000001411702B0* pRefCount = tShared.pRefCount;
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            tShared.pRefCount->DeleteThis();
    }
}

// Closes the shared connection; 0x3F4 when there is none.
// 0x0000000141170150
int sub_0000000141170150(void* pUnused1, void* pUnused2)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [&]() -> int
    {
    SharedPtr_00000001411702B0 tShared;
    sub_0000000141162AA0(&tShared);
    if (tShared.pObject)
    {
        int nResult = ((Connection_141170150*)tShared.pObject)->Close();
        Release_141170150(tShared);
        return nResult;
    }
    Release_141170150(tShared);
    return 0x3F4;
    }();
}
