// 0x0000000140E5A4E0  lane 2r-djd1
// Destructor: frees the buffer at +0x68 through the installed free hook (or the default free),
// then unwinds to the middle class (destroying its member at +0x30) and finally to the bases.

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern void* g_00000001416C26B8[];   // 0x00000001416C26B8
extern void* vt_DerivedSecond_140F396C0[];   // 0x00000001416C0F58
extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern char g_000000014162FB10[];   // 0x000000014162FB10

struct Member30_140E5A4E0
{
    char aData[0x38];

    ~Member30_140E5A4E0();   // 0x0000000140E86320
};

// The two bases: each only restores its own vtable when it is destroyed.
struct BaseA_140E5A4E0
{
    const void* pVtbl;                          // 0x00
    char pad08[0x10];

    ~BaseA_140E5A4E0()
    {
        pVtbl = g_000000014162FB10;
    }
};

struct BaseB_140E5A4E0
{
    const void* pVtbl;                          // 0x18
    char pad20[0x10];

    ~BaseB_140E5A4E0()
    {
        pVtbl = g_0000000141645A60;
    }
};

struct Middle_140E5A4E0 : BaseA_140E5A4E0, BaseB_140E5A4E0
{
    Member30_140E5A4E0 tMember;                 // 0x30

    ~Middle_140E5A4E0()
    {
        BaseA_140E5A4E0::pVtbl = g_00000001416C26B8;
        BaseB_140E5A4E0::pVtbl = vt_DerivedSecond_140F396C0;
    }
};

struct Object_140E5A4E0 : Middle_140E5A4E0
{
    void* pBuffer;                              // 0x68

    ~Object_140E5A4E0();
};

// 0x0000000140E5A4E0
Object_140E5A4E0::~Object_140E5A4E0()
{
    if (pBuffer)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pBuffer, 0);
        else
            sub_0000000140771F10(pBuffer, 0);
        pBuffer = nullptr;
    }
}
