// The constructor of an object the allocation tracker knows about: it registers itself while a tracker is active, then
// clears its fields.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_14077DE40;
extern Owner_14077DE40* g_0000000141CFAEF8;   // 0x0000000141CFAEF8
extern CRITICAL_SECTION g_0000000141D3AF88;   // 0x0000000141D3AF88
extern long long g_0000000141D1FB60;   // 0x0000000141D1FB60
extern long long g_0000000141D1FB50;   // 0x0000000141D1FB50
extern const char g_00000001416C3710[];   // 0x00000001416C3710

void sub_000000014077DE40(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x000000014077DE40
struct ClassInfo;
ClassInfo* sub_0000000140EE1C40(char* pObject);   // 0x0000000140EE1C40

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141D3AF88);
    bool bActive = g_0000000141CFAEF8 != nullptr;
    LeaveCriticalSection(&g_0000000141D3AF88);
    return bActive;
}

// Registers the object under its class's key, made on first use. The tracker's first argument is one it never reads.
struct Registered_140EE2170
{
    Registered_140EE2170()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141D1FB60;
            if (!nKey)
                nKey = ((long long)sub_0000000140EE1C40((char*)this));
            sub_000000014077DE40(nullptr, (void*)nKey, (void*)g_0000000141D1FB50, this);
        }
    }
};

// The base object, built by its own constructor.
struct Base_140EE1820
{
    const void* pVtbl;                // 0x00

    Base_140EE1820();   // 0x0000000140EE1820
};

struct Object_140EE2170 : Registered_140EE2170, Base_140EE1820
{
    char aUnk08[0x68];
    void* p70;                        // 0x70
    void* p78;                        // 0x78
    char aUnk80[0x28];
    void* pA8;                        // 0xA8

    Object_140EE2170();
};

// 0x0000000140EE2170
Object_140EE2170::Object_140EE2170()
{
    pVtbl = g_00000001416C3710;
    p70 = 0;
    p78 = 0;
    pA8 = 0;
}
