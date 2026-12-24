extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));

void sub_0000000140AD7BB0();   // 0x0000000140AD7BB0
// iblis: differs the registry's constructor; LTCG folded its constant this, so the call passes nothing
void sub_000000014152FB70();   // 0x000000014152FB70

struct Registry_140AD7B50
{
    // Constructs the registry and registers its exit-time destructor.
    Registry_140AD7B50()
    {
        sub_0000000140AD7BB0();
        atexit(sub_000000014152FB70);
    }
    void* pData[4];
};

// Returns the lazily constructed registry singleton.
// 0x0000000140AD7B50
Registry_140AD7B50* sub_0000000140AD7B50()
{
    static Registry_140AD7B50 s_registry;
    return &s_registry;
}
