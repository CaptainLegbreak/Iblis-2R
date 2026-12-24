typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);

extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x0000000140771E50
// iblis: differs the retry argument is never set up at this call (r9 left as is), so it is left out here

struct Object_140EDE890
{
    const void* pVtbl;                      // 0x00
    int n08;                                // 0x08
    volatile int n0C;                       // 0x0C  volatile keeps its zero store apart from n08's
    int n10;                                // 0x10
    short w14;                              // 0x14
    int n18;                                // 0x18
    char _unk0x1C[0x38 - 0x1C];
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
};

void sub_0000000140EDE5D0(char* pObject);   // 0x0000000140EDE5D0
extern const char g_00000001416C3830[];   // 0x00000001416C3830

inline void* Alloc_140EDE890(unsigned long long nSize)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, 8, 0);
    return sub_0000000140771E50(nSize, 8, 0);
}

// Allocates a 0x50-byte object, runs the base constructor, clears the fields and sets the vtable.
// 0x0000000140EDE890
Object_140EDE890* sub_0000000140EDE890()
{
    Object_140EDE890* pObject = static_cast<Object_140EDE890*>(Alloc_140EDE890(0x50));
    if (pObject)
    {
        sub_0000000140EDE5D0(reinterpret_cast<char*>(pObject));
        pObject->n08 = 0;
        pObject->n0C = 0;
        pObject->n18 = 0;
        pObject->p38 = nullptr;
        pObject->p40 = nullptr;
        pObject->p48 = nullptr;
        pObject->n10 = 0;
        pObject->w14 = 0;
        pObject->pVtbl = g_00000001416C3830;
        return pObject;
    }
    return nullptr;
}
