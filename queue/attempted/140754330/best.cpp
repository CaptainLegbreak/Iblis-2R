// Makes sure the type's registration is set up, creating its record on first use, then hands it to the registry.
struct Registry_0000000140754330;

void sub_00000001407542A0();   // 0x00000001407542A0
// iblis: differs called here with no arguments; another unit declares it with two pass-through parameters
void sub_00000001407543C0();   // 0x00000001407543C0
Registry_0000000140754330* sub_0000000140A69D80();   // 0x0000000140A69D80
void sub_0000000140A6A0B0(Registry_0000000140754330* pRegistry, void* pKey, void* pRecord);   // 0x0000000140A6A0B0

extern void* g_0000000141DDCE90;   // 0x0000000141DDCE90
extern void* g_0000000141EF85B8;   // 0x0000000141EF85B8

// 0x0000000140754330
void sub_0000000140754330()
{
    sub_00000001407542A0();
    if (!g_0000000141DDCE90)
    {
        sub_00000001407543C0();
    }
    void* pRecord = g_0000000141DDCE90;
    void* pKey = g_0000000141EF85B8;
    Registry_0000000140754330* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, pRecord);
}
