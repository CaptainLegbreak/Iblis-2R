// Stands for the atexit destructor of the global module handle at 0x1420931F0: it frees the library.
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void* hModule);

extern void* g_00000001420931F0;   // 0x00000001420931F0

// 0x00000001415BE310
void sub_00000001415BE310()
{
    FreeLibrary(g_00000001420931F0);
}
