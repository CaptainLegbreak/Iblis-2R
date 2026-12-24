// Dynamic initializer (the compiler's ??__E symbol) of a file-scope runtime object: constructs it and registers its
// destructor (??__F) with atexit.

namespace std { class _Init_locks { public: _Init_locks(); }; }
inline void* operator new(size_t, void* pWhere) noexcept { return pWhere; }

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
extern std::_Init_locks g_0000000141C76470;   // 0x0000000141C76470
void sub_000000014154D464();   // 0x000000014154D464

// 0x000000014005C800
void sub_000000014005C800()
{
    new (&g_0000000141C76470) std::_Init_locks();
    atexit(sub_000000014154D464);
}
