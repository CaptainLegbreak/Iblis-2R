extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct sub_0000000140A4E070_Worker
{
    char aUnk000[0x4D8];
    bool bStarted;       // 0x4D8
    bool bStopped;       // 0x4D9
    char aUnk4DA[0xE];
    void* volatile hThread;   // 0x4E8
};

struct sub_0000000140A4E070_Owner
{
    char aUnk00[0x40];
    sub_0000000140A4E070_Worker* pWorker;   // 0x40
};

// 0x0000000140A4E070
void sub_0000000140A4E070(sub_0000000140A4E070_Owner* pOwner)
{
    sub_0000000140A4E070_Worker* pWorker = pOwner->pWorker;
    if (pWorker->bStarted && !pWorker->bStopped)
    {
        *const_cast<volatile bool*>(&pWorker->bStopped) = true;
        WaitForSingleObject(pWorker->hThread, 0xFFFFFFFF);
        CloseHandle(pWorker->hThread);
        pWorker->hThread = nullptr;
    }
}
