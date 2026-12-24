extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));

void sub_00000001400BD860();   // 0x00000001400BD860
// iblis: differs the registry's constructor; LTCG folded its constant this, so the call passes nothing
void sub_00000001415206A0();   // 0x00000001415206A0

struct Registry_1400BD800
{
    // Constructs the registry and registers its exit-time destructor.
    Registry_1400BD800()
    {
        sub_00000001400BD860();
        atexit(sub_00000001415206A0);
    }
    void* pData[4];
};

// Returns the lazily constructed registry singleton.
// 0x00000001400BD800
Registry_1400BD800* sub_00000001400BD800()
{
    static Registry_1400BD800 s_registry;
    return &s_registry;
}
