// Dynamic initializer (stands for the compiler's ??__E symbol): registers the console variable "compile_shader_bundle" ("Programmer only!") through
// 0x140A17200 and keeps it in the global 0x143437D08.

struct sub_0000000140A17200_Variable;

sub_0000000140A17200_Variable* sub_0000000140A17200(const char* szName, int nArg2, int nArg3, const char* szDescription, float fMin, float fMax);   // 0x0000000140A17200
extern sub_0000000140A17200_Variable* g_0000000143437D08;   // 0x0000000143437D08

// 0x00000001400430E0
void sub_00000001400430E0()
{
    g_0000000143437D08 = sub_0000000140A17200("compile_shader_bundle", 0, 0, "Programmer only!", 0.0f, 0.0f);
}
