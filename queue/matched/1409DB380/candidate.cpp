extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct sub_00000001409DB380_Worker
{
    char aUnk000[0x4D8];
    bool bStarted;       // 0x4D8
    bool bStopped;       // 0x4D9
    char aUnk4DA[0xE];
    void* volatile hThread;   // 0x4E8
};

struct sub_00000001409DB380_Owner
{
    char aUnk00[0x40];
    sub_00000001409DB380_Worker* pWorker;   // 0x40
};

// 0x00000001409DB380
void sub_00000001409DB380(sub_00000001409DB380_Owner* pOwner)
{
    sub_00000001409DB380_Worker* pWorker = pOwner->pWorker;
    if (pWorker->bStarted && !pWorker->bStopped)
    {
        *const_cast<volatile bool*>(&pWorker->bStopped) = true;
        WaitForSingleObject(pWorker->hThread, 0xFFFFFFFF);
        CloseHandle(pWorker->hThread);
        pWorker->hThread = nullptr;
    }
}
