struct CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_14077DCF0
{
    char aPadding[0x48];
    bool bActive;
};

struct Owner_14077DE40;
extern CRITICAL_SECTION g_0000000141D3AF88;   // 0x0000000141D3AF88
extern void* g_0000000141D3AFB0;   // 0x0000000141D3AFB0
extern Owner_14077DE40* g_0000000141CFAEF8;   // 0x0000000141CFAEF8

// 0x000000014077DCF0
void sub_000000014077DCF0(Owner_14077DCF0* pOwner)
{
    EnterCriticalSection(&g_0000000141D3AF88);
    g_0000000141D3AFB0 = pOwner;
    pOwner->bActive = true;
    g_0000000141CFAEF8 = reinterpret_cast<Owner_14077DE40*>(&g_0000000141D3AF88);
}
