// True when the handle the object keeps at +0x00 is signalled (WaitForSingleObject with no wait).

struct sub_0000000141234720_Object
{
    void* hHandle;                                   // +0x00
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);

// 0x0000000141234720
bool sub_0000000141234720(sub_0000000141234720_Object* pObject)
{
    return WaitForSingleObject(pObject->hHandle, 0) == 0;
}
