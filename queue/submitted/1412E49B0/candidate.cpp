unsigned long long sub_000000014005F000(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize);   // 0x000000014005F000
struct sub_0000000141373680_Target;
void sub_00000001412E57D0(sub_0000000141373680_Target* pTarget, int nValue);   // 0x00000001412E57D0
struct Text_1412E49B0
{
    char pad000[0x20];
    const char* pData;                      // 0x20
    unsigned long long nSize;               // 0x28
};
struct Target_1412E49B0
{
    char pad000[0x38];
    Text_1412E49B0* pInfo;                       // 0x38
};
struct Callback_1412E49B0
{
    void* pVtbl;                            // 0x00
    Target_1412E49B0* pTarget;                   // 0x08
};

// Moves the target on unless its name holds "-btf".
// 0x00000001412E49B0
void sub_00000001412E49B0(Callback_1412E49B0* pThis)
{
    Target_1412E49B0* pTarget = pThis->pTarget;
    if (sub_000000014005F000(pTarget->pInfo->pData, pTarget->pInfo->nSize, "-btf", 0, 4) == -1)
        sub_00000001412E57D0(reinterpret_cast<sub_0000000141373680_Target*>(pTarget), 1);
}
