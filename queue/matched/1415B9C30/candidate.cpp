// Stands for the atexit destructor of the global handle at 0x141E29F38: it closes the handle.
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

extern void* g_0000000141E29F38;   // 0x0000000141E29F38

// 0x00000001415B9C30
void sub_00000001415B9C30()
{
    CloseHandle(g_0000000141E29F38);
}
