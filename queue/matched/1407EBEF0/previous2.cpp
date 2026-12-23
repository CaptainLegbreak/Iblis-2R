struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

struct sub_00000001407EBEC0Strc;
extern sub_00000001407EBEC0Strc g_0000000141CEBBD8;   // 0x0000000141CEBBD8
extern bool g_0000000141D70763;   // 0x0000000141D70763
extern _RTL_CRITICAL_SECTION g_0000000141DEA0D0;   // 0x0000000141DEA0D0

void sub_00000001407EC5C0(void* pObject);   // 0x00000001407EC5C0

// Tears down the static lock and its owner at exit.
// 0x00000001407EBEF0
void sub_00000001407EBEF0()
{
    sub_00000001407EC5C0(&g_0000000141CEBBD8);
    g_0000000141D70763 = false;
    DeleteCriticalSection(&g_0000000141DEA0D0);
}
