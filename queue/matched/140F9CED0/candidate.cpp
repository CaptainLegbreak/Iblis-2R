// The constructor of an object the allocation tracker knows about: it registers itself while a tracker is active, then
// clears its fields.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern long long g_0000000141E0EFF0;   // 0x0000000141E0EFF0
extern long long g_0000000141E0EFF8;   // 0x0000000141E0EFF8
extern void* g_00000001417B6998[];   // 0x00000001417B6998

void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60
long long sub_0000000140F9C6A0(void* pObject);   // 0x0000000140F9C6A0

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    return bActive;
}

// Registers the object under its class's key, made on first use. The tracker's first argument is one it never reads.
struct Registered_140F9CED0
{
    Registered_140F9CED0()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141E0EFF0;
            if (!nKey)
                nKey = sub_0000000140F9C6A0(this);
            sub_00000001407EEF60(nullptr, (void*)nKey, (void*)g_0000000141E0EFF8, this);
        }
    }
};

// The base object, built by its own constructor.
struct Base_140FA2E70
{
    const void* pVtbl;                // 0x00

    Base_140FA2E70(int nKind);   // 0x0000000140FA2E70
};
extern int g_0000000142621CDC;   // 0x0000000142621CDC

struct Object_140F9CED0 : Registered_140F9CED0, Base_140FA2E70
{
    char aUnk08[0x140];
    void* p148;                       // 0x148
    char aUnk150[0x4];
    int n154;                         // 0x154

    Object_140F9CED0();
};

// 0x0000000140F9CED0
Object_140F9CED0::Object_140F9CED0()
    : Base_140FA2E70(g_0000000142621CDC)
{
    pVtbl = g_00000001417B6998;
    p148 = 0;
    n154 = 0;
}
