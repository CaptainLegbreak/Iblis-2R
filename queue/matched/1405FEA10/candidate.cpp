struct InlineString16
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];

    InlineString16();   // 0x000000014005EDF0
};

extern const char g_0000000141651E30[];   // 0x0000000141651E30

struct Base_1405FEA10
{
    const void* pVtbl;                      // 0x00
    char pad08[0x48];
    bool b50;                               // 0x50
    bool b51;                               // 0x51
    char pad52[0x36];

    Base_1405FEA10();   // 0x00000001405F75A0
};

struct Middle_1405FEA10 : Base_1405FEA10
{
    Middle_1405FEA10() { pVtbl = g_0000000141651E30; }
};

struct Object_1405FEA10 : Middle_1405FEA10
{
    int n88;                                // 0x088
    bool b8C;                               // 0x08C
    bool b8D;                               // 0x08D
    InlineString16 aStrings[5];             // 0x090
    int n158;                               // 0x158
    void* p160;                             // 0x160

    Object_1405FEA10();
};

// Constructs the object: its base, five empty strings, and the other fields cleared.
// 0x00000001405FEA10
Object_1405FEA10::Object_1405FEA10() : n88(0), b8C(false), b8D(false), n158(0), p160(nullptr)
{
    b50 = false;
    b51 = false;
}
