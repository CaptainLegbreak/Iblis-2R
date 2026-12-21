extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));

void sub_00000001400D4FF0();   // 0x00000001400D4FF0
// iblis: differs the registry's constructor; LTCG folded its constant this, so the call passes nothing
void sub_00000001415AEDA0();   // 0x00000001415AEDA0

struct Registry_1400D4F90
{
    // Constructs the registry and registers its exit-time destructor.
    Registry_1400D4F90()
    {
        sub_00000001400D4FF0();
        atexit(sub_00000001415AEDA0);
    }
    void* pData[4];
};

// Returns the lazily constructed registry singleton.
// 0x00000001400D4F90
Registry_1400D4F90* sub_00000001400D4F90()
{
    static Registry_1400D4F90 s_registry;
    return &s_registry;
}
