// True when the event behind the object is already signalled (waits zero milliseconds, not alertable).

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

struct sub_0000000140F18650_Event
{
    void* hHandle;                                   // +0x00
};

struct sub_0000000140F18650_Object
{
    void* pUnk0x00;                                  // +0x00
    sub_0000000140F18650_Event* pEvent;              // +0x08
};

// 0x0000000140F18650
bool sub_0000000140F18650(sub_0000000140F18650_Object* pObject)
{
    return WaitForSingleObjectEx(pObject->pEvent->hHandle, 0, 0) == 0;
}
