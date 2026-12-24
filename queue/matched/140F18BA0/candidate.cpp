// The constructor of an object the allocation tracker knows about: it registers itself while a tracker is active, then
// clears its fields.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_14077DE40;
extern Owner_14077DE40* g_0000000141CFAEF8;   // 0x0000000141CFAEF8
extern CRITICAL_SECTION g_0000000141D3AF88;   // 0x0000000141D3AF88
extern long long g_0000000141D1FDC0;   // 0x0000000141D1FDC0
extern long long g_0000000141D1FDC8;   // 0x0000000141D1FDC8
extern void* g_00000001416C93A8[];   // 0x00000001416C93A8

void sub_000000014077DE40(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x000000014077DE40
long long sub_0000000140F18370(void* pObject);   // 0x0000000140F18370

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141D3AF88);
    bool bActive = g_0000000141CFAEF8 != nullptr;
    LeaveCriticalSection(&g_0000000141D3AF88);
    return bActive;
}

// Registers the object under its class's key, made on first use. The tracker's first argument is one it never reads.
struct Registered_140F18BA0
{
    Registered_140F18BA0()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141D1FDC0;
            if (!nKey)
                nKey = sub_0000000140F18370(this);
            sub_000000014077DE40(nullptr, (void*)nKey, (void*)g_0000000141D1FDC8, this);
        }
    }
};

// The base object, built by its own constructor.
struct Base_140F1EB40
{
    const void* pVtbl;                // 0x00

    Base_140F1EB40(int nKind);   // 0x0000000140F1EB40
};
extern int g_000000014253217C;   // 0x000000014253217C

struct Object_140F18BA0 : Registered_140F18BA0, Base_140F1EB40
{
    char aUnk08[0x140];
    void* p148;                       // 0x148
    char aUnk150[0x4];
    int n154;                         // 0x154

    Object_140F18BA0();
};

// 0x0000000140F18BA0
Object_140F18BA0::Object_140F18BA0()
    : Base_140F1EB40(g_000000014253217C)
{
    pVtbl = g_00000001416C93A8;
    p148 = 0;
    n154 = 0;
}
