struct InlineString16
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];

    InlineString16();   // 0x000000014005EF60
};

extern const char g_000000014173EAC0[];   // 0x000000014173EAC0

struct Base_14066E350
{
    const void* pVtbl;                      // 0x00
    char pad08[0x48];
    bool b50;                               // 0x50
    bool b51;                               // 0x51
    char pad52[0x36];

    Base_14066E350();   // 0x0000000140666EE0
};

struct Middle_14066E350 : Base_14066E350
{
    Middle_14066E350() { pVtbl = g_000000014173EAC0; }
};

struct Object_14066E350 : Middle_14066E350
{
    int n88;                                // 0x088
    bool b8C;                               // 0x08C
    bool b8D;                               // 0x08D
    InlineString16 aStrings[5];             // 0x090
    int n158;                               // 0x158
    void* p160;                             // 0x160

    Object_14066E350();
};

// Constructs the object: its base, five empty strings, and the other fields cleared.
// 0x000000014066E350
Object_14066E350::Object_14066E350() : n88(0), b8C(false), b8D(false), n158(0), p160(nullptr)
{
    b50 = false;
    b51 = false;
}
