// A dynamic initializer: constructs a global std::mutex in place (_Mtx_try flag) and registers its destructor.

extern "C" void __cdecl _Mtx_init_in_situ(void* pMutex, int nFlags);
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
extern char g_0000000141D66F20[];   // 0x0000000141D66F20
void sub_00000001415DBD58();   // 0x00000001415DBD58

// 0x000000014005C7FC
void sub_000000014005C7FC()
{
    _Mtx_init_in_situ(g_0000000141D66F20, 2);
    atexit(sub_00000001415DBD58);
}
