extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));

void sub_0000000140B8CBA0();   // 0x0000000140B8CBA0
// iblis: differs the registry's constructor; LTCG folded its constant this, so the call passes nothing
void sub_00000001415346E0();   // 0x00000001415346E0

struct Registry_140B8B7B0
{
    // Constructs the registry and registers its exit-time destructor.
    Registry_140B8B7B0()
    {
        sub_0000000140B8CBA0();
        atexit(sub_00000001415346E0);
    }
    void* pData[4];
};

// Returns the lazily constructed registry singleton.
// 0x0000000140B8B7B0
Registry_140B8B7B0* sub_0000000140B8B7B0()
{
    static Registry_140B8B7B0 s_registry;
    return &s_registry;
}
