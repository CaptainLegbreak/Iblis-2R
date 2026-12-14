struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern _RTL_CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern void* g_0000000141DEA108;   // 0x0000000141DEA108
extern void* g_0000000141DE8048;   // 0x0000000141DE8048
extern void* g_0000000141DE8040;   // 0x0000000141DE8040
extern const char g_0000000141755E30[];   // 0x0000000141755E30

struct Object_1407E98E0
{
    const void* pVtbl;
    int n08;
    int n0C;
    int n10;
    short n14;
    int n18;
    char pad1C[0x38 - 0x1C];
    void* p38;
    void* p40;
    void* p48;
    void* p50;
};
void* sub_00000001407E9790(Object_1407E98E0* pObject);   // 0x00000001407E9790
void sub_00000001407EEF60(void* pRegistry, void* pType, void* pContext, Object_1407E98E0* pObject);   // 0x00000001407EEF60

// Constructor: registers the object when the registry exists, then sets the vtable and clears the fields.
// 0x00000001407E98E0
Object_1407E98E0* sub_00000001407E98E0(Object_1407E98E0* pObject)
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bRegistry = g_0000000141DEA108 != 0;
    LeaveCriticalSection(&g_0000000141E2A238);
    if (bRegistry)
    {
        void* pType = g_0000000141DE8048;
        if (!pType)
            pType = sub_00000001407E9790(pObject);
        sub_00000001407EEF60(g_0000000141DEA108, pType, g_0000000141DE8040, pObject);
    }
    pObject->pVtbl = g_0000000141755E30;
    pObject->n08 = 0;
    pObject->n0C = 0;
    pObject->n18 = 0;
    pObject->n10 = 0;
    pObject->n14 = 0;
    pObject->p38 = 0;
    pObject->p40 = 0;
    pObject->p48 = 0;
    pObject->p50 = 0;
    return pObject;
}
