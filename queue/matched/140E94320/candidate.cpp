// True when the event behind the object is already signalled (waits zero milliseconds, not alertable).

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

struct sub_0000000140E94320_Event
{
    void* hHandle;                                   // +0x00
};

struct sub_0000000140E94320_Object
{
    void* pUnk0x00;                                  // +0x00
    sub_0000000140E94320_Event* pEvent;              // +0x08
};

// 0x0000000140E94320
bool sub_0000000140E94320(sub_0000000140E94320_Object* pObject)
{
    return WaitForSingleObjectEx(pObject->pEvent->hHandle, 0, 0) == 0;
}
