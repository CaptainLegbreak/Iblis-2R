// pm_dx12::CmdQueue::Present: under the queue's lock, flushes what was recorded, then either presents the swap chain
// and takes its new back buffer, or (through the present hook) resets the frame's allocator and command list, hands
// them to the hook and moves on to the next frame. A failure becomes an error result.
typedef struct _RTL_SRWLOCK { void* Ptr; } SRWLOCK, *PSRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(PSRWLOCK SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(PSRWLOCK SRWLock);

struct ErrorInfo_0000000140A2C2B0
{
    unsigned char nKind;
    unsigned char nFlag;
    int nValue;
    ErrorInfo_0000000140A2C2B0() : nKind(0), nFlag(0), nValue(0) {}
};

struct PresentInfo_140A19500;
struct Instance_140A19500
{
    ErrorInfo_0000000140A2C2B0 Present(PresentInfo_140A19500* pInfo);   // 0x0000000140A19500
    // iblis: differs the result is the same two bytes and an int that 140A19500 names ErrorInfo_140A19500
};

struct Owner_140A5D8A0
{
    char pad000[0x20];
    Instance_140A19500* pInstance;          // 0x20
};

struct Device_140A5D8A0
{
    char pad000[0x30];
    Owner_140A5D8A0* pOwner;                // 0x30

    ErrorInfo_0000000140A2C2B0 sub_0000000140A222E0(int hResult);   // 0x0000000140A222E0
    // iblis: differs the result is the same two bytes and an int that 140A222E0 names Result_140A222E0
};

struct CommandAllocator_140A5D8A0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual long Reset();                   // 0x40
};

struct CommandList_140A5D8A0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09();
    virtual long Reset(CommandAllocator_140A5D8A0* pAllocator, void* pInitialState);   // 0x50
};

struct SwapChain_140A5D8A0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual unsigned int GetCurrentBackBufferIndex();   // 0x120
};

struct Frame_140A5D8A0
{
    void* pTarget;                          // 0x00
    char pad008[0x100 - 0x08];
    CommandAllocator_140A5D8A0* pAllocator; // 0x100
    char pad108[0x110 - 0x108];
};

struct Present_140A5D8A0
{
    char pad000[0x08];
    PresentInfo_140A19500* Info() { return (PresentInfo_140A19500*)&pad008[0]; }
    char pad008[0x10 - 0x08];
    void* pSource;                          // 0x10
    char pad018[0x28 - 0x18];
    SwapChain_140A5D8A0* pSwapChain;        // 0x28
    char pad030[0x58 - 0x30];
    int nMode;                              // 0x58
    char pad05C[0x98 - 0x5C];
    CommandList_140A5D8A0* pCommandList;    // 0x98
    unsigned int nFrame;                    // 0xA0
    unsigned int nFrames;                   // 0xA4
    char pad0A8[0xB0 - 0xA8];
    Frame_140A5D8A0 aFrames[1];             // 0xB0
};

struct PresentHook_140A5D8A0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02();
    virtual long Present(CommandList_140A5D8A0* pCommandList, void* pTarget, void* pSource, int bFlag);   // 0x18
};

struct Mutex_140A5D8A0
{
    SRWLOCK tLock;
    void lock() { AcquireSRWLockExclusive(&tLock); }
    void unlock() { ReleaseSRWLockExclusive(&tLock); }
};

struct CmdQueue_140A5D8A0
{
    char pad000[0x20];
    Device_140A5D8A0* pDevice;              // 0x20
    Mutex_140A5D8A0 tMutex;                 // 0x28
    char pad030[0xB8 - 0x30];
    PresentHook_140A5D8A0* pHook;           // 0xB8

    ErrorInfo_0000000140A2C2B0 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A2C2B0 tInfo, const char* szWhat, ...);   // 0x0000000140A15620
    ErrorInfo_0000000140A2C2B0 FlushInternal();   // 0x0000000140A39340
    // iblis: differs FlushInternal is 140A39340's, called on this queue
    ErrorInfo_0000000140A2C2B0 Present(Present_140A5D8A0* pPresent);
};

template <class M> struct Lock_140A5D8A0
{
    M& r;
    Lock_140A5D8A0(M& m) : r(m) { r.lock(); }
    ~Lock_140A5D8A0() { r.unlock(); }
};

// 0x0000000140A5D8A0
ErrorInfo_0000000140A2C2B0 CmdQueue_140A5D8A0::Present(Present_140A5D8A0* pPresent)
{
    Lock_140A5D8A0<Mutex_140A5D8A0> tLock(tMutex);
    {
        ErrorInfo_0000000140A2C2B0 tFlush = FlushInternal();
        if (tFlush.nKind)
            return tFlush;
    }
    if (pHook)
    {
        Frame_140A5D8A0* pFrame = &pPresent->aFrames[pPresent->nFrame];
        long hResult = pFrame->pAllocator->Reset();
        if (hResult < 0)
            {
            ErrorInfo_0000000140A2C2B0 tInfo = pDevice->sub_0000000140A222E0(hResult);
            return sub_0000000140A15620(2, "pm_dx12::CmdQueue::Present", tInfo, "Reset Command Allocator Failed");
        }
        hResult = pPresent->pCommandList->Reset(pFrame->pAllocator, nullptr);
        if (hResult < 0)
            {
            ErrorInfo_0000000140A2C2B0 tInfo = pDevice->sub_0000000140A222E0(hResult);
            return sub_0000000140A15620(2, "pm_dx12::CmdQueue::Present", tInfo, "Reset Command List Failed");
        }
        hResult = pHook->Present(pPresent->pCommandList, pFrame->pTarget, pPresent->pSource, pPresent->nMode != 0);
        if (hResult < 0)
            {
            ErrorInfo_0000000140A2C2B0 tInfo = pDevice->sub_0000000140A222E0(hResult);
            return sub_0000000140A15620(2, "pm_dx12::CmdQueue::Present", tInfo, "Present Failed");
        }
        pPresent->nFrame = (pPresent->nFrame + 1) % pPresent->nFrames;
    }
    else
    {
        ErrorInfo_0000000140A2C2B0 tResult;
        tResult = pDevice->pOwner->pInstance->Present(pPresent->Info());
        // non-original: a loop that vanishes; it only changes how often the optimizer goes round, which decides which
        // register keeps the queue and which the result
        for (int nOnce = 1; nOnce; --nOnce) {}
        pPresent->nFrame = pPresent->pSwapChain->GetCurrentBackBufferIndex();
        if (tResult.nKind)
            return tResult;
    }
    return ErrorInfo_0000000140A2C2B0();
}
