// Move constructor of a record that starts with a named string (own 0x9A-character buffer): moves the name, copies
// the plain fields and takes over the owned pointer, leaving the source's pointer empty.
struct Payload_1402A5F00
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    Payload_1402A5F00(Payload_1402A5F00&& other);   // 0x00000001402A5050
};

struct __declspec(align(16)) Vec4_14057CBD0
{
    float x, y, z, w;
};

struct Vec2_14057CBD0
{
    float x, y;
};

struct Pair_14057CBD0
{
    int a, b;
};

struct Owned_14057CBD0
{
    void* p;

    Owned_14057CBD0(Owned_14057CBD0&& o) : p(o.p) { o.p = nullptr; }
};

struct Record_14057CBD0
{
    Payload_1402A5F00 sName;                     // 0x00
    Vec4_14057CBD0 aVectors[4];                 // 0xC0
    bool b100;                                  // 0x100
    Vec2_14057CBD0 t104;                        // 0x104
    int n10C;                                   // 0x10C
    Vec2_14057CBD0 t110;                        // 0x110
    int n118;                                   // 0x118
    bool b11C;                                  // 0x11C
    int n120;                                   // 0x120
    Pair_14057CBD0 t124;                        // 0x124
    long long n130;                             // 0x130
    Owned_14057CBD0 tOwned;                     // 0x138

    Record_14057CBD0(Record_14057CBD0&& o);
};

// 0x000000014057CBD0
Record_14057CBD0::Record_14057CBD0(Record_14057CBD0&& o) = default;
