// Dynamic initializer (the compiler's ??__E symbol) of a file-scope runtime object: constructs it and registers its
// destructor (??__F) with atexit.

namespace Concurrency { namespace details { class stl_condition_variable_interface; void create_stl_condition_variable(stl_condition_variable_interface* p); } }

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
extern char g_0000000141C77D70[72];   // 0x0000000141C77D70
void sub_000000014154D47C();   // 0x000000014154D47C

// 0x000000014005C84C
void sub_000000014005C84C()
{
    Concurrency::details::create_stl_condition_variable(reinterpret_cast<Concurrency::details::stl_condition_variable_interface*>(&g_0000000141C77D70));
    atexit(sub_000000014154D47C);
}
