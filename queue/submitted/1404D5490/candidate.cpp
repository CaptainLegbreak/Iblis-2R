unsigned long long sub_00000001400649B0(const char* szName, unsigned long long nSeed);   // 0x00000001400649B0
extern const char g_0000000141735AF9[];   // 0x0000000141735AF9

struct sub_1404D5490_Target
{
    char pad0[0x40];
    unsigned long long nHash;
    bool bSet;
};

// 0x00000001404D5490
bool sub_00000001404D5490(void* pUnused, sub_1404D5490_Target** ppTarget)
{
    sub_1404D5490_Target* pTarget = *ppTarget;
    pTarget->nHash = sub_00000001400649B0(g_0000000141735AF9, 0xaf63fe4c86022652ULL);
    pTarget->bSet = true;
    return true;
}
