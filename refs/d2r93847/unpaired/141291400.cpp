// Thread holder destructor body: resets the vtable to 0x141F886C8, waits for the thread (+0x08) and closes its
// handle. Written from the disassembly as a plain function.

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct sub_0000000141291400_Object
{
    const void* pVtable;                             // +0x00
    void* hThread;                                   // +0x08
};

extern const void* const g_0000000141F886C8;   // 0x0000000141F886C8

// 0x0000000141291400
void sub_0000000141291400(sub_0000000141291400_Object* pObject)
{
    pObject->pVtable = &g_0000000141F886C8;
    WaitForSingleObject(pObject->hThread, 0xFFFFFFFF);
    CloseHandle(pObject->hThread);
}
