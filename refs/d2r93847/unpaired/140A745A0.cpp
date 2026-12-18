// True when the handle the object keeps at +0x00 is signalled (WaitForSingleObjectEx, no wait, not alertable).

struct sub_0000000140A745A0_Object
{
    void* hHandle;                                   // +0x00
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

// 0x0000000140A745A0
bool sub_0000000140A745A0(sub_0000000140A745A0_Object* pObject)
{
    return WaitForSingleObjectEx(pObject->hHandle, 0, 0) == 0;
}
