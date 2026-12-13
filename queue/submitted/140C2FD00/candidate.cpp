struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);

struct State_140C2FD00
{
    char pad000000[0x508198];
    volatile int nPhase;      // +0x508198
    char pad50819C[0xD4];
    _RTL_SRWLOCK tLock;       // +0x508270
    char pad508278[0x8];
    void* pResult;            // +0x508280
};

struct Owner_140C2FD00
{
    char pad00[0x18];
    State_140C2FD00* pState;   // +0x18

    void* GetResult();
};

// 0x0000000140C2FD00
void* Owner_140C2FD00::GetResult()
{
    void* pResult = nullptr;
    State_140C2FD00* pCurrent = pState;
    if (pCurrent)
    {
        AcquireSRWLockShared(&pCurrent->tLock);
        if (pCurrent->nPhase == 4)
        {
            pResult = pCurrent->pResult;
        }
        ReleaseSRWLockShared(&pCurrent->tLock);
    }
    return pResult;
}
