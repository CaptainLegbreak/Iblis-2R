struct CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_14077DE40;
extern CRITICAL_SECTION g_0000000141D3AF88;   // 0x0000000141D3AF88
extern Owner_14077DE40* g_0000000141CFAEF8;   // 0x0000000141CFAEF8
extern long long g_0000000141D1FE78;   // 0x0000000141D1FE78
extern long long g_0000000141D1FE70;   // 0x0000000141D1FE70
extern const void* const g_00000001416CBB58[];   // 0x00000001416CBB58

// Argument 1 is unused (LTCG drops its setup).
void sub_000000014077DE40(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x000000014077DE40

struct Object_140F37260;
struct ClassInfo;
ClassInfo* sub_0000000140F35B50(char* pObject);   // 0x0000000140F35B50

struct Pair_140F37260
{
    volatile unsigned int nFirst;       // 0x00
    volatile unsigned int nSecond;      // 0x04
};

struct Object_140F37260
{
    const void* const* volatile pVtbl;  // 0x00
    // iblis: differs the real class sets its vftable pointer here; volatile keeps that store after the field resets, as the compiler placed it
    Pair_140F37260 tCounts;             // 0x08
    unsigned int nValue10;              // 0x10
    unsigned short nValue14;            // 0x14
    unsigned int nValue18;              // 0x18
    char aPad1C[0x38 - 0x1C];
    void* aSlots38[5];                  // 0x38
    char aPad60[0x68 - 0x60];
    void* aSlots68[6];                  // 0x68
};

inline long long sub_0000000140F35AF0()
{
    return g_0000000141D1FE78;
}

// Registers the new object with the current context (when one is active), then resets its fields.
// 0x0000000140F37260
Object_140F37260* sub_0000000140F37260(Object_140F37260* pThis)
{
    EnterCriticalSection(&g_0000000141D3AF88);
    bool bActive = g_0000000141CFAEF8 != nullptr;
    LeaveCriticalSection(&g_0000000141D3AF88);
    if (bActive)
    {
        long long nHandle = sub_0000000140F35AF0();
        if (!nHandle)
            nHandle = ((long long)sub_0000000140F35B50((char*)pThis));
        sub_000000014077DE40(nullptr, (void*)nHandle, (void*)g_0000000141D1FE70, pThis);
    }
    pThis->tCounts.nFirst = 0;
    pThis->tCounts.nSecond = 0;
    pThis->nValue18 = 0;
    pThis->nValue10 = 0;
    pThis->nValue14 = 0;
    pThis->pVtbl = g_00000001416CBB58;
    for (int i = 0; i < 5; ++i)
        pThis->aSlots38[i] = nullptr;
    for (int i = 0; i < 6; ++i)
        pThis->aSlots68[i] = nullptr;
    return pThis;
}
