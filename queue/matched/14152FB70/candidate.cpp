// Stands for the atexit destructor of the global module handle at 0x141FA3BD8: it frees the library.
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void* hModule);

extern void* g_0000000141FA3BD8;   // 0x0000000141FA3BD8

// 0x000000014152FB70
void sub_000000014152FB70()
{
    FreeLibrary(g_0000000141FA3BD8);
}
