// The constructor of an object the allocation tracker knows about: it registers itself while a tracker is active, then
// clears its fields.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_14077DE40;
extern Owner_14077DE40* g_0000000141CFAEF8;   // 0x0000000141CFAEF8
extern CRITICAL_SECTION g_0000000141D3AF88;   // 0x0000000141D3AF88
extern long long g_0000000141D1FDB8;   // 0x0000000141D1FDB8
extern long long g_0000000141D1FDB0;   // 0x0000000141D1FDB0
extern const char g_00000001416C9140[];   // 0x00000001416C9140

void sub_000000014077DE40(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x000000014077DE40
long long sub_0000000140F13CB0(void* pObject);   // 0x0000000140F13CB0

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141D3AF88);
    bool bActive = g_0000000141CFAEF8 != nullptr;
    LeaveCriticalSection(&g_0000000141D3AF88);
    return bActive;
}

// Registers the object under its class's key, made on first use. The tracker's first argument is one it never reads.
struct Registered_140F162D0
{
    Registered_140F162D0()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141D1FDB8;
            if (!nKey)
                nKey = sub_0000000140F13CB0(this);
            sub_000000014077DE40(nullptr, (void*)nKey, (void*)g_0000000141D1FDB0, this);
        }
    }
};

// The base object, built by its own constructor.
struct Base_140F1EB40
{
    const void* pVtbl;                // 0x00

    Base_140F1EB40(int nKind);   // 0x0000000140F1EB40
};
extern int g_0000000142532178;   // 0x0000000142532178

struct Object_140F162D0 : Registered_140F162D0, Base_140F1EB40
{
    char aUnk08[0x140];
    void* p148;                       // 0x148
    char aUnk150[0x10];
    void* p160;                       // 0x160
    char aUnk168[0x28];
    void* p190;                       // 0x190
    void* p198;                       // 0x198
    void* p1A0;                       // 0x1A0
    void* p1A8;                       // 0x1A8
    void* p1B0;                       // 0x1B0
    void* p1B8;                       // 0x1B8
    void* p1C0;                       // 0x1C0
    void* p1C8;                       // 0x1C8
    void* p1D0;                       // 0x1D0
    short n1D8;                       // 0x1D8
    char aUnk1DA[0x6];
    void* p1E0;                       // 0x1E0
    void* p1E8;                       // 0x1E8
    long volatile n1F0;               // 0x1F0
    long volatile n1F4;               // 0x1F4

    Object_140F162D0();
};

// 0x0000000140F162D0
Object_140F162D0::Object_140F162D0()
    : Base_140F1EB40(g_0000000142532178)
{
    pVtbl = g_00000001416C9140;
    p148 = 0;
    p160 = 0;
    p190 = 0;
    p198 = 0;
    p1A0 = 0;
    p1A8 = 0;
    p1B0 = 0;
    p1B8 = 0;
    p1C0 = 0;
    p1C8 = 0;
    p1D0 = 0;
    n1D8 = 0;
    p1E0 = 0;
    p1E8 = 0;
    n1F0 = 0;
    n1F4 = 0;
}
