extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct RefObject_000000014152B9A0
{
    void* p00;        // 0x00
    long nReferences; // 0x08
};
extern RefObject_000000014152B9A0* g_0000000141D3AF48; // 0x0000000141D3AF48
struct Object_14093BA90;
Object_14093BA90* sub_000000014093BA90(Object_14093BA90* pThis, int nKind); // 0x000000014093BA90
extern const char g_00000001416743F8[];                                     // 0x00000001416743F8

// A counted text that starts as the shared empty one.
struct Text_140948650
{
    RefObject_000000014152B9A0* p; // 0x00

    Text_140948650() : p(g_0000000141D3AF48)
    {
        if (p)
            _InterlockedIncrement(&p->nReferences);
    }
};
struct Base_140948650
{
    const void* pVtbl; // 0x000
    char a008[0x110];

    Base_140948650(int nKind)
    {
        sub_000000014093BA90((Object_14093BA90*)this, nKind);
    }
};
struct Object_140948650 : Base_140948650
{
    short n118;
    bool b11A;           // 0x118
    Text_140948650 t120; // 0x120
    bool b128;           // 0x128
    Text_140948650 t130; // 0x130
    bool b138;
    bool b139;           // 0x138
    Text_140948650 t140; // 0x140
    bool b148;
    bool b149;           // 0x148
    Text_140948650 t150; // 0x150
    bool b158;
    bool b159;           // 0x158
    Text_140948650 t160; // 0x160
    Text_140948650 t168; // 0x168
    Text_140948650 t170; // 0x170
    Text_140948650 t178; // 0x178
    short n180;          // 0x180
    int n184;            // 0x184
    int n188;            // 0x188
    short n18C;          // 0x18C
    Text_140948650 t190; // 0x190
    Text_140948650 t198; // 0x198
    short n1A0;          // 0x1A0
    int n1A4;            // 0x1A4
    Text_140948650 t1A8; // 0x1A8
    int n1B0;            // 0x1B0
    short n1B4;
    bool b1B6;  // 0x1B4
    float f1B8; // 0x1B8
    void* p1C0; // 0x1C0

    Object_140948650(); // 0x0000000140948650
};

// Sets up an object of kind 4 with empty texts.
// 0x0000000140948650
Object_140948650::Object_140948650()
    : Base_140948650(4), n118((pVtbl = g_00000001416743F8, 0)), b11A(false), b128(true), b138(true), b139(false), b148(false),
      b149(true), b158(false), b159(true), n180(0), n184(1), n188(1), n18C(0), n1A0(0), n1A4(0), n1B0(0), n1B4(0), b1B6(false),
      f1B8(1.0f), p1C0(nullptr)
{
}
