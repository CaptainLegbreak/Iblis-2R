// 0x0000000140EDE7B0  lane 2r-djd1
// Destructor: frees the buffer at +0x68 through the installed free hook (or the default free),
// then unwinds to the middle class (destroying its member at +0x30) and finally to the bases.

typedef void (*Free_0000000140EDE7B0)(void* pMemory, int nFlags);
extern Free_0000000140EDE7B0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
extern void* vt_DerivedSecond_140FBD990[];   // 0x00000001417AE598
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_000000014171B3F0[];   // 0x000000014171B3F0

struct Member30_140EDE7B0
{
    char aData[0x38];

    ~Member30_140EDE7B0();   // 0x0000000140F0A650
};

// The two bases: each only restores its own vtable when it is destroyed.
struct BaseA_140EDE7B0
{
    const void* pVtbl;                          // 0x00
    char pad08[0x10];

    ~BaseA_140EDE7B0()
    {
        pVtbl = g_000000014171B3F0;
    }
};

struct BaseB_140EDE7B0
{
    const void* pVtbl;                          // 0x18
    char pad20[0x10];

    ~BaseB_140EDE7B0()
    {
        pVtbl = g_00000001417320E0;
    }
};

struct Middle_140EDE7B0 : BaseA_140EDE7B0, BaseB_140EDE7B0
{
    Member30_140EDE7B0 tMember;                 // 0x30

    ~Middle_140EDE7B0()
    {
        BaseA_140EDE7B0::pVtbl = g_00000001417AFCB8;
        BaseB_140EDE7B0::pVtbl = vt_DerivedSecond_140FBD990;
    }
};

struct Object_140EDE7B0 : Middle_140EDE7B0
{
    void* pBuffer;                              // 0x68

    ~Object_140EDE7B0();
};

// 0x0000000140EDE7B0
Object_140EDE7B0::~Object_140EDE7B0()
{
    if (pBuffer)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pBuffer, 0);
        else
            sub_00000001407E3030(pBuffer, 0);
        pBuffer = nullptr;
    }
}
