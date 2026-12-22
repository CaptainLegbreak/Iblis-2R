// "Controller Swap Thumbsticks" change handler: under the settings lock, reads the setting's current int from the
// settings JSON object (a function-local static) and, when the new value differs, marks the UI for a refresh.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct JsonFlags64 { unsigned long long nPayload : 48; unsigned long long b0 : 6; unsigned long long bInt : 1; unsigned long long rest : 9; };
struct JsonValue { unsigned long long data; JsonFlags64 tFlags; };
struct JsonMember { JsonValue name, value; };
struct JsonObject
{
    unsigned count, capacity;
    unsigned long long members;
    JsonObject();   // 0x0000000140069180
    ~JsonObject();
};
JsonMember** sub_0000000140069470(JsonObject*, JsonMember**, const void*); // 0x0000000140069470

extern bool g_0000000141EF7037;   // 0x0000000141EF7037
extern _RTL_SRWLOCK g_0000000141E2A180;   // 0x0000000141E2A180
struct UI_1400AB450 { char pad[0xDA]; bool bRefresh; };
extern UI_1400AB450* g_0000000141EF6910;   // 0x0000000141EF6910

// 0x00000001400AB450
void sub_00000001400AB450(void* pUnused, const int* pValue)
{
    const int nNew = *pValue;
    int nOld = 0;
    if (g_0000000141EF7037)
    {
        AcquireSRWLockExclusive(&g_0000000141E2A180);
        static JsonObject s_tSettings;
        JsonMember* pOutput;
        JsonMember* pAt = *sub_0000000140069470(&s_tSettings, &pOutput, "Controller Swap Thumbsticks");
        JsonMember* pEnd = (JsonMember*)(s_tSettings.members & 0xffffffffffffULL) + s_tSettings.count;
        if (pAt != pEnd && pAt->value.tFlags.bInt)
            nOld = (int)pAt->value.data;
        ReleaseSRWLockExclusive(&g_0000000141E2A180);
    }
    if (nNew != nOld && g_0000000141EF6910)
        g_0000000141EF6910->bRefresh = true;
}
