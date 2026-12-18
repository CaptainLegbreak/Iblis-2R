// Dynamic initializer (stands for the compiler's ??__E symbol): registers the console variable "sc_cache_name" ("SpriteCache: index") through
// 0x140A17200 and keeps it in the global 0x1432F08C8.

struct sub_0000000140A17200_Variable;

sub_0000000140A17200_Variable* sub_0000000140A17200(const char* szName, int nArg2, int nArg3, const char* szDescription, float fMin, float fMax);   // 0x0000000140A17200
extern sub_0000000140A17200_Variable* g_00000001432F08C8;   // 0x00000001432F08C8

// 0x0000000140040560
void sub_0000000140040560()
{
    g_00000001432F08C8 = sub_0000000140A17200("sc_cache_name", 0, 0, "SpriteCache: index", 0.0f, 0.0f);
}
