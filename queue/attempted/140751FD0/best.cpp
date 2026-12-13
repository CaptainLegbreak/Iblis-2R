// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Registry_0000000140751FD0;

void sub_0000000140751F40();   // 0x0000000140751F40
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void sub_0000000140752060();   // 0x0000000140752060
Registry_0000000140751FD0* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A6A0B0(Registry_0000000140751FD0* pRegistry, void* pKey, void* pRecord);   // 0x0000000140A6A0B0

extern void* g_0000000141DDCE80;   // 0x0000000141DDCE80
extern void* g_0000000141EF8580;   // 0x0000000141EF8580

// 0x0000000140751FD0
void sub_0000000140751FD0()
{
    sub_0000000140751F40();
    if (!g_0000000141DDCE80)
    {
        sub_0000000140752060();
    }
    void* pRecord = g_0000000141DDCE80;
    void* pKey = g_0000000141EF8580;
    Registry_0000000140751FD0* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, pRecord);
}
