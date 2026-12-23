// The constructor of an object the allocation tracker knows about: it registers itself while a tracker is active, then
// clears its fields.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern long long g_0000000141E0ED90;   // 0x0000000141E0ED90
extern long long g_0000000141E0EDA0;   // 0x0000000141E0EDA0
extern const char g_00000001417B0D10[];   // 0x00000001417B0D10

void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60
struct ClassInfo;
ClassInfo* sub_0000000140F65F70(char* pObject);   // 0x0000000140F65F70

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    return bActive;
}

// Registers the object under its class's key, made on first use. The tracker's first argument is one it never reads.
struct Registered_140F664A0
{
    Registered_140F664A0()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141E0ED90;
            if (!nKey)
                nKey = ((long long)sub_0000000140F65F70((char*)this));
            sub_00000001407EEF60(nullptr, (void*)nKey, (void*)g_0000000141E0EDA0, this);
        }
    }
};

// The base object, built by its own constructor.
struct Base_140F65B50
{
    const void* pVtbl;                // 0x00

    Base_140F65B50();   // 0x0000000140F65B50
};

struct Object_140F664A0 : Registered_140F664A0, Base_140F65B50
{
    char aUnk08[0x68];
    void* p70;                        // 0x70
    void* p78;                        // 0x78
    char aUnk80[0x28];
    void* pA8;                        // 0xA8

    Object_140F664A0();
};

// 0x0000000140F664A0
Object_140F664A0::Object_140F664A0()
{
    pVtbl = g_00000001417B0D10;
    p70 = 0;
    p78 = 0;
    pA8 = 0;
}
