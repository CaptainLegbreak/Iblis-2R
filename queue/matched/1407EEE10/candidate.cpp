struct CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_1407EEE10
{
    char aPadding[0x48];
    bool bActive;
};

struct Owner_1407EEF60;
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern void* g_0000000141E2A260;   // 0x0000000141E2A260
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108

// 0x00000001407EEE10
void sub_00000001407EEE10(Owner_1407EEE10* pOwner)
{
    EnterCriticalSection(&g_0000000141E2A238);
    g_0000000141E2A260 = pOwner;
    pOwner->bActive = true;
    g_0000000141DEA108 = reinterpret_cast<Owner_1407EEF60*>(&g_0000000141E2A238);
}
