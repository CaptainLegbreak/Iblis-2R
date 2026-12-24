// A dynamic initializer: constructs a global std::mutex in place (_Mtx_try flag) and registers its destructor.

extern "C" void __cdecl _Mtx_init_in_situ(void* pMutex, int nFlags);
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
extern char g_0000000141C77D10[];   // 0x0000000141C77D10
void sub_000000014154D488();   // 0x000000014154D488

// 0x000000014005C86C
void sub_000000014005C86C()
{
    _Mtx_init_in_situ(g_0000000141C77D10, 2);
    atexit(sub_000000014154D488);
}
