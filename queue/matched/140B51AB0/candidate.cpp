extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));

void sub_0000000140B51B10();   // 0x0000000140B51B10
// iblis: differs the registry's constructor; LTCG folded its constant this, so the call passes nothing
void sub_00000001415BE310();   // 0x00000001415BE310

struct Registry_140B51AB0
{
    // Constructs the registry and registers its exit-time destructor.
    Registry_140B51AB0()
    {
        sub_0000000140B51B10();
        atexit(sub_00000001415BE310);
    }
    void* pData[4];
};

// Returns the lazily constructed registry singleton.
// 0x0000000140B51AB0
Registry_140B51AB0* sub_0000000140B51AB0()
{
    static Registry_140B51AB0 s_registry;
    return &s_registry;
}
