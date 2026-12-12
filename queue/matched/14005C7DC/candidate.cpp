// Dynamic initializer (the compiler's ??__E symbol) of a file-scope runtime object: constructs it and registers its
// destructor (??__F) with atexit.

namespace Concurrency { namespace details { class stl_condition_variable_interface; void create_stl_condition_variable(stl_condition_variable_interface* p); } }

int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
extern char g_0000000141D66F80[72];   // 0x0000000141D66F80
void sub_00000001415DBD4C();   // 0x00000001415DBD4C

// 0x000000014005C7DC
void sub_000000014005C7DC()
{
    Concurrency::details::create_stl_condition_variable(reinterpret_cast<Concurrency::details::stl_condition_variable_interface*>(&g_0000000141D66F80));
    atexit(sub_00000001415DBD4C);
}
