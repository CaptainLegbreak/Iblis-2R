extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));

void sub_0000000140615710();   // 0x0000000140615710
// iblis: differs the registry's constructor; LTCG folded its constant this, so the call passes nothing
void sub_00000001415B5D90();   // 0x00000001415B5D90

struct Registry_1406156B0
{
    // Constructs the registry and registers its exit-time destructor.
    Registry_1406156B0()
    {
        sub_0000000140615710();
        atexit(sub_00000001415B5D90);
    }
    void* pData[4];
};

// Returns the lazily constructed registry singleton.
// 0x00000001406156B0
Registry_1406156B0* sub_00000001406156B0()
{
    static Registry_1406156B0 s_registry;
    return &s_registry;
}
