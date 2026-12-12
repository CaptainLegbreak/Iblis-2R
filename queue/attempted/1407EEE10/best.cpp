struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct Lock_1407EEE10
{
    char aData[0x28];
};

struct Owner_1407EEE10
{
    char aPadding[0x48];
    bool bActive;
};

extern Lock_1407EEE10 g_0000000141E2A238;   // 0x0000000141E2A238
extern Owner_1407EEE10* g_0000000141E2A260;   // 0x0000000141E2A260
extern Lock_1407EEE10* g_0000000141DEA108;   // 0x0000000141DEA108

// 0x00000001407EEE10
void sub_00000001407EEE10(Owner_1407EEE10* pOwner)
{
    LeaveCriticalSection((_RTL_CRITICAL_SECTION*)&g_0000000141E2A238);
    g_0000000141E2A260 = pOwner;
    pOwner->bActive = true;
    g_0000000141DEA108 = &g_0000000141E2A238;
}
