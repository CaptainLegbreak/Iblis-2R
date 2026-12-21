extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));

void sub_00000001415DABF0();   // 0x00000001415DABF0

struct Instance_14130B600
{
    // The object's data is set up statically; constructing it only registers its exit-time destructor.
    Instance_14130B600()
    {
        atexit(sub_00000001415DABF0);
    }
    void* pData;
};

// Returns the singleton instance.
// 0x000000014130B600
Instance_14130B600* sub_000000014130B600()
{
    static Instance_14130B600 s_instance;
    return &s_instance;
}
