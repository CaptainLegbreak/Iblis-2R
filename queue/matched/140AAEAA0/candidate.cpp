// iblis: eh:sc
// Closes a wrapped handle: the object's own table, the handle, then the base table.
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject) noexcept(false);
extern void* g_0000000141689928[];   // 0x0000000141689928
extern const char g_0000000141689998[];   // 0x0000000141689998
struct Object_140AAEAA0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10];
    void* hObject;                          // 0x18
};

// 0x0000000140AAEAA0
void sub_0000000140AAEAA0(Object_140AAEAA0* pObject) noexcept
{
    pObject->pVtbl = (const char*)g_0000000141689928;
    CloseHandle(pObject->hObject);
    pObject->pVtbl = g_0000000141689998;
}
