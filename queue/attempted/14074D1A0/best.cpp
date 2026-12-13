// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Registry_000000014074D1A0;

void sub_000000014074D110();   // 0x000000014074D110
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void sub_000000014074D230();   // 0x000000014074D230
Registry_000000014074D1A0* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A6A0B0(Registry_000000014074D1A0* pRegistry, void* pKey, void* pRecord);   // 0x0000000140A6A0B0

extern void* g_0000000141DDCE68;   // 0x0000000141DDCE68
extern void* g_0000000141EF8540;   // 0x0000000141EF8540

// 0x000000014074D1A0
void sub_000000014074D1A0()
{
    sub_000000014074D110();
    if (!g_0000000141DDCE68)
    {
        sub_000000014074D230();
    }
    void* pRecord = g_0000000141DDCE68;
    void* pKey = g_0000000141EF8540;
    Registry_000000014074D1A0* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, pRecord);
}
