// non-original: the vtable pointer and the header counts are volatile to keep the order of their stores.
// The constructor of an object the allocation tracker knows about: it registers itself while a tracker is active, then
// clears its fields.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_14077DE40;
extern Owner_14077DE40* g_0000000141CFAEF8;   // 0x0000000141CFAEF8
extern CRITICAL_SECTION g_0000000141D3AF88;   // 0x0000000141D3AF88
extern long long g_0000000141D1FE60;   // 0x0000000141D1FE60
extern long long g_0000000141D1FE58;   // 0x0000000141D1FE58
extern const char g_00000001416CB9B0[];   // 0x00000001416CB9B0

void sub_000000014077DE40(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x000000014077DE40
struct ClassInfo;
ClassInfo* sub_0000000140F32190(char* pObject);   // 0x0000000140F32190

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141D3AF88);
    bool bActive = g_0000000141CFAEF8 != nullptr;
    LeaveCriticalSection(&g_0000000141D3AF88);
    return bActive;
}

// Registers the object under its class's key, made on first use. The tracker's first argument is one it never reads.
struct Registered_140F32640
{
    Registered_140F32640()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141D1FE60;
            if (!nKey)
                nKey = ((long long)sub_0000000140F32190((char*)this));
            sub_000000014077DE40(nullptr, (void*)nKey, (void*)g_0000000141D1FE58, this);
        }
    }
};

struct Object_140F32640 : Registered_140F32640
{
    const void* volatile pVtbl;       // 0x00
    long volatile n08;                // 0x08
    long volatile n0C;                // 0x0C
    int n10;                          // 0x10
    short n14;                        // 0x14
    char aUnk16[0x2];
    long volatile n18;                // 0x18
    char aUnk1C[0x1C];
    void* p38;                        // 0x38
    void* p40;                        // 0x40
    void* p48;                        // 0x48
    void* p50;                        // 0x50
    void* p58;                        // 0x58
    char aUnk60[0x1];
    char n61;                         // 0x61
    char aUnk62[0x6];
    void* p68;                        // 0x68

    Object_140F32640();
};

// 0x0000000140F32640
Object_140F32640::Object_140F32640()
{
    n08 = 0;
    n0C = 0;
    n18 = 0;
    n10 = 0;
    n14 = 0;
    pVtbl = g_00000001416CB9B0;
    p38 = 0;
    p40 = 0;
    p48 = 0;
    p50 = 0;
    p58 = 0;
    n61 = 0;
    p68 = 0;
}
