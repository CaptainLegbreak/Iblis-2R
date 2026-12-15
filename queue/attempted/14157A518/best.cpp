// UCRT-style wrapper (statically linked runtime): validates two pointers, then runs a guarded lambda.
extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter_noinfo();

struct Captures_14157A518
{
    void* pA;
    void* pB;
    void* pC;
    void* pD;
    void* pE;
    void* pF;
};

int sub_00000001415765D4(void* pLock, void* pAction, void* pCleanup, void* pCaptures);   // 0x00000001415765D4

// 0x000000014157A518
int sub_000000014157A518(void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5)
{
    if (!pArg2 || !pArg3)
    {
        *_errno() = 22;
        _invalid_parameter_noinfo();
        return -1;
    }
    void* pStream = pArg5;
    void* pLocal1 = pArg2;
    void* pLocal2 = pArg2;
    Captures_14157A518 tCaptures = { &pArg2, &pArg4, &pArg1, &pArg3, &pStream, 0 };
    return sub_00000001415765D4(&pArg5, &pLocal2, &tCaptures, &pLocal1);
}
