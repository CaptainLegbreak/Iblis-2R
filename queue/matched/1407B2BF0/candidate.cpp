extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct String_1407B2BF0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[0x74];             // 0x18
};

extern String_1407B2BF0 g_0000000141F78FA0;   // 0x0000000141F78FA0
void sub_000000014152C1C0();   // 0x000000014152C1C0

struct Initializer_00000001407B2BF0
{
    Initializer_00000001407B2BF0()
    {
        g_0000000141F78FA0.nSize = 0;
        g_0000000141F78FA0.pData = g_0000000141F78FA0.aBuffer;
        g_0000000141F78FA0.nCapacity = 0x800000000000006F;
        atexit(sub_000000014152C1C0);
    }
};

// Returns the shared empty string, setting it up on first use.
// 0x00000001407B2BF0
String_1407B2BF0* sub_00000001407B2BF0()
{
    static Initializer_00000001407B2BF0 s_tInit;
    return &g_0000000141F78FA0;
}
