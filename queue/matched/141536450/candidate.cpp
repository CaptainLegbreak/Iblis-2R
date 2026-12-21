extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));

void sub_00000001415DBC20();   // 0x00000001415DBC20

struct Instance_141536450
{
    // The object's data is set up statically; constructing it only registers its exit-time destructor.
    Instance_141536450()
    {
        atexit(sub_00000001415DBC20);
    }
    void* pData;
};

// Returns the singleton instance.
// 0x0000000141536450
Instance_141536450* sub_0000000141536450()
{
    static Instance_141536450 s_instance;
    return &s_instance;
}
