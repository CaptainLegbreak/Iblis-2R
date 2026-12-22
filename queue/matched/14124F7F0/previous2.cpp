// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Owned_140718EE0;

void sub_000000014074F950();   // 0x000000014124F760
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void protobuf_AddDesc_settings_system_cpu_2eproto();   // 0x000000014124F880
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

extern void* g_0000000141DDCE70;   // 0x0000000141E10120
extern void* g_0000000141EF8548;   // 0x0000000141F67568

// 0x000000014124F7F0
void sub_000000014124F7F0()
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
