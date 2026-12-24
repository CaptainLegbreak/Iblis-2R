// The constructor of an object the allocation tracker knows about: it registers itself while a tracker is active, then
// clears its fields.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_14077DE40;
extern Owner_14077DE40* g_0000000141CFAEF8;   // 0x0000000141CFAEF8
extern CRITICAL_SECTION g_0000000141D3AF88;   // 0x0000000141D3AF88
extern long long g_0000000141D1FE40;   // 0x0000000141D1FE40
extern long long g_0000000141D1FE38;   // 0x0000000141D1FE38
extern void const* g_00000001416CB798[];   // 0x00000001416CB798

void sub_000000014077DE40(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x000000014077DE40
struct ClassInfo;
ClassInfo* sub_0000000140F304B0(char* pObject);   // 0x0000000140F304B0

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141D3AF88);
    bool bActive = g_0000000141CFAEF8 != nullptr;
    LeaveCriticalSection(&g_0000000141D3AF88);
    return bActive;
}

// Registers the object under its class's key, made on first use. The tracker's first argument is one it never reads.
struct Registered_140F31250
{
    Registered_140F31250()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141D1FE40;
            if (!nKey)
                nKey = ((long long)sub_0000000140F304B0((char*)this));
            sub_000000014077DE40(nullptr, (void*)nKey, (void*)g_0000000141D1FE38, this);
        }
    }
};

// The base object, built by its own constructor.
struct Base_140F1EB40
{
    const void* pVtbl;                // 0x00

    Base_140F1EB40(int nKind);   // 0x0000000140F1EB40
};
extern int g_00000001425321E4;   // 0x00000001425321E4

struct Object_140F31250 : Registered_140F31250, Base_140F1EB40
{
    char aUnk08[0x140];
    void* p148;                       // 0x148
    void* p150;                       // 0x150
    void* p158;                       // 0x158
    char aUnk160[0x8];
    void* p168;                       // 0x168
    void* p170;                       // 0x170
    void* p178;                       // 0x178

    Object_140F31250();
};

// 0x0000000140F31250
Object_140F31250::Object_140F31250()
    : Base_140F1EB40(g_00000001425321E4)
{
    pVtbl = g_00000001416CB798;
    p148 = 0;
    p150 = 0;
    p158 = 0;
    p168 = 0;
    p170 = 0;
    p178 = 0;
}
