extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));

void sub_000000014028B520();   // 0x000000014028B520
// iblis: differs the registry's constructor; LTCG folded its constant this, so the call passes nothing
void sub_00000001415B2EF0();   // 0x00000001415B2EF0

struct Registry_14028B4C0
{
    // Constructs the registry and registers its exit-time destructor.
    Registry_14028B4C0()
    {
        sub_000000014028B520();
        atexit(sub_00000001415B2EF0);
    }
    void* pData[4];
};

// Returns the lazily constructed registry singleton.
// 0x000000014028B4C0
Registry_14028B4C0* sub_000000014028B4C0()
{
    static Registry_14028B4C0 s_registry;
    return &s_registry;
}
