typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs callers pass the flags argument in edx, which the tree's one-argument definition ignores

struct SmallArray_000000014077BB60;
void sub_0000000140E86320(SmallArray_000000014077BB60* pArray);   // 0x0000000140E86320

extern void* g_00000001416CB500[];   // 0x00000001416CB500
extern void* g_00000001416CB520[];   // 0x00000001416CB520
extern void* g_00000001416C26B8[];   // 0x00000001416C26B8
extern void* vt_DerivedSecond_140F396C0[];   // 0x00000001416C0F58
extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern char g_000000014162FB10[];   // 0x000000014162FB10

inline void FreeMemory_140F2F490(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Buffer_140F2F490
{
    void* p;

    ~Buffer_140F2F490()
    {
        if (p)
        {
            FreeMemory_140F2F490(p);
            p = nullptr;
        }
    }
};

struct Root_140F2F490
{
    const void* pVtbl;                      // 0x00
    char pad08[0x10];
    const void* pVtbl18;                    // 0x18, second base

    ~Root_140F2F490()
    {
        pVtbl18 = g_0000000141645A60;
        pVtbl = g_000000014162FB10;
    }
};

struct SmallArrayMember_140F2F490
{
    char aData[0x80];

    ~SmallArrayMember_140F2F490() { sub_0000000140E86320((SmallArray_000000014077BB60*)aData); }
};

struct Base_140F2F490 : Root_140F2F490
{
    char pad20[0x10];
    SmallArrayMember_140F2F490 tArray;      // 0x30

    ~Base_140F2F490()
    {
        pVtbl = g_00000001416C26B8;
        pVtbl18 = vt_DerivedSecond_140F396C0;
    }
};

struct Object_140F2F490 : Base_140F2F490
{
    Buffer_140F2F490 tB0;                   // 0xB0
    char padB8[0xB8];
    Buffer_140F2F490 t170;                  // 0x170
    char pad178[0x08];
    void* p180;                             // 0x180
    void* p188;                             // 0x188

    ~Object_140F2F490();
};

// Destructor: frees the two buffers it owns directly, then its two buffer members, then unwinds the bases (the
// array at 0x30 is destroyed on the way).
// 0x0000000140F2F490
Object_140F2F490::~Object_140F2F490()
{
    pVtbl = g_00000001416CB500;
    pVtbl18 = g_00000001416CB520;
    if (p180)
        FreeMemory_140F2F490(p180);
    p180 = nullptr;
    if (p188)
        FreeMemory_140F2F490(p188);
    p188 = nullptr;
}
