// Stands for the atexit destructor of the global handle at 0x141D3ACB8: it closes the handle.
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

extern void* g_0000000141D3ACB8;   // 0x0000000141D3ACB8

// 0x000000014152B490
void sub_000000014152B490()
{
    CloseHandle(g_0000000141D3ACB8);
}
