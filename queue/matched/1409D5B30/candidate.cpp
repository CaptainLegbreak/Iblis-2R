// Presents a frame: when the system queues work, posts a type-1 command for it and returns the last result;
// otherwise, under the system lock, runs the system's pending work, then presents through the instance, keeps the
// result and, on failure, tells the listener.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct ErrorInfo_1409A68F0
{
    unsigned char nCode;
    unsigned char nCategory;
    long hResult;
};
struct PresentInfo_1409A68F0;
struct Instance_1409A68F0
{
    ErrorInfo_1409A68F0 Present(PresentInfo_1409A68F0* pInfo);   // 0x00000001409A68F0
};

struct Command_1409D5B30
{
    void* pFrame;                           // 0x00
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
    unsigned long long n20;                 // 0x20
    unsigned long long n28;                 // 0x28
    unsigned long long n30;                 // 0x30
    unsigned long long n38;                 // 0x38
    unsigned long long n40;                 // 0x40
    unsigned long long n48;                 // 0x48
    unsigned long long n50;                 // 0x50
};

struct Renderer_1409D5B30
{
    char unk0x00[0x28];
    Instance_1409A68F0* pInstance;          // 0x28
};

struct System_1409D5B30
{
    char unk0x000[0x20];
    Renderer_1409D5B30* pRenderer;          // 0x20
    char unk0x028[0x8];
    _RTL_SRWLOCK tLock;                     // 0x30
    char unk0x038[0x4D8 - 0x38];
    bool bQueued;                           // 0x4D8
};

struct Owner_1409D11F0;
void sub_00000001409D11F0(Owner_1409D11F0* pThis);   // 0x00000001409D11F0
struct Queue_1409D3A10;
struct Payload_1409D3A10;
void sub_00000001409D3A10(Queue_1409D3A10* pQueue, unsigned char nType, int nValue, void* pContext, const Payload_1409D3A10& tPayload);   // 0x00000001409D3A10

struct Listener_1409D5B30
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void OnPresentFailed();         // 0x40
};

struct Frame_1409D5B30
{
    char unk0x00[0x08];
    char tPresentInfo[1];                   // 0x08
};

struct Client_1409D5B30
{
    char unk0x00[0x40];
    System_1409D5B30* pSystem;              // 0x40
    Listener_1409D5B30* pListener;          // 0x48
    char unk0x50[0xD0 - 0x50];
    ErrorInfo_1409A68F0 tLastResult;        // 0xD0

    ErrorInfo_1409A68F0 Present(Frame_1409D5B30* pFrame);
};

// 0x00000001409D5B30
ErrorInfo_1409A68F0 Client_1409D5B30::Present(Frame_1409D5B30* pFrame)
{
    System_1409D5B30* pSystem = this->pSystem;
    if (pSystem->bQueued)
    {
        ErrorInfo_1409A68F0 tResult = tLastResult;
        Command_1409D5B30 tCommand = { pFrame };
        sub_00000001409D3A10(reinterpret_cast<Queue_1409D3A10*>(pSystem), 1, 0, this, reinterpret_cast<const Payload_1409D3A10&>(tCommand));
        return tResult;
    }
    AcquireSRWLockExclusive(&pSystem->tLock);
    sub_00000001409D11F0(reinterpret_cast<Owner_1409D11F0*>(this->pSystem));
    ReleaseSRWLockExclusive(&pSystem->tLock);
    tLastResult = this->pSystem->pRenderer->pInstance->Present(reinterpret_cast<PresentInfo_1409A68F0*>(pFrame->tPresentInfo));
    if (!tLastResult.nCode)
        pListener->OnPresentFailed();
    return tLastResult;
}
