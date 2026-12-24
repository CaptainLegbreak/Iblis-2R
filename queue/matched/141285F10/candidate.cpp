extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));

void sub_000000014154C3D0();   // 0x000000014154C3D0

struct Instance_141285F10
{
    // The object's data is set up statically; constructing it only registers its exit-time destructor.
    Instance_141285F10()
    {
        atexit(sub_000000014154C3D0);
    }
    void* pData;
};

// Returns the singleton instance.
// 0x0000000141285F10
Instance_141285F10* sub_0000000141285F10()
{
    static Instance_141285F10 s_instance;
    return &s_instance;
}
