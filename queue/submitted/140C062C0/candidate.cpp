extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));

void sub_0000000140C076F0();   // 0x0000000140C076F0
// iblis: differs the registry's constructor; LTCG folded its constant this, so the call passes nothing
void sub_00000001415C2E80();   // 0x00000001415C2E80

struct Registry_140C062C0
{
    // Constructs the registry and registers its exit-time destructor.
    Registry_140C062C0()
    {
        sub_0000000140C076F0();
        atexit(sub_00000001415C2E80);
    }
    void* pData[4];
};

// Returns the lazily constructed registry singleton.
// 0x0000000140C062C0
Registry_140C062C0* sub_0000000140C062C0()
{
    static Registry_140C062C0 s_registry;
    return &s_registry;
}
