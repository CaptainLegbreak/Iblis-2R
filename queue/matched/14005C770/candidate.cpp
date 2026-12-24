// Dynamic initializer for a global std::recursive_mutex (type 0x102: try | recursive): constructs it in place and
// registers its destructor. The destructor lies in a zero-filled page.
extern "C" void __cdecl _Mtx_init_in_situ(void* pMutex, int nType);
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014154D360();   // 0x000000014154D360
extern char g_0000000141C4B800[];   // 0x0000000141C4B800

// 0x000000014005C770
void sub_000000014005C770()
{
    _Mtx_init_in_situ(g_0000000141C4B800, 0x102);
    atexit(sub_000000014154D360);
}
