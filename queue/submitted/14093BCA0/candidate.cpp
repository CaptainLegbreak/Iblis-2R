extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct RefObject_000000014152B9A0
{
    void* p00;                              // 0x00
    long nReferences;                       // 0x08
};
extern RefObject_000000014152B9A0* g_0000000141D3AF48;   // 0x0000000141D3AF48
struct Object_14093BA90;
Object_14093BA90* sub_000000014093BA90(Object_14093BA90* pThis, int nKind);   // 0x000000014093BA90
extern const char g_0000000141673E50[];   // 0x0000000141673E50

// A counted text that starts as the shared empty one.
struct Text_14093BCA0
{
    RefObject_000000014152B9A0* p;          // 0x00

    Text_14093BCA0() : p(g_0000000141D3AF48)
    {
        if (p)
            _InterlockedIncrement(&p->nReferences);
    }
};
struct Base_14093BCA0
{
    const void* pVtbl;                      // 0x000
    char a008[0x110];

    Base_14093BCA0(int nKind) { sub_000000014093BA90((Object_14093BA90*)this, nKind); }
};
struct Object_14093BCA0 : Base_14093BCA0
{
    short n118;                              // 0x118
    bool b11A;                              // 0x11A
    Text_14093BCA0 t120;                    // 0x120
    bool b128;                              // 0x128
    Text_14093BCA0 t130;                    // 0x130
    Text_14093BCA0 t138;                    // 0x138
    Text_14093BCA0 t140;                    // 0x140
    bool b148;                              // 0x148
    Text_14093BCA0 t150;                    // 0x150
    Text_14093BCA0 t158;                    // 0x158
    Text_14093BCA0 t160;                    // 0x160
    Text_14093BCA0 t168;                    // 0x168
    bool b170; bool b171;                             // 0x170
    Text_14093BCA0 t178;                    // 0x178
    bool b180; bool b181;                             // 0x180
    int n184;                               // 0x184
    Text_14093BCA0 t188;                    // 0x188
    Text_14093BCA0 t190;                    // 0x190
    float f198;                             // 0x198
    float f19C;                             // 0x19C
    float f1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8

    Object_14093BCA0();   // 0x000000014093BCA0
};

// Sets up an object of kind 5 with empty texts.
// 0x000000014093BCA0
Object_14093BCA0::Object_14093BCA0()
    : Base_14093BCA0(5), n118((pVtbl = g_0000000141673E50, 0)), b11A(false), b128(false), b148(false), b170(false), b171(false), b180(false), b181(false), n184(0),
      f198(0.0f), f19C(1.0f), f1A0(0.002f), p1A8(nullptr)
{
}
