// The constructor of an object the allocation tracker knows about: it registers itself while a tracker is active, then
// clears its fields.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern long long g_0000000141E0F068;   // 0x0000000141E0F068
extern long long g_0000000141E0F070;   // 0x0000000141E0F070
extern void const* g_00000001417B8B10[];   // 0x00000001417B8B10

void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60
struct ClassInfo;
ClassInfo* sub_0000000140FB47E0(char* pObject);   // 0x0000000140FB47E0

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    return bActive;
}

// Registers the object under its class's key, made on first use. The tracker's first argument is one it never reads.
struct Registered_140FB5580
{
    Registered_140FB5580()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141E0F068;
            if (!nKey)
                nKey = ((long long)sub_0000000140FB47E0((char*)this));
            sub_00000001407EEF60(nullptr, (void*)nKey, (void*)g_0000000141E0F070, this);
        }
    }
};

// The base object, built by its own constructor.
struct Base_140FA2E70
{
    const void* pVtbl;                // 0x00

    Base_140FA2E70(int nKind);   // 0x0000000140FA2E70
};
extern int g_0000000142621D44;   // 0x0000000142621D44

struct Object_140FB5580 : Registered_140FB5580, Base_140FA2E70
{
    char aUnk08[0x140];
    void* p148;                       // 0x148
    void* p150;                       // 0x150
    void* p158;                       // 0x158
    char aUnk160[0x8];
    void* p168;                       // 0x168
    void* p170;                       // 0x170
    void* p178;                       // 0x178

    Object_140FB5580();
};

// 0x0000000140FB5580
Object_140FB5580::Object_140FB5580()
    : Base_140FA2E70(g_0000000142621D44)
{
    pVtbl = g_00000001417B8B10;
    p148 = 0;
    p150 = 0;
    p158 = 0;
    p168 = 0;
    p170 = 0;
    p178 = 0;
}
