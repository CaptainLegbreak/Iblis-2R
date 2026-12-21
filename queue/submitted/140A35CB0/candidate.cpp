// Destructor: stops the worker when one is running, releases it, closes the handle, releases the second object,
// destroys the member at +0x58 and resets to the base vtable.
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);   // 0x00000001415DCAC0

struct IReleasable_140A35CB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();                 // 0x10
};

struct StopResult_140A35CB0
{
    StopResult_140A35CB0() {}
    void* p00;
};

struct Object_140A35CB0;
StopResult_140A35CB0* GetUnlocked(Object_140A35CB0* pThis, StopResult_140A35CB0* pResult);   // 0x0000000140A362A0
void sub_0000000140A370A0(void* pMember);   // 0x0000000140A370A0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

extern const char g_0000000141765F40[];   // 0x0000000141765F40
extern const char g_00000001417320E0[];   // 0x00000001417320E0

struct Object_140A35CB0
{
    const void* pVtbl;                      // 0x00
    char pad08[0x30 - 0x08];
    IReleasable_140A35CB0* pSecond;              // 0x30
    char pad38[0x40 - 0x38];
    IReleasable_140A35CB0* pWorker;              // 0x40
    void* hHandle;                          // 0x48
    char pad50[0x58 - 0x50];
    char aMember[0x08];                     // 0x58
};

// 0x0000000140A35CB0
void sub_0000000140A35CB0(Object_140A35CB0* pThis)
{
    pThis->pVtbl = g_0000000141765F40;
    if (pThis->pWorker)
    {
        StopResult_140A35CB0 tResult;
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
    sub_0000000140A370A0(pThis->aMember);
    pThis->pVtbl = g_00000001417320E0;
}
