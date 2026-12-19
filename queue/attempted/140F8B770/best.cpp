typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238

extern long long g_0000000141E0EF78;   // 0x0000000141E0EF78
extern long long g_0000000141E0EF58;   // 0x0000000141E0EF58
extern const char g_00000001417B5B60[];   // 0x00000001417B5B60

void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60
long long sub_0000000140F88E00(void* pObject);   // 0x0000000140F88E00

struct Registered_140F8B770
{
    Registered_140F8B770()
    {
        EnterCriticalSection(&g_0000000141E2A238);
        bool bActive = g_0000000141DEA108 != nullptr;
        LeaveCriticalSection(&g_0000000141E2A238);
        if (bActive)
        {
            long long nKey = g_0000000141E0EF78;
            if (!nKey)
                nKey = sub_0000000140F88E00(this);
            sub_00000001407EEF60(nullptr, (void*)nKey, (void*)g_0000000141E0EF58, this);
        }
    }
};

struct Base_140F86600
{
    Base_140F86600();   // 0x0000000140F86600
};

struct Object_140F8B770 : Registered_140F8B770, Base_140F86600
{
    const void* pVtbl;                // 0x00
    int n08;                // 0x08
    int n0C;                // 0x0C
    int n10;                // 0x10
    short n14;                // 0x14
    char _unk0x16[0x2];
    int n18;                // 0x18
    char _unk0x1C[0x1C];
    void* n38;                // 0x38
    void* n40;                // 0x40
    void* n48;                // 0x48

    Object_140F8B770();
};

// Registers the new object with the current context while one is active, then clears its fields.
// 0x0000000140F8B770
Object_140F8B770::Object_140F8B770()
{
    n08 = 0;
    n0C = 0;
    n18 = 0;
    n38 = 0;
    n40 = 0;
    n48 = 0;
    n10 = 0;
    n14 = 0;
    pVtbl = g_00000001417B5B60;
}
