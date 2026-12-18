// Closes the handle the object keeps at +0x00, then runs 0x140A3FF20 (tail call, no argument).

struct sub_0000000140A743A0_Object
{
    void* hHandle;                                   // +0x00
};

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
void sub_0000000140A3FF20();   // 0x0000000140A3FF20

// 0x0000000140A743A0
void sub_0000000140A743A0(sub_0000000140A743A0_Object* pObject)
{
    CloseHandle(pObject->hHandle);
    sub_0000000140A3FF20();
}
