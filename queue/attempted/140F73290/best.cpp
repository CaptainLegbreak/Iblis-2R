struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct Owner_1407EEF60;
extern _RTL_CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern void* g_0000000141E0EE40;   // 0x0000000141E0EE40
extern void* g_0000000141E0EDD8;   // 0x0000000141E0EDD8
extern const char g_00000001417B1818[];   // 0x00000001417B1818

void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60

struct Object_140F73290
{
    const void* pVtbl;              // 0x00
    int n08;                        // 0x08
    int n0C;                        // 0x0C
    int n10;                        // 0x10
    short n14;                      // 0x14
    char pad0x16[0x02];
    int n18;                        // 0x18
    char pad0x1C[0x1C];
    void* p38;                      // 0x38
    void* p40;                      // 0x40
    void* p48;                      // 0x48
    char pad0x50[0x08];
    void* p58;                      // 0x58
};

void* sub_0000000140F73010(Object_140F73290* pThis);   // 0x0000000140F73010

inline bool HasContext()
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bHas = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    return bHas;
}

// 0x0000000140F73290
Object_140F73290* sub_0000000140F73290(Object_140F73290* pThis)
{
    if (HasContext())
    {
        void* pFirst = g_0000000141E0EE40;
        if (!pFirst)
            pFirst = sub_0000000140F73010(pThis);
        sub_00000001407EEF60(pThis, pFirst, g_0000000141E0EDD8, pThis);
    }
    pThis->pVtbl = g_00000001417B1818;
    pThis->n08 = 0;
    pThis->n0C = 0;
    pThis->n18 = 0;
    pThis->n10 = 0;
    pThis->n14 = 0;
    pThis->p38 = nullptr;
    pThis->p40 = nullptr;
    pThis->p48 = nullptr;
    pThis->p58 = nullptr;
    return pThis;
}
