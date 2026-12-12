// Dynamic initializer for a global std::recursive_mutex (type 0x102: try | recursive): constructs it in place and
// registers its destructor. The destructor lies in a zero-filled page.
extern "C" void __cdecl _Mtx_init_in_situ(void* pMutex, int nType);
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415DBC30();   // 0x00000001415DBC30
extern char g_0000000141D3AA00[];   // 0x0000000141D3AA00

// 0x000000014005C700
void sub_000000014005C700()
{
    _Mtx_init_in_situ(g_0000000141D3AA00, 0x102);
    atexit(sub_00000001415DBC30);
}
