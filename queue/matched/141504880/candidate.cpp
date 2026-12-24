typedef int (__cdecl* _onexit_t)();

struct _onexit_table_t
{
    void* _first;
    void* _last;
    void* _end;
};

extern "C" int __cdecl _register_onexit_function(_onexit_table_t* pTable, _onexit_t pfnFunction);
extern "C" _onexit_table_t g_0000000141C775E0;   // 0x0000000141C775E0

// 0x0000000141504880
int sub_0000000141504880(void (__cdecl* pfnFunction)())
{
    return _register_onexit_function(&g_0000000141C775E0, (_onexit_t)pfnFunction);
}
