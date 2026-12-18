// 0x0000000141AFE2D0  one-time initialiser: creates the global object 0x143BFB350 (0xC8 bytes, constructor
// 0x141AF0FE0) and registers its cleanup 0x141AFC9C0 with the shutdown list (0x141338510)
// D2R-only (library code, protobuf-style InitDefault/OnShutdown).

typedef unsigned long long size_t;

void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141AFE2D0_Object
{
    sub_0000000141AFE2D0_Object();   // 0x0000000141AF0FE0

    char aData[0xC8];
};

extern sub_0000000141AFE2D0_Object* g_0000000143BFB350;   // 0x0000000143BFB350

void sub_0000000141AFC9C0();   // 0x0000000141AFC9C0
void sub_0000000141338510(void (*pfCleanup)());   // 0x0000000141338510

// 0x0000000141AFE2D0
void sub_0000000141AFE2D0()
{
    g_0000000143BFB350 = new sub_0000000141AFE2D0_Object();
    sub_0000000141338510(&sub_0000000141AFC9C0);
}
