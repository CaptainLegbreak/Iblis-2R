extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct JsonValue
{
    union
    {
        int i;
        unsigned int u;
        __int64 i64;
        unsigned __int64 u64;
        double d;
    } n;                        // +0x00
    char pad08[6];
    unsigned short flags;       // +0x0E

    bool IsUint() const { return (flags >> 14) & 1; }
};

struct JsonMember
{
    JsonValue name;             // +0x00
    JsonValue value;            // +0x10
};

struct JsonObject
{
    unsigned int nSize;                 // +0x00
    unsigned int nCapacity;             // +0x04
    unsigned long long nMembers;        // +0x08: member array in the low 48 bits, flags above
};

JsonMember** sub_0000000140069470(JsonObject* pObject, JsonMember** ppOut, const void* pName);   // 0x0000000140069470
void sub_0000000140069180(JsonObject* pObject);   // 0x0000000140069180
void sub_00000001415B9DB0();   // 0x00000001415B9DB0

extern bool g_0000000141EF7037;   // 0x0000000141EF7037
extern _RTL_SRWLOCK g_0000000141E2A180;   // 0x0000000141E2A180
extern JsonObject g_00000001420684B0;   // 0x00000001420684B0

struct Settings_140655E30
{
    Settings_140655E30()
    {
        sub_0000000140069180(&g_00000001420684B0);
        atexit(sub_00000001415B9DB0);
    }
};

// The "Safe Screen Percent" setting as a fraction (100 when settings are not loaded or the value is not unsigned).
// 0x0000000140655E30
float sub_0000000140655E30()
{
    unsigned int nPercent = 100;
    if (g_0000000141EF7037)
    {
        AcquireSRWLockExclusive(&g_0000000141E2A180);
        static Settings_140655E30 s_tSettings;
        JsonMember* pIt;
        JsonMember* pFound = *sub_0000000140069470(&g_00000001420684B0, &pIt, "Safe Screen Percent");
        unsigned int nSize = g_00000001420684B0.nSize;
        JsonMember* pEnd = (JsonMember*)(g_00000001420684B0.nMembers & 0xFFFFFFFFFFFFull) + nSize;
        if (pFound != pEnd && pFound->value.IsUint())
            nPercent = pFound->value.n.u;
        ReleaseSRWLockExclusive(&g_0000000141E2A180);
    }
    return (float)nPercent / 100.0f;
}
