extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern const char g_00000001416A8970[];   // 0x00000001416A8970

struct Base_1405FEA10
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x160];

    Base_1405FEA10(void* pFirst, void* pSecond);   // 0x00000001405FEA10
};

struct Part_140C478D0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10

    void Clear() { p00 = 0; p08 = 0; p10 = 0; }
};

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_140C478D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    void Init()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

struct Pair_140C478D0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Object_140C478D0 : Base_1405FEA10
{
    Part_140C478D0 t168;                    // 0x168
    Part_140C478D0 t180;                    // 0x180
    bool b198;                              // 0x198
    bool b199;                              // 0x199
    String_140C478D0 t1A0;                  // 0x1A0
    Pair_140C478D0 t1C8;                    // 0x1C8
    bool b1D8;                              // 0x1D8

    Object_140C478D0(void* pFirst, void* pSecond);
};

// Constructor of a panel: the base with its two arguments, the vtable, empty members and an empty text.
// 0x0000000140C478D0
Object_140C478D0::Object_140C478D0(void* pFirst, void* pSecond)
    : Base_1405FEA10(pFirst, pSecond)
{
    t180.Clear();
    b198 = false;
    b199 = true;
    pVtbl = g_00000001416A8970;
    t168.p00 = 0;
    t168.p08 = 0;
    t168.p10 = 0;
    t1A0.Init();
    memset(&t1C8, 0, 16);
    b1D8 = false;
}
