// iblis: eh:sc
// Closes a wrapped handle: the object's own table, the handle, then the base table.
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject) noexcept(false);
extern void* g_0000000141776BC0[];   // 0x0000000141776BC0
// iblis: differs this unit's own view of the types; same registers and sizes
extern const char g_0000000141776B80[];   // 0x0000000141776B80
struct Object_140B28AA0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10];
    void* hObject;                          // 0x18
};

// 0x0000000140B28AA0
void sub_0000000140B28AA0(Object_140B28AA0* pObject) noexcept
{
    pObject->pVtbl = (const char*)g_0000000141776BC0;
    CloseHandle(pObject->hObject);
    pObject->pVtbl = g_0000000141776B80;
}
