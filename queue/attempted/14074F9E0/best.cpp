// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Registry_000000014074F9E0;

void sub_000000014074F950();   // 0x000000014074F950
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void sub_000000014074FA70();   // 0x000000014074FA70
Registry_000000014074F9E0* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A6A0B0(Registry_000000014074F9E0* pRegistry, void* pKey, void* pRecord);   // 0x0000000140A6A0B0

extern void* g_0000000141DDCE70;   // 0x0000000141DDCE70
extern void* g_0000000141EF8548;   // 0x0000000141EF8548

// 0x000000014074F9E0
void sub_000000014074F9E0()
{
    sub_000000014074F950();
    if (!g_0000000141DDCE70)
    {
        sub_000000014074FA70();
    }
    void* pRecord = g_0000000141DDCE70;
    void* pKey = g_0000000141EF8548;
    Registry_000000014074F9E0* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, pRecord);
}
