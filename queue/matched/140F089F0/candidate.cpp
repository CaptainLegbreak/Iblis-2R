// non-original: the vtable pointer and the header counts are volatile to keep the order of their stores.
// The constructor of an object the allocation tracker knows about: it registers itself while a tracker is active, then
// clears its fields.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_14077DE40;
extern Owner_14077DE40* g_0000000141CFAEF8;   // 0x0000000141CFAEF8
extern CRITICAL_SECTION g_0000000141D3AF88;   // 0x0000000141D3AF88
extern long long g_0000000141D1FCE0;   // 0x0000000141D1FCE0
extern long long g_0000000141D1FD40;   // 0x0000000141D1FD40
extern const char g_00000001416C8450[];   // 0x00000001416C8450

void sub_000000014077DE40(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x000000014077DE40
struct ClassInfo;
ClassInfo* sub_0000000140F08780(char* pObject);   // 0x0000000140F08780

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141D3AF88);
    bool bActive = g_0000000141CFAEF8 != nullptr;
    LeaveCriticalSection(&g_0000000141D3AF88);
    return bActive;
}

// Registers the object under its class's key, made on first use. The tracker's first argument is one it never reads.
struct Registered_140F089F0
{
    Registered_140F089F0()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141D1FCE0;
            if (!nKey)
                nKey = ((long long)sub_0000000140F08780((char*)this));
            sub_000000014077DE40(nullptr, (void*)nKey, (void*)g_0000000141D1FD40, this);
        }
    }
};

// The base object, built by its own constructor.
struct Base_140F022D0
{
    const void* volatile pVtbl;       // 0x00

    Base_140F022D0();   // 0x0000000140F022D0
};

struct Object_140F089F0 : Registered_140F089F0, Base_140F022D0
{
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
    char aUnk50[0x8];
    void* p58;                        // 0x58
    void* p60;                        // 0x60
    void* p68;                        // 0x68
    void* p70;                        // 0x70

    Object_140F089F0();
};

// 0x0000000140F089F0
Object_140F089F0::Object_140F089F0()
{
    n08 = 0;
    n0C = 0;
    n18 = 0;
    n10 = 0;
    n14 = 0;
    pVtbl = g_00000001416C8450;
    p38 = 0;
    p40 = 0;
    p48 = 0;
    p58 = 0;
    p60 = 0;
    p68 = 0;
    p70 = 0;
}
