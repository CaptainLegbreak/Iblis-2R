// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Registry_0000000140750D60;

void sub_0000000140750CD0();   // 0x0000000140750CD0
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void sub_0000000140750DF0();   // 0x0000000140750DF0
Registry_0000000140750D60* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A6A0B0(Registry_0000000140750D60* pRegistry, void* pKey, void* pRecord);   // 0x0000000140A6A0B0

extern void* g_0000000141DDCE78;   // 0x0000000141DDCE78
extern void* g_0000000141EF8568;   // 0x0000000141EF8568

// 0x0000000140750D60
void sub_0000000140750D60()
{
    sub_0000000140750CD0();
    if (!g_0000000141DDCE78)
    {
        sub_0000000140750DF0();
    }
    void* pRecord = g_0000000141DDCE78;
    void* pKey = g_0000000141EF8568;
    Registry_0000000140750D60* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, pRecord);
}
