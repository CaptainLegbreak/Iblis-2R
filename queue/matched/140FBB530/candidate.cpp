struct CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_1407EEF60;
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern long long g_0000000141E0F0A8;   // 0x0000000141E0F0A8
extern long long g_0000000141E0F098;   // 0x0000000141E0F098
extern const void* const g_00000001417B91B8[];   // 0x00000001417B91B8

// Argument 1 is unused (LTCG drops its setup).
void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60

struct Object_140FBB530;
struct ClassInfo;
ClassInfo* sub_0000000140FB9E20(char* pObject);   // 0x0000000140FB9E20

struct Pair_140FBB530
{
    volatile unsigned int nFirst;       // 0x00
    volatile unsigned int nSecond;      // 0x04
};

struct Object_140FBB530
{
    const void* const* volatile pVtbl;  // 0x00
    // iblis: differs the real class sets its vftable pointer here; volatile keeps that store after the field resets, as the compiler placed it
    Pair_140FBB530 tCounts;             // 0x08
    unsigned int nValue10;              // 0x10
    unsigned short nValue14;            // 0x14
    unsigned int nValue18;              // 0x18
    char aPad1C[0x38 - 0x1C];
    void* aSlots38[5];                  // 0x38
    char aPad60[0x68 - 0x60];
    void* aSlots68[6];                  // 0x68
};

inline long long sub_0000000140FB9DC0()
{
    return g_0000000141E0F0A8;
}

// Registers the new object with the current context (when one is active), then resets its fields.
// 0x0000000140FBB530
Object_140FBB530* sub_0000000140FBB530(Object_140FBB530* pThis)
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    if (bActive)
    {
        long long nHandle = sub_0000000140FB9DC0();
        if (!nHandle)
            nHandle = ((long long)sub_0000000140FB9E20((char*)pThis));
        sub_00000001407EEF60(nullptr, (void*)nHandle, (void*)g_0000000141E0F098, pThis);
    }
    pThis->tCounts.nFirst = 0;
    pThis->tCounts.nSecond = 0;
    pThis->nValue18 = 0;
    pThis->nValue10 = 0;
    pThis->nValue14 = 0;
    pThis->pVtbl = g_00000001417B91B8;
    for (int i = 0; i < 5; ++i)
        pThis->aSlots38[i] = nullptr;
    for (int i = 0; i < 6; ++i)
        pThis->aSlots68[i] = nullptr;
    return pThis;
}
