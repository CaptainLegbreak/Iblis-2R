extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_00000001417CBF80[];   // 0x00000001417CBF80
extern const void* const g_0000000141790910[];   // 0x0000000141790910

struct Source_140C6BFA0
{
    char aPad00[0x28];
    void* p28;      // 0x28
};

struct Base_140C6BFA0
{
    const void* const* pVTable;   // 0x00

    Base_140C6BFA0() { pVTable = g_0000000141717548; }
};

struct Member_140C6BFA0
{
    const void* const* pVTable;   // 0x00 (object +0x08)
    void* p08;                    // 0x08
    int n10;                      // 0x10
    int n14;                      // 0x14
    int n18;                      // 0x18
    int n1C;                      // 0x1C
    int n20;                      // 0x20

    Member_140C6BFA0(const Source_140C6BFA0* pSource)
    {
        pVTable = g_00000001417CBF80;
        p08 = nullptr;
        n14 = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        n10 = 0;
        Assign(pSource);
    }

    void Assign(const Source_140C6BFA0* pSource);   // 0x00000001411765B0
};

struct Object_140C6BFA0 : Base_140C6BFA0
{
    Member_140C6BFA0 tMember;     // 0x08
    void* p30;                    // 0x30

    Object_140C6BFA0(const Source_140C6BFA0* pSource);
};

// Builds the object from pSource: base vtable, cleared member filled by 0x1411765B0, then the final vtable.
// 0x0000000140C6BFA0
Object_140C6BFA0::Object_140C6BFA0(const Source_140C6BFA0* pSource)
    : tMember(pSource), p30(pSource->p28)
{
    pVTable = g_0000000141790910;
}
