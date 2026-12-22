// Presents a frame: when the system queues work, posts a type-1 command for it and returns the last result;
// otherwise, under the system lock, runs the system's pending work, then presents through the instance, keeps the
// result and, on failure, tells the listener.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct ErrorInfo_140A19500
{
    unsigned char nCode;
    unsigned char nCategory;
    long hResult;
};
struct PresentInfo_140A19500;
struct Instance_140A19500
{
    ErrorInfo_140A19500 Present(PresentInfo_140A19500* pInfo);   // 0x0000000140A19500
};

struct Command_140A48820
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

struct Renderer_140A48820
{
    char unk0x00[0x28];
    Instance_140A19500* pInstance;          // 0x28
};

struct System_140A48820
{
    char unk0x000[0x20];
    Renderer_140A48820* pRenderer;          // 0x20
    char unk0x028[0x8];
    _RTL_SRWLOCK tLock;                     // 0x30
    char unk0x038[0x4D8 - 0x38];
    bool bQueued;                           // 0x4D8
};

struct EventQueue_140A4DEB0;
void sub_0000000140A43EE0(EventQueue_140A4DEB0* pThis);   // 0x0000000140A43EE0
struct Queue_140A46700;
struct Payload_140A46700;
void sub_0000000140A46700(Queue_140A46700* pQueue, unsigned char nType, int nValue, void* pContext, const Payload_140A46700& tPayload);   // 0x0000000140A46700

struct Listener_140A48820
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void OnPresentFailed();         // 0x40
};

struct Frame_140A48820
{
    char unk0x00[0x08];
    char tPresentInfo[1];                   // 0x08
};

struct Client_140A48820
{
    char unk0x00[0x40];
    System_140A48820* pSystem;              // 0x40
    Listener_140A48820* pListener;          // 0x48
    char unk0x50[0xD0 - 0x50];
    ErrorInfo_140A19500 tLastResult;        // 0xD0

    ErrorInfo_140A19500 Present(Frame_140A48820* pFrame);
};

// 0x0000000140A48820
ErrorInfo_140A19500 Client_140A48820::Present(Frame_140A48820* pFrame)
{
    System_140A48820* pSystem = this->pSystem;
    if (pSystem->bQueued)
    {
        ErrorInfo_140A19500 tResult = tLastResult;
        Command_140A48820 tCommand = { pFrame };
        sub_0000000140A46700(reinterpret_cast<Queue_140A46700*>(pSystem), 1, 0, this, reinterpret_cast<const Payload_140A46700&>(tCommand));
        return tResult;
    }
    AcquireSRWLockExclusive(&pSystem->tLock);
    sub_0000000140A43EE0(reinterpret_cast<EventQueue_140A4DEB0*>(this->pSystem));
    ReleaseSRWLockExclusive(&pSystem->tLock);
    tLastResult = this->pSystem->pRenderer->pInstance->Present(reinterpret_cast<PresentInfo_140A19500*>(pFrame->tPresentInfo));
    if (!tLastResult.nCode)
        pListener->OnPresentFailed();
    return tLastResult;
}
