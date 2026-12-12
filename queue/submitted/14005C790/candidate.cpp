// Dynamic initializer (the compiler's ??__E symbol) of a file-scope runtime object: constructs it and registers its
// destructor (??__F) with atexit.

namespace std { class _Init_locks { public: _Init_locks(); }; }
inline void* operator new(size_t, void* pWhere) noexcept { return pWhere; }

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
extern std::_Init_locks g_0000000141D65670;   // 0x0000000141D65670
void sub_00000001415DBD34();   // 0x00000001415DBD34

// 0x000000014005C790
void sub_000000014005C790()
{
    new (&g_0000000141D65670) std::_Init_locks();
    atexit(sub_00000001415DBD34);
}
