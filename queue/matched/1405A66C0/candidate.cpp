extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));

void sub_00000001405A6720();   // 0x00000001405A6720
// iblis: differs the registry's constructor; LTCG folded its constant this, so the call passes nothing
void sub_0000000141527610();   // 0x0000000141527610

struct Registry_1405A66C0
{
    // Constructs the registry and registers its exit-time destructor.
    Registry_1405A66C0()
    {
        sub_00000001405A6720();
        atexit(sub_0000000141527610);
    }
    void* pData[4];
};

// Returns the lazily constructed registry singleton.
// 0x00000001405A66C0
Registry_1405A66C0* sub_00000001405A66C0()
{
    static Registry_1405A66C0 s_registry;
    return &s_registry;
}
