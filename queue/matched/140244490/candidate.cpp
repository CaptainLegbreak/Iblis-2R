extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));

void sub_00000001402444F0();   // 0x00000001402444F0
// iblis: differs the registry's constructor; LTCG folded its constant this, so the call passes nothing
void sub_0000000141524770();   // 0x0000000141524770

struct Registry_140244490
{
    // Constructs the registry and registers its exit-time destructor.
    Registry_140244490()
    {
        sub_00000001402444F0();
        atexit(sub_0000000141524770);
    }
    void* pData[4];
};

// Returns the lazily constructed registry singleton.
// 0x0000000140244490
Registry_140244490* sub_0000000140244490()
{
    static Registry_140244490 s_registry;
    return &s_registry;
}
