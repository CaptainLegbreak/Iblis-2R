// Destructor: stops the worker when one is running, releases it, closes the handle, releases the second object,
// destroys the member at +0x58 and resets to the base vtable.
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);   // 0x000000014154EAA8

struct IReleasable_1409C36D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();                 // 0x10
};

struct StopResult_1409C36D0
{
    StopResult_1409C36D0() {}
    void* p00;
};

struct Object_1409C36D0;
StopResult_1409C36D0* GetUnlocked(Object_1409C36D0* pThis, StopResult_1409C36D0* pResult);   // 0x00000001409C39C0
void sub_00000001409C43B0(void* pMember);   // 0x00000001409C43B0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

extern const char g_0000000141678DD0[];   // 0x0000000141678DD0
extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct Object_1409C36D0
{
    const void* pVtbl;                      // 0x00
    char pad08[0x30 - 0x08];
    IReleasable_1409C36D0* pSecond;              // 0x30
    char pad38[0x40 - 0x38];
    IReleasable_1409C36D0* pWorker;              // 0x40
    void* hHandle;                          // 0x48
    char pad50[0x58 - 0x50];
    char aMember[0x08];                     // 0x58
};

// 0x1409C36D0
void sub_000000014140A363C0(Object_1409C36D0* pThis)
{
    pThis->pVtbl = g_0000000141678DD0;
    if (pThis->pWorker)
    {
        StopResult_1409C36D0 tResult;
        GetUnlocked(pThis, &tResult);
        if (pThis->pWorker)
        {
            pThis->pWorker->Release();
            pThis->pWorker = nullptr;
        }
    }
    if (pThis->hHandle)
    {
        CloseHandle(pThis->hHandle);
        pThis->hHandle = nullptr;
    }
    if (pThis->pSecond)
    {
        pThis->pSecond->Release();
        pThis->pSecond = nullptr;
    }
    sub_00000001409C43B0(pThis->aMember);
    pThis->pVtbl = g_0000000141645A60;
}
