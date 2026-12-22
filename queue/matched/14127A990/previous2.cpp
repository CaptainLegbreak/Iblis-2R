// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_140718EE0;

void sub_000000014074F950();   // 0x000000014127A900
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_settings_system_cpu_2eproto();   // 0x000000014127AA20
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

extern void* g_0000000141DDCE70;   // 0x0000000141E102D8
extern void* g_0000000141EF8548;   // 0x0000000141F67930

// 0x000000014127A990
void sub_000000014127A990()
{
    sub_000000014074F950();
    if (!g_0000000141DDCE70)
    {
        protobuf_AddDesc_settings_system_cpu_2eproto();
    }
    void* pRecord = g_0000000141DDCE70;
    void* pKey = g_0000000141EF8548;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, (Owned_140718EE0*)pRecord);
}
