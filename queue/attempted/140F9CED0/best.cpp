struct _RTL_CRITICAL_SECTION
{
    char aOpaque[0x28];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct Owner_1407EEF60;
extern _RTL_CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern void* g_0000000141E0EFF0;   // 0x0000000141E0EFF0
extern void* g_0000000141E0EFF8;   // 0x0000000141E0EFF8
extern int g_0000000142621CDC;   // 0x0000000142621CDC
extern const char g_00000001417B6998[];   // 0x00000001417B6998

struct Object_140F9CED0
{
    const void* pVtbl;                      // 0x000
    char aUnknown008[0x140];
    void* p148;                             // 0x148
    char aUnknown150[0x04];
    int n154;                               // 0x154
};

void* sub_0000000140F9C6A0(Object_140F9CED0* pObject);   // 0x0000000140F9C6A0
void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60
void sub_0000000140FA2E70(Object_140F9CED0* pObject, int nValue);   // 0x0000000140FA2E70

// 0x0000000140F9CED0
Object_140F9CED0* sub_0000000140F9CED0(Object_140F9CED0* pObject)
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bRegistry = g_0000000141DEA108 != 0;
    LeaveCriticalSection(&g_0000000141E2A238);
    if (bRegistry)
    {
        void* pCallback = g_0000000141E0EFF0;
        if (!pCallback)
            pCallback = sub_0000000140F9C6A0(pObject);
        sub_00000001407EEF60(0, pCallback, g_0000000141E0EFF8, pObject);
    }
    sub_0000000140FA2E70(pObject, g_0000000142621CDC);
    pObject->pVtbl = g_00000001417B6998;
    pObject->p148 = 0;
    pObject->n154 = 0;
    return pObject;
}
