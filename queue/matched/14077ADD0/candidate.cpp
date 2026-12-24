struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct sub_000000014077ADA0Strc;
extern sub_000000014077ADA0Strc g_0000000141BFD068;   // 0x0000000141BFD068
extern bool g_0000000141CF8315;   // 0x0000000141CF8315
extern CRITICAL_SECTION g_0000000141CFAEC0;   // 0x0000000141CFAEC0

void sub_000000014077B4A0(void* pObject);   // 0x000000014077B4A0

// Tears down the static lock and its owner at exit.
// 0x000000014077ADD0
void sub_000000014077ADD0()
{
    sub_000000014077B4A0(&g_0000000141BFD068);
    g_0000000141CF8315 = false;
    DeleteCriticalSection(&g_0000000141CFAEC0);
}
