unsigned long long sub_000000014005FAB0(const char* szName, unsigned long long nSeed);   // 0x000000014005FAB0
extern const char g_0000000141649201[];   // 0x0000000141649201

struct sub_140488D70_Target
{
    char pad0[0x40];
    unsigned long long nHash;
    bool bSet;
};

// 0x0000000140488D70
bool sub_0000000140488D70(void* pUnused, sub_140488D70_Target** ppTarget)
{
    sub_140488D70_Target* pTarget = *ppTarget;
    pTarget->nHash = sub_000000014005FAB0(g_0000000141649201, 0xaf63fe4c86022652ULL);
    pTarget->bSet = true;
    return true;
}
