// Registers this type's descriptor with the reflection registry.
void sub_0000000140749DE0();   // 0x0000000140749DE0
// iblis: differs called here with no argument setup; whole-program optimization dropped the unused arguments
void protobuf_AddDesc_settings_game_audio_2eproto();   // 0x0000000140749F00

extern void* g_0000000141DDCE58;   // 0x0000000141DDCE58
extern void* g_0000000141EF8510;   // 0x0000000141EF8510

void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140749E70
void sub_0000000140749E70()
{
    sub_0000000140749DE0();
    void* pType = g_0000000141DDCE58;
    if (!pType)
    {
        protobuf_AddDesc_settings_game_audio_2eproto();
        pType = g_0000000141DDCE58;
    }
    void* pName = g_0000000141EF8510;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pName, (Owned_140718EE0*)pType);
}
