typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs callers pass the flags argument in edx, which the tree's one-argument definition ignores

struct SmallArray_00000001407ECC80;
void sub_0000000140F0A650(SmallArray_00000001407ECC80* pArray);   // 0x0000000140F0A650

extern void* g_00000001417B8AE8[];   // 0x00000001417B8AE8
extern void* g_00000001417B8B08[];   // 0x00000001417B8B08
extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
extern void* vt_DerivedSecond_140FBD990[];   // 0x00000001417AE598
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_000000014171B3F0[];   // 0x000000014171B3F0

inline void FreeMemory_140FB37C0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Buffer_140FB37C0
{
    void* p;

    ~Buffer_140FB37C0()
    {
        if (p)
        {
            FreeMemory_140FB37C0(p);
            p = nullptr;
        }
    }
};

struct Root_140FB37C0
{
    const void* pVtbl;                      // 0x00
    char pad08[0x10];
    const void* pVtbl18;                    // 0x18, second base

    ~Root_140FB37C0()
    {
        pVtbl18 = g_00000001417320E0;
        pVtbl = g_000000014171B3F0;
    }
};

struct SmallArrayMember_140FB37C0
{
    char aData[0x80];

    ~SmallArrayMember_140FB37C0() { sub_0000000140F0A650((SmallArray_00000001407ECC80*)aData); }
};

struct Base_140FB37C0 : Root_140FB37C0
{
    char pad20[0x10];
    SmallArrayMember_140FB37C0 tArray;      // 0x30

    ~Base_140FB37C0()
    {
        pVtbl = g_00000001417AFCB8;
        pVtbl18 = vt_DerivedSecond_140FBD990;
    }
};

struct Object_140FB37C0 : Base_140FB37C0
{
    Buffer_140FB37C0 tB0;                   // 0xB0
    char padB8[0xB8];
    Buffer_140FB37C0 t170;                  // 0x170
    char pad178[0x08];
    void* p180;                             // 0x180
    void* p188;                             // 0x188

    ~Object_140FB37C0();
};

// Destructor: frees the two buffers it owns directly, then its two buffer members, then unwinds the bases (the
// array at 0x30 is destroyed on the way).
// 0x0000000140FB37C0
Object_140FB37C0::~Object_140FB37C0()
{
    pVtbl = g_00000001417B8AE8;
    pVtbl18 = g_00000001417B8B08;
    if (p180)
        FreeMemory_140FB37C0(p180);
    p180 = nullptr;
    if (p188)
        FreeMemory_140FB37C0(p188);
    p188 = nullptr;
}
