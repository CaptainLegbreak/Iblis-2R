extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));

void sub_000000014154D350();   // 0x000000014154D350

struct Instance_1414A7E10
{
    // The object's data is set up statically; constructing it only registers its exit-time destructor.
    Instance_1414A7E10()
    {
        atexit(sub_000000014154D350);
    }
    void* pData;
};

// Returns the singleton instance.
// 0x00000001414A7E10
Instance_1414A7E10* sub_00000001414A7E10()
{
    static Instance_1414A7E10 s_instance;
    return &s_instance;
}
